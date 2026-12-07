"""Rewrites of what a miner can read straight off a task: struct layouts, data, string literals.

These steps run on every mutant, and each draws from its own stream of the
task's "visible" seed, keyed by the item it rewrites (a struct tag, a data
item's name, a literal's original text). A miner recovers all of it exactly
from `context.h` and the object's data sections, so the grammar-resample gate
gives every draw the task's visible seed and the task's function signatures:
the gate models an attacker who already knows everything the task shows.

- `shuffle_fields` permutes the members of every struct that no initializer
  lists positionally, so header struct text no longer matches the corpus.
- `rewrite_data` redraws every number in every file-scope initializer: no
  table in a task's object is a corpus table.
- `rewrite_literals` redraws the letters and digits of every string literal
  (escapes, punctuation and printf conversions keep their shape), so strings
  such as `rounds=%u$` no longer name their source.
"""

from __future__ import annotations

import copy
import math

from pycparser import c_ast

from kober.taskgen import cfront
from kober.taskgen.core import Rng, int_const, set_declname, suffix_of, unit_functions

# --------------------------------------------------------------------------- struct layouts


def _positional_types(unit: c_ast.FileAST) -> set[str]:
    """Names and tags reachable from the type of anything initialised by a non-trivial brace list."""
    typedefs = cfront.typedef_map(unit)
    structs = {cfront.tag_key(n): n for n in cfront.walk(unit)
               if isinstance(n, (c_ast.Struct, c_ast.Union)) and n.name and n.decls is not None}
    todo: list[str] = []
    for n in cfront.walk(unit):
        if isinstance(n, c_ast.Decl) and isinstance(n.init, c_ast.InitList) and not _zero_list(n.init):
            todo += sorted(cfront.references(n.type))
        elif isinstance(n, c_ast.CompoundLiteral):
            todo += sorted(cfront.references(n.type))
    seen: set[str] = set()
    while todo:
        name = todo.pop()
        if name in seen:
            continue
        seen.add(name)
        if name in typedefs:
            todo += sorted(cfront.references(typedefs[name]))
        if name in structs:
            for d in structs[name].decls:
                todo += sorted(cfront.references(d.type))
    return seen


def _zero_list(init: c_ast.InitList) -> bool:
    return len(init.exprs) == 1 and int_const(init.exprs[0]) == 0


def shuffle_fields(unit: c_ast.FileAST, rng: Rng) -> list[str]:
    """Permute the members of every eligible struct definition. Returns the tags it shuffled."""
    pinned = _positional_types(unit)
    done = []
    for n in cfront.walk(unit):
        if not (isinstance(n, c_ast.Struct) and n.name and n.decls and len(n.decls) >= 2):
            continue
        if cfront.tag_key(n) in pinned or n.name in done:
            continue
        decls = list(n.decls)
        last = decls[-1]
        tail = [decls.pop()] if isinstance(last.type, c_ast.ArrayDecl) and last.type.dim is None else []
        if len(decls) < 2:
            continue
        r = rng.child(n.name)
        order = []
        while decls:
            order.append(decls.pop(r.below(len(decls))))
        n.decls = order + tail
        done.append(n.name)
    return done


# --------------------------------------------------------------------------- data


def _init_constants(init: c_ast.Node) -> list[c_ast.Constant]:
    """Number and string constants of an initializer, in order, skipping designators and sizeof."""
    out: list[c_ast.Constant] = []
    stack = [init]
    while stack:
        n = stack.pop()
        if isinstance(n, c_ast.Constant):
            out.append(n)
            continue
        if isinstance(n, c_ast.UnaryOp) and n.op == "sizeof":
            continue
        kids = [c for name, c in n.children()
                if not (isinstance(n, c_ast.NamedInitializer) and name.startswith("name"))
                and not isinstance(c, c_ast.Typename)]
        stack.extend(reversed(kids))
    return out


def _redraw_number(c: c_ast.Constant, rng: Rng) -> None:
    v = int_const(c)
    if v is not None:
        bits = max(8, 8 * math.ceil(max(v.bit_length(), 1) / 8))
        new = rng.below(1 << min(bits, 64))
        hexa = c.value.lower().startswith("0x")
        c.value = (hex(new) if hexa else str(new)) + suffix_of(c)
        return
    if c.type in ("float", "double", "long double") or (c.type != "string" and c.type != "char" and "." in c.value):
        text = c.value
        sfx = text[-1] if text[-1] in "fFlL" else ""
        body = text[:-1] if sfx else text
        try:
            x = float.fromhex(body) if body.lower().startswith("0x") else float(body)
        except (ValueError, OverflowError):
            return  # e.g. a long double beyond double range: left as it is
        scale = 0.5 + rng.random()
        new = x * scale if x else rng.random() * 2 - 1
        if math.isfinite(new):
            c.value = float.hex(new) + sfx


def rewrite_data(unit: c_ast.FileAST, rng: Rng) -> int:
    """Redraw every number in every file-scope initializer. Returns how many it redrew."""
    count = 0
    for item in unit.ext:
        if not (isinstance(item, c_ast.Decl) and item.name and item.init is not None):
            continue
        r = rng.child(item.name)
        for c in _init_constants(item.init):
            if c.type not in ("string", "char"):
                _redraw_number(c, r)
                count += 1
    return count


# --------------------------------------------------------------------------- string literals

_LOWER = "abcdefghijklmnopqrstuvwxyz"
_UPPER = _LOWER.upper()
_DIGITS = "0123456789"
_NON_HEX_LOWER = "ghijklmnopqrstuvwxyz"
_NON_HEX_UPPER = _NON_HEX_LOWER.upper()
_CONVERSION = set("diouxXeEfFgGaAcspn%")


def redraw_literal(value: str, rng: Rng) -> str:
    """Redraw letters and digits inside a C string literal's quotes, keeping escapes and printf conversions."""
    start = value.index('"')
    prefix, body = value[: start + 1], value[start + 1 : -1]
    out = []
    i = 0
    after_escape = ""  # 'x' after a hex escape, 'o' after a short octal escape
    in_conversion = False
    while i < len(body):
        ch = body[i]
        if ch == "\\":
            j = i + 1
            if j < len(body) and body[j] == "x":
                j += 1
                while j < len(body) and body[j] in "0123456789abcdefABCDEF":
                    j += 1
                after_escape = "x"
            elif j < len(body) and body[j] in "01234567":
                k = j
                while k < len(body) and k < j + 3 and body[k] in "01234567":
                    k += 1
                after_escape = "o" if k - j < 3 else ""
                j = k
            else:
                j += 1
                after_escape = ""
            out.append(body[i:j])
            i = j
            continue
        if in_conversion:
            out.append(ch)
            if ch in _CONVERSION:
                in_conversion = False
        elif ch == "%":
            out.append(ch)
            in_conversion = True
        elif ch.isascii() and ch.isalpha():
            lower = _NON_HEX_LOWER if after_escape == "x" else _LOWER
            upper = _NON_HEX_UPPER if after_escape == "x" else _UPPER
            out.append(rng.choice(lower if ch.islower() else upper))
        elif ch.isascii() and ch.isdigit() and not after_escape:
            out.append(rng.choice(_DIGITS))
        else:
            out.append(ch)
        after_escape = ""
        i += 1
    return prefix + "".join(out) + '"'


def rewrite_literals(unit: c_ast.FileAST, rng: Rng) -> int:
    """Redraw every string literal in the unit; equal literals get equal rewrites. Returns how many changed."""
    count = 0
    for n in cfront.walk(unit):
        if isinstance(n, c_ast.Constant) and n.type == "string" and '"' in n.value:
            new = redraw_literal(n.value, rng.child(n.value))
            count += new != n.value
            n.value = new
    return count


# --------------------------------------------------------------------------- signatures


def signatures(unit: c_ast.FileAST) -> dict[str, list[c_ast.Node]]:
    """Parameter types of every function the unit defines (what context.h shows a miner)."""
    out = {}
    for fd in unit_functions(unit):
        args = fd.decl.type.args
        out[fd.decl.name] = [copy.deepcopy(p.type) for p in (args.params if args else []) if isinstance(p, c_ast.Decl)]
    return out


def adopt_signatures(unit: c_ast.FileAST, sigs: dict[str, list[c_ast.Node]]) -> None:
    """Give each function the parameter types it has in `sigs`, keeping its own parameter names."""
    for fd in unit_functions(unit):
        want = sigs.get(fd.decl.name)
        args = fd.decl.type.args
        mine = [p for p in (args.params if args else []) if isinstance(p, c_ast.Decl)]
        if want is None or len(want) != len(mine):
            continue
        for p, t in zip(mine, want):
            p.type = copy.deepcopy(t)
            set_declname(p.type, p.name)


def sync_prototypes(unit: c_ast.FileAST) -> None:
    """Make every prototype of a function the unit defines agree with its definition."""
    defs = {fd.decl.name: fd for fd in unit_functions(unit)}
    for i, item in enumerate(unit.ext):
        if isinstance(item, c_ast.Decl) and isinstance(item.type, c_ast.FuncDecl) and item.name in defs:
            proto = cfront.prototype_of(defs[item.name])
            proto.storage = list(item.storage or [])
            unit.ext[i] = proto
