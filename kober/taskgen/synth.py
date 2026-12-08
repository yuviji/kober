"""Seed-synthesised code fragments: the part of a task no corpus or code search can supply.

A fragment is a chain of statement blocks ("segments") written from the seed
and spread over the host function. It is built to resist being cut out of the
object:

- **Entangled with the host.** Each segment is inserted at its own program
  point, in program order, and reads whatever the host has in scope there:
  parameters, initialised integer locals (loop counters included) and fields
  of struct pointers it was passed. A segment may write a host local (a
  "sink", see `safe_sinks`), and the host's own later code then reads the
  value. The finished value also steers later `if` conditions of the host,
  not only the return value, so nothing between the first and the last
  segment is a block of its own.
- **Constants the compiler transforms.** Division and modulo by constants
  (magic-multiply sequences), multiplies by sums of powers of two (shift and
  `lea` chains), folded masks and bit selects, signed shifts and
  truncations: the source constant is not an immediate of the object.
- **A wider grammar.** Random-depth expression DAGs with shared subexpressions,
  signed and unsigned mixes, comparisons that feed arithmetic, nested and
  early-exit counted loops and small switches.

Every operation is defined for every input, given a valid pointer wherever
a fragment reads through a pointer parameter the host does not test (it
reads fields and bytes up to offset 15, which assumes the caller passes a
valid pointer, as the host itself does): arithmetic is on unsigned
operands (signed casts only feed comparisons, `>>`, and division or modulo
by a positive constant), shift counts are constants in range, divisors are
non-zero constants, every loop is counted, and a host local is written only
where `safe_sinks` proves the host's later uses cannot turn the new value
into undefined behaviour or a longer loop.
"""

from __future__ import annotations

from dataclasses import dataclass, field

from pycparser import c_ast

from kober.taskgen import cfront
from kober.taskgen.core import (
    Rng,
    all_names,
    block,
    fresh_name,
    mk_decl,
    param_type,
    params,
    return_type,
    stmt_slots,
    typename,
    var_types,
)

# (C type, bits, constant suffix, signed counterpart used only for comparisons, shifts and division)
_WIDTHS = (("unsigned int", 32, "u", "int"), ("unsigned long", 64, "ul", "long"))
_SINK_OPS = ("^", "+", "-")
_NO_FOLD = (c_ast.ExprList, c_ast.Assignment)


# --------------------------------------------------------------------------- scope scan


@dataclass
class Site:
    """A place a segment may go: before `block.block_items[pos]`, with the host names usable there."""

    block: c_ast.Compound
    pos: int
    vis: dict[str, str]  # name -> 'int' | 'ptr' | 'ptrval' (a pointer that may be read as a number only)
    order: float  # program order (pre-order index of the statements)


@dataclass
class Scan:
    sites: list[Site] = field(default_factory=list)
    ifs: list[tuple[int, c_ast.If]] = field(default_factory=list)


def _decl_kind(d: c_ast.Decl, typedefs: dict) -> str | None:
    """'int' for an initialised, plain integer local, else None (unusable from here on)."""
    if d.init is None or "volatile" in (d.quals or []) or "extern" in (d.storage or []):
        return None
    return "int" if cfront.classify(d.type, typedefs) == "int" else None


def _base_type(d: c_ast.Decl) -> c_ast.Node:
    t = d.type
    while hasattr(t, "type") and not isinstance(t, (c_ast.Struct, c_ast.Union, c_ast.Enum, c_ast.IdentifierType)):
        t = t.type
    return t


def _splits_declaration(items: list[c_ast.Node], i: int) -> bool:
    """True between the declarators of `union { ... } a, b;`: the generator prints the shared type per run of Decls."""
    if i == 0 or i >= len(items) or not (isinstance(items[i - 1], c_ast.Decl) and isinstance(items[i], c_ast.Decl)):
        return False
    a, b = _base_type(items[i - 1]), _base_type(items[i])
    return a is b and isinstance(a, (c_ast.Struct, c_ast.Union, c_ast.Enum))


def pointer_hazards(fd: c_ast.FuncDef, skip: set[int]) -> set[str]:
    """Pointer parameters a fragment must not dereference anywhere in `fd`.

    Dereferencing a pointer the host also tests for null lets GCC conclude the pointer is non-null and delete the
    host's null branch (or, inside the branch that proved it null, the whole block: a `ud2`). So a parameter is a
    hazard when it is an argument of any call (the callee may test it), appears in any condition (`if`, loop, ternary, `&&`, `||`, `!`) other than as the base of a
    member access, index or `*`, or when the host writes it (`p = ...`, `p++`, `&p`). The test is deliberately
    coarse: when in doubt the pointer is dropped.
    """
    names = {p.name for p in params(fd)}
    out: set[str] = set()
    parent: dict[int, c_ast.Node] = {}
    stack = [fd.body]
    nodes: list[c_ast.Node] = []
    while stack:
        n = stack.pop()
        if id(n) in skip:
            continue
        nodes.append(n)
        for _, child in n.children():
            if id(child) not in skip:
                parent[id(child)] = n
                stack.append(child)

    def deref_base(n: c_ast.ID) -> bool:
        p = parent.get(id(n))
        return ((isinstance(p, c_ast.StructRef) and p.name is n) or (isinstance(p, c_ast.ArrayRef) and p.name is n)
                or (isinstance(p, c_ast.UnaryOp) and p.op == "*"))

    def in_condition(n: c_ast.Node) -> bool:
        child = n
        while True:
            p = parent.get(id(child))
            if p is None:
                return False
            if isinstance(p, c_ast.FuncCall) and child is p.args:
                return True  # a callee may test it (an inlined `q != 0` helper has the same effect as `p == 0` here)
            if isinstance(p, (c_ast.If, c_ast.While, c_ast.DoWhile, c_ast.For)) and child is getattr(p, "cond", None):
                return True
            if isinstance(p, c_ast.TernaryOp) and child is p.cond:
                return True
            if isinstance(p, c_ast.UnaryOp) and p.op == "!":
                return True
            if isinstance(p, c_ast.BinaryOp) and p.op in ("&&", "||", "==", "!=", "<", ">", "<=", ">="):
                return True
            if isinstance(p, (c_ast.Compound, c_ast.Return, c_ast.Decl, c_ast.FuncCall)):
                return False
            child = p

    for n in nodes:
        if isinstance(n, c_ast.ID) and n.name in names and not deref_base(n):
            p = parent.get(id(n))
            if in_condition(n):
                out.add(n.name)
            elif isinstance(p, c_ast.Assignment) and p.lvalue is n:
                out.add(n.name)
            elif isinstance(p, c_ast.UnaryOp) and p.op in ("p++", "p--", "++", "--", "&"):
                out.add(n.name)
    return out


def scan(fd: c_ast.FuncDef, typedefs: dict, skip: set[int], min_top: int) -> Scan:
    """Every insertion site of `fd` with the host names usable there, and every `if`, in program order.

    `skip` holds ids of earlier fragments' nodes, which are not host code. Sites after an unconditional
    jump in the same block are dead and left out, as are sites inside a switch's own block.
    """
    out = Scan()
    switch_blocks = {id(n.stmt) for n in cfront.walk(fd.body) if isinstance(n, c_ast.Switch)}
    counter = [0]
    base: dict[str, str | None] = {}
    hazards = pointer_hazards(fd, skip)
    for p in params(fd):
        k = cfront.classify(param_type(p), typedefs)
        base[p.name] = k if k in ("int", "ptr") and "volatile" not in (p.quals or []) else None
        if base[p.name] == "ptr" and p.name in hazards:
            base[p.name] = "ptrval"  # its address may be read as a number, never dereferenced

    def usable(vis: dict) -> dict[str, str]:
        return {k: v for k, v in vis.items() if v is not None}

    def visit(n: c_ast.Node | None, vis: dict) -> None:
        if n is None or id(n) in skip:
            return
        counter[0] += 1
        if isinstance(n, c_ast.Compound):
            cur = dict(vis)
            own_switch = id(n) in switch_blocks
            dead = False
            for i, it in enumerate(n.block_items or []):
                if id(it) in skip:
                    continue
                if (not own_switch and not dead and (n is not fd.body or i >= min_top)
                        and not _splits_declaration(n.block_items, i)):
                    out.sites.append(Site(n, i, usable(cur), counter[0] + 0.5))
                if isinstance(it, c_ast.Decl) and it.name:
                    cur[it.name] = _decl_kind(it, typedefs)
                visit(it, cur)
                if isinstance(it, (c_ast.Return, c_ast.Goto, c_ast.Break, c_ast.Continue)):
                    dead = True
            if not own_switch and not dead:
                out.sites.append(Site(n, len(n.block_items or []), usable(cur), counter[0] + 0.5))
        elif isinstance(n, c_ast.If):
            out.ifs.append((counter[0], n))
            visit(n.iftrue, vis)
            visit(n.iffalse, vis)
        elif isinstance(n, c_ast.For):
            inner = dict(vis)
            if isinstance(n.init, c_ast.DeclList):
                for d in n.init.decls:
                    if isinstance(d, c_ast.Decl) and d.name:
                        inner[d.name] = _decl_kind(d, typedefs)
            visit(n.stmt, inner)
        elif isinstance(n, (c_ast.While, c_ast.DoWhile, c_ast.Label, c_ast.Switch)):
            visit(n.stmt, vis)
        elif isinstance(n, (c_ast.Case, c_ast.Default)):
            for s in n.stmts or []:
                visit(s, vis)

    visit(fd.body, base)
    return out


# --------------------------------------------------------------------------- host sinks


def unsigned_bits(t: c_ast.Node, typedefs: dict) -> int:
    """32 or 64 for an `unsigned int` or `unsigned long` family type (typedefs followed), else 0."""
    t = cfront.resolve_type(t, typedefs)
    if isinstance(t, c_ast.TypeDecl) and isinstance(t.type, c_ast.IdentifierType):
        names = cfront.canon_int(list(t.type.names))
        if names == ["unsigned"] or names == ["unsigned", "int"]:
            return 32
        if names == ["unsigned", "long"] or names == ["unsigned", "long", "long"]:
            return 64
    return 0


def _signed64(t: c_ast.Node, typedefs: dict) -> bool:
    t = cfront.resolve_type(t, typedefs)
    if isinstance(t, c_ast.TypeDecl) and isinstance(t.type, c_ast.IdentifierType):
        names = cfront.canon_int(list(t.type.names))
        return "unsigned" not in names and "long" in names
    return False


_SAFE_BIN = frozenset({"^", "|", "&", "+", "-", "*", "==", "!=", "<", ">", "<=", ">=", "&&", "||"})
_LEFT_ONLY = frozenset({"<<", ">>", "/", "%"})
_PLAIN_ASSIGN = frozenset({"=", "+=", "-=", "*=", "^=", "|=", "&="})
_STMT_EDGES = {c_ast.Compound: None, c_ast.If: {"iftrue", "iffalse"}, c_ast.For: {"init", "next", "stmt"},
               c_ast.While: {"stmt"}, c_ast.DoWhile: {"stmt"}, c_ast.Label: {"stmt"}}


def _statement_level(link: tuple[c_ast.Node, str] | None) -> bool:
    """True where an expression is a whole statement (its value is discarded), given its (parent, edge name)."""
    if link is None:
        return False
    parent, name = link
    if isinstance(parent, (c_ast.Case, c_ast.Default)):
        return True
    edges = _STMT_EDGES.get(type(parent), set())
    return edges is None or name.split("[")[0] in edges


def _benign(e: c_ast.Node, types: dict, typedefs: dict) -> bool:
    """An operand whose type cannot be a signed 64-bit integer (so `u32 op e` stays unsigned 32-bit)."""
    if isinstance(e, c_ast.Constant):
        return not e.value.lower().rstrip("u").endswith("l")
    if isinstance(e, c_ast.ID):
        return e.name not in types or not _signed64(types[e.name], typedefs)
    if isinstance(e, c_ast.BinaryOp):
        return _benign(e.left, types, typedefs) and _benign(e.right, types, typedefs)
    if isinstance(e, c_ast.UnaryOp):
        return e.op in ("-", "~", "+") and _benign(e.expr, types, typedefs)
    if isinstance(e, c_ast.Cast):
        return unsigned_bits(e.to_type, typedefs) > 0 and _benign(e.expr, types, typedefs)
    return False


def safe_sinks(fd: c_ast.FuncDef, typedefs: dict, skip: set[int], unit_types: dict) -> set[str]:
    """Names of unsigned 32/64-bit parameters and locals a fragment may overwrite with any value.

    A name qualifies when every use of it in host code (fragments excluded) is
    a plain write, or a read whose value only reaches a return value, an `if`,
    ternary or `switch` condition, or another qualifying name, through
    unsigned arithmetic (for 32-bit names, only with operands that are not
    signed 64-bit) and `/`, `%`, shifts with the name on the left. The value
    of an assignment or ternary is followed to wherever it goes. Anything
    else (an index, a pointer, a call argument, a loop condition, a shift
    count or divisor, an address, a store through a pointer, an `if`, `switch`
    or ternary condition inside a loop, or an `if` or `switch` condition whose
    branch can jump in a function with a goto) disqualifies it, so overwriting the
    name can neither introduce undefined behaviour nor change how often a
    host loop runs.
    """
    types = var_types(fd)
    bits = {n: unsigned_bits(t, typedefs) for n, t in types.items()}
    cands = {n for n, b in bits.items() if b}
    quals = {p.name: p.quals for p in params(fd)} | {d.name: d.quals for d in cfront.walk(fd.body)
                                                       if isinstance(d, c_ast.Decl) and d.name}
    cands = {n for n in cands if not set(quals.get(n) or []) & {"const", "volatile"}}
    if not cands:
        return set()
    parent: dict[int, tuple[c_ast.Node, str]] = {}
    uses: dict[str, list[c_ast.ID]] = {n: [] for n in cands}
    stack = [fd.body]
    while stack:
        n = stack.pop()
        if id(n) in skip:
            continue
        for name, child in n.children():
            if id(child) in skip:
                continue
            parent[id(child)] = (n, name)
            stack.append(child)
            if isinstance(child, c_ast.ID) and child.name in cands and not cfront_field(n, name):
                uses[child.name].append(child)
    all_types = {**unit_types, **types}

    has_goto = any(isinstance(n, (c_ast.Goto, c_ast.Label)) for n in cfront.walk(fd.body) if id(n) not in skip)

    def in_loop(n: c_ast.Node) -> bool:
        while id(n) in parent:
            n = parent[id(n)][0]
            if isinstance(n, (c_ast.For, c_ast.While, c_ast.DoWhile)):
                return True
        return False

    def jumps(n: c_ast.Node) -> bool:
        """True when a branch of `n` can break, continue, goto or return (fragments' own jumps excluded)."""
        todo = [c for nm, c in n.children() if nm != "cond"]
        while todo:
            x = todo.pop()
            if id(x) in skip:
                continue
            if isinstance(x, (c_ast.Break, c_ast.Continue, c_ast.Goto, c_ast.Return)):
                return True
            todo.extend(c for _, c in x.children())
        return False

    def ok(use: c_ast.ID, sinks: set[str]) -> bool:
        cur: c_ast.Node = use
        while True:
            link = parent.get(id(cur))
            if link is None:
                return False
            p, name = link
            if isinstance(p, c_ast.Assignment):
                if name.startswith("lvalue"):
                    return p.op == "=" or _statement_level(parent.get(id(p)))
                # as a shift count or divisor the value is not free; every other operator keeps it unsigned
                if not (p.op in _PLAIN_ASSIGN and isinstance(p.lvalue, c_ast.ID) and p.lvalue.name in sinks):
                    return False
                if _statement_level(parent.get(id(p))):
                    return True
                # the assignment is itself a value (`buf[(y = x)]`, `a = b = x`): follow it like any other use
            elif isinstance(p, c_ast.UnaryOp):
                if p.op in ("p++", "p--", "++", "--"):
                    return _statement_level(parent.get(id(p)))
                if p.op not in ("-", "~", "!", "+"):
                    return False
            elif isinstance(p, c_ast.BinaryOp):
                if p.op in ("&&", "||") and name == "left" and in_loop(p):
                    return False  # short-circuit: the left operand decides whether the right side's effects run
                if p.op in _LEFT_ONLY:
                    if name != "left":
                        return False
                elif p.op not in _SAFE_BIN:
                    return False
                if p.op in ("+", "-", "*") and bits.get(use.name) == 32:
                    other = p.right if name == "left" else p.left
                    if not _benign(other, all_types, typedefs):
                        return False
            elif isinstance(p, c_ast.TernaryOp):
                if in_loop(p):
                    return False  # a condition inside a loop can change how often it runs (`if (x) k++;`)
                # otherwise the chosen value is derived from the use: follow it
            elif isinstance(p, (c_ast.If, c_ast.Switch)):
                # a condition inside a loop can change how often it runs (a jump, or a counter bumped under it); a condition that can jump in a function with a goto can repeat a goto loop
                return name == "cond" and not in_loop(p) and not (jumps(p) and has_goto)
            elif isinstance(p, c_ast.Return):
                return True
            elif isinstance(p, c_ast.Cast):
                if not unsigned_bits(p.to_type, typedefs):
                    return False
            elif isinstance(p, c_ast.Decl):
                return name == "init" and p.name in sinks
            elif isinstance(p, c_ast.Compound):
                return True
            else:
                return False
            cur = p

    sinks = set(cands)
    changed = True
    while changed:
        changed = False
        for n in sorted(sinks):
            if not all(ok(u, sinks) for u in uses[n]):
                sinks.discard(n)
                changed = True
    return sinks


def cfront_field(parent: c_ast.Node, name: str) -> bool:
    return isinstance(parent, c_ast.StructRef) and name == "field"


# --------------------------------------------------------------------------- struct fields


def struct_fields(unit: c_ast.FileAST, typedefs: dict, t: c_ast.Node) -> list[str]:
    """Plain integer members of the struct a pointer type points to, when the unit defines it."""
    t = cfront.resolve_type(t, typedefs)
    if not isinstance(t, c_ast.PtrDecl):
        return []
    inner = cfront.resolve_type(t.type, typedefs)
    if not (isinstance(inner, c_ast.TypeDecl) and isinstance(inner.type, c_ast.Struct)):
        return []
    s = inner.type
    decls = s.decls
    if decls is None and s.name:
        for n in cfront.walk(unit):
            if isinstance(n, c_ast.Struct) and n.name == s.name and n.decls is not None:
                decls = n.decls
                break
    out = []
    for d in decls or []:
        if (isinstance(d, c_ast.Decl) and d.name and d.bitsize is None and isinstance(d.type, c_ast.TypeDecl)
                and "volatile" not in (d.quals or []) and cfront.classify(d.type, typedefs) == "int"):
            out.append(d.name)
    return out


# --------------------------------------------------------------------------- text


class _Writer:
    """Writes the C text of one fragment's segments. All operands have the fragment's unsigned type."""

    def __init__(self, rng: Rng, names: set[str], width: tuple, t: str, extras: list[str]):
        self.rng = rng
        self.names = names
        self.wtype, self.bits, self.sfx, self.stype = width
        self.t = t
        self.extras = extras
        self.leaves: list[tuple[str, int]] = []

    # constants ------------------------------------------------------------

    def const(self, odd: bool = False) -> str:
        v = self.rng.below(1 << self.bits)
        return f"{hex(v | 1 if odd else v)}{self.sfx}"

    def small(self, lo: int, hi: int) -> int:
        return lo + self.rng.below(hi - lo + 1)

    def lea_const(self) -> str:
        """A multiplier the compiler turns into shifts and adds: a sum or difference of two powers of two."""
        r = self.rng
        a = 2 + r.below(self.bits // 2)
        b = r.below(a)
        v = (1 << a) + (1 << b) if r.chance(0.6) else (1 << a) - (1 << b)
        if v & (v - 1) == 0:
            v += 1
        return f"{v}{self.sfx}"

    def div_const(self) -> str:
        v = 3 + self.rng.below(1 << self.small(3, min(self.bits - 2, 24)))
        if v & (v - 1) == 0:
            v += 1
        return f"{v}{self.sfx}"

    # operands -------------------------------------------------------------

    def src(self) -> str:
        return self.rng.weighted(self.leaves)

    def leaf(self) -> str:
        r = self.rng
        x = r.below(10)
        if x < 3:
            return self.t
        if x < 4 and self.extras:
            return r.choice(self.extras)
        if x < 5:
            return self.const()
        return self.src()

    def expr(self, depth: int) -> str:
        r = self.rng
        if depth <= 0 or (depth < 3 and r.chance(0.2)):
            return self.leaf()
        kind = r.weighted([("bin", 6), ("shift", 2), ("un", 1), ("cmp", 2), ("divmod", 2), ("lea", 2),
                           ("share", 3), ("trunc", 1), ("sar", 1)])
        a = self.expr(depth - 1)
        if kind == "bin":
            return f"({a} {r.choice(['+', '-', '^', '|', '&', '*'])} {self.expr(depth - 1)})"
        if kind == "shift":
            return f"({a} {r.choice(['>>', '<<'])} {self.small(1, self.bits - 1)})"
        if kind == "un":
            return f"({r.choice(['~', '-'])}{a})"
        if kind == "cmp":
            b, x, y = self.expr(depth - 1), self.expr(depth - 1), self.expr(depth - 1)
            op = r.choice(["<", ">", "<=", ">=", "==", "!="])
            if r.chance(0.5):
                return f"(({a} {op} {b}) ? {x} : {y})"
            return f"(({self.wtype})((({self.stype}){a}) {op} (({self.stype}){b})) + {x})"
        if kind == "divmod":
            return f"({a} {r.choice(['/', '%'])} {self.div_const()})"
        if kind == "lea":
            return f"({a} * {self.lea_const()})"
        if kind == "trunc":
            return f"(({self.wtype})({r.choice(['unsigned char', 'unsigned short', 'signed char', 'short'])}){a})"
        if kind == "sar":
            return f"(({self.wtype})((({self.stype}){a}) >> {self.small(1, self.bits - 2)}))"
        # share: one subexpression used twice, so the compiler keeps a DAG, not a tree
        return f"(({a} {r.choice(['+', '^', '-'])} {self.expr(depth - 1)}) {r.choice(['^', '+', '*'])} " \
               f"({a} {r.choice(['>>', '<<'])} {self.small(1, self.bits - 1)}))"

    # statements -----------------------------------------------------------

    def step(self, sinks: list[str]) -> str:
        r, t, w = self.rng, self.t, self.wtype
        items = [("dag", 5), ("mix", 2), ("rot", 1), ("xorshift", 1), ("mul", 1), ("select", 1), ("branch", 1),
                 ("loop", 1), ("divmod", 3), ("lea", 3), ("mask", 3), ("bsel", 2), ("cmpfeed", 2),
                 ("signed", 2), ("eloop", 2), ("nested", 1), ("switch", 2)]
        if sinks:
            items.append(("hostwrite", 5))
        kind = r.weighted(items)
        s = self.small(1, self.bits - 1)
        tgt = r.choice([t, t, *self.extras]) if self.extras else t
        if kind == "dag":
            e = self.expr(self.small(2, 3))
            return f"{tgt} = {t} {r.choice(['^', '+', '-'])} {e};" if tgt == t and r.chance(0.7) else f"{tgt} = {e};"
        if kind == "mix":
            return f"{t} = {t} {r.choice(['+', '-', '^', '|', '&'])} ({self.src()} {r.choice(['+', '^'])} {self.const()});"
        if kind == "rot":
            return f"{t} = ({t} << {s}) | ({t} >> {self.bits - s});"
        if kind == "xorshift":
            return f"{t} ^= {t} {r.choice(['>>', '<<'])} {s};"
        if kind == "mul":
            return f"{t} = {t} * {self.const(odd=True)};"
        if kind == "select":
            u = self.src()
            return f"{t} = ({t} {r.choice(['>', '<'])} {u}) ? {t} - {u} : {u} {r.choice(['-', '^'])} {t};"
        if kind == "branch":
            return (f"if ({t} & ((({w})1) << {r.below(self.bits)})) {t} = {t} * {self.const(odd=True)}; "
                    f"else {t} = {t} ^ {self.const()};")
        if kind == "loop":
            j = fresh_name("j", self.names)
            return (f"for (unsigned int {j} = 0; {j} < {self.small(2, 8)}u; {j}++) "
                    f"{t} = {t} * {self.const(odd=True)} + ({t} >> {s});")
        if kind == "divmod":
            u = self.src()
            return f"{tgt} = ({t} / {self.div_const()}) {r.choice(['+', '^'])} ({u} % {self.div_const()});"
        if kind == "lea":
            return f"{tgt} = {t} * {self.lea_const()} {r.choice(['+', '^'])} {self.src()};"
        if kind == "mask":
            k = self.small(3, self.bits // 2)
            return f"{tgt} = ({t} >> {self.small(1, self.bits - k)}) & {hex((1 << k) - 1)}{self.sfx};"
        if kind == "bsel":
            m = self.rng.below(1 << self.bits) | 1
            full = (1 << self.bits) - 1
            return f"{tgt} = ({t} & {hex(m)}{self.sfx}) | ({self.src()} & {hex(full ^ m)}{self.sfx});"
        if kind == "cmpfeed":
            u = self.src()
            op = r.choice(["<", ">", "<=", ">=", "==", "!="])
            if r.chance(0.5):
                return f"{t} = {t} + ({t} {op} {u}) * {self.lea_const()};"
            return f"{t} = {t} ^ (({self.stype}){u} {op} ({self.stype}){t} ? {self.const()} : {self.const()});"
        if kind == "signed":
            pick = r.below(4)
            if pick == 0:
                return f"{t} = ({w})((({self.stype}){t}) >> {self.small(1, self.bits - 2)}) + {self.src()};"
            if pick == 1:
                return f"{t} = ({w})((({self.stype}){t}) / {self.small(3, 1 << 20)}) ^ {self.src()};"
            if pick == 2:
                return f"{t} = ({w})((({self.stype}){self.src()}) % {self.small(3, 1 << 20)}) + {t};"
            return f"{t} = ({w})(({r.choice(['unsigned char', 'short', 'signed char', 'unsigned short'])}){t}) ^ {self.src()};"
        if kind == "eloop":
            j = fresh_name("j", self.names)
            mask = (1 << self.small(2, 5)) - 1
            return (f"for (unsigned int {j} = 0; {j} < {self.small(3, 9)}u; {j}++) {{ "
                    f"{t} = {t} * {self.const(odd=True)} + ({t} >> {s}); "
                    f"if (({t} & {mask}{self.sfx}) == {r.below(mask + 1)}{self.sfx}) break; }}")
        if kind == "nested":
            j, k = fresh_name("j", self.names), fresh_name("k", self.names)
            return (f"for (unsigned int {j} = 0; {j} < {self.small(2, 4)}u; {j}++) "
                    f"for (unsigned int {k} = 0; {k} < {self.small(2, 4)}u; {k}++) "
                    f"{t} = ({t} ^ ({t} << {s})) + ({w})({j} + {k}) * {self.const(odd=True)};")
        if kind == "switch":
            n = self.small(2, 3)
            cases = "".join(f"case {i}: {t} = {self.expr(2)}; break; " for i in range(n))
            return f"switch ({t} & 3{self.sfx}) {{ {cases}default: {t} = {self.expr(2)}; break; }}"
        x = r.choice(sinks)  # hostwrite
        return f"{x} = {x} {r.choice(_SINK_OPS)} {t};"


def _leaves(w: _Writer, site: Site, accs: list[str], fields: dict[str, list[str]], plain_params: set[str],
            own: set[str]) -> list[tuple[str, int]]:
    """Operands a segment at `site` reads, as (text of the wtype value, weight)."""
    out: list[tuple[str, int]] = []
    for name, kind in sorted(site.vis.items()):
        if name in own:
            continue
        if kind == "int":
            out.append((f"(({w.wtype}){name})", 1 if name in plain_params else 3))
        elif kind in ("ptr", "ptrval"):
            out.append((f"(({w.wtype})(unsigned long){name})", 1))
            if kind == "ptrval":
                continue
            out.append((f"(({w.wtype})((const unsigned char *){name})[{w.rng.below(16)}])", 1))
            for f in fields.get(name, []):
                out.append((f"(({w.wtype}){name}->{f})", 3))
    out += [(f"(({w.wtype}){a})", 1) for a in accs]
    return out


def _parse_stmts(text: str) -> c_ast.Compound:
    return cfront.parse(f"void f(void) {{ {text} }}").ext[0].body


def synth_fragment(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """Insert one fragment into `fd`: a chain of segments at program points of the host, entangled with its data flow."""
    typedefs = ctx["typedefs"]
    unit = ctx["unit"]
    rkind = cfront.classify(return_type(fd), typedefs)
    if rkind not in ("int", "float", "ptr", "void"):
        return False
    fname = fd.decl.name
    skip: set[int] = ctx.setdefault("synth_nodes", set())
    tops: dict[str, int] = ctx.setdefault("synth_top", {})
    accs: list[str] = ctx.setdefault("synth_accs", {}).setdefault(fname, [])
    fields = {p.name: struct_fields(unit, typedefs, param_type(p)) for p in params(fd)
              if cfront.classify(param_type(p), typedefs) == "ptr"}
    plain_params = {p.name for p in params(fd)}

    names = all_names(unit)
    wtype = rng.choice(_WIDTHS)
    t = fresh_name("t", names)
    extras = [fresh_name("e", names) for _ in range(rng.below(3))]
    acc = fresh_name("acc", names)
    top_decls = [
        mk_decl(acc, c_ast.TypeDecl(acc, [], None, c_ast.IdentifierType(["unsigned", "long"])),
                c_ast.Constant("int", str(rng.below(1 << 16)))),
    ]
    for v in (t, *extras):
        top_decls.append(
            mk_decl(v, c_ast.TypeDecl(v, [], None, c_ast.IdentifierType(wtype[0].split())),
                    c_ast.Constant("int", f"{rng.below(1 << 16)}")))
    original_items = fd.body.block_items
    fd.body.block_items = [*top_decls, *(original_items or [])]
    sc = scan(fd, typedefs, skip, tops.get(fname, 0) + len(top_decls))
    if not sc.sites:
        fd.body.block_items = original_items  # no orphan locals on failure
        return False
    tops[fname] = tops.get(fname, 0) + len(top_decls)
    own_vars: set[str] = ctx.setdefault("synth_vars", set())
    own_vars.update((acc, t, *extras))
    sinks = safe_sinks(fd, typedefs, skip, _file_types(unit)) - own_vars
    n_seg = min(len(sc.sites), 1 + rng.below(3))
    chosen: dict[tuple[int, int], Site] = {}
    for _ in range(n_seg * 4):
        s = rng.choice(sc.sites)
        chosen.setdefault((id(s.block), s.pos), s)
        if len(chosen) == n_seg:
            break
    segs = sorted(chosen.values(), key=lambda s: s.order)

    w = _Writer(rng, names, wtype, t, extras)
    texts: list[str] = []
    for i, site in enumerate(segs):
        w.leaves = _leaves(w, site, accs, fields, plain_params, {t, acc, *extras}) or [("1", 1)]
        usable_sinks = sorted(n for n in sinks if site.vis.get(n) == "int")
        lines: list[str] = []
        if i == 0:
            lines.append(f"{t} = {w.src()} {rng.choice(['^', '+', '-'])} {w.const()};")
            lines += [f"{e} = {w.src()} {rng.choice(['^', '+'])} {w.const()};" for e in extras]
        lines += [w.step(usable_sinks) for _ in range(2 + rng.below(4))]
        if i == len(segs) - 1:
            tail = f"{t}" if not extras else f"({t} {rng.choice(['^', '+'])} {rng.choice(extras)})"
            lines.append(f"{acc} = {acc} {rng.choice(['^', '+', '-'])} (unsigned long){tail};")
        texts.append("{ " + " ".join(lines) + " }")

    nodes = [_parse_stmts(x) for x in texts]
    tail_anchor = segs[-1].order
    fold_returns = rkind in ("int", "float") and rng.chance(0.6)
    exit_if = None
    if not fold_returns:
        if rkind == "void":
            ret = c_ast.Return(None)
        elif rkind == "ptr":
            ret = c_ast.Return(c_ast.Constant("int", "0"))
        else:
            ret = c_ast.Return(c_ast.Cast(typename(return_type(fd)), c_ast.ID(acc)))
        cond = c_ast.BinaryOp("==", c_ast.BinaryOp("&", c_ast.ID(acc), c_ast.Constant("int", hex(0xff))),
                              c_ast.Constant("int", str(rng.below(256))))
        exit_if = c_ast.If(cond, block(ret), None)
    # The finished value also steers up to two later host conditions.
    later = [n for o, n in sc.ifs if o > tail_anchor and not isinstance(n.cond, _NO_FOLD)]
    steer = [rng.choice(later) for _ in range(min(len(later), rng.below(3)))] if later else []

    for site, node in sorted(zip(segs, nodes), key=lambda p: (id(p[0].block), -p[0].pos)):
        add: list[c_ast.Node] = [node]
        if site is segs[-1] and exit_if is not None:
            add.append(exit_if)
        items = site.block.block_items or []
        site.block.block_items = items[: site.pos] + add + items[site.pos :]
    skip.update(id(n) for n in nodes)
    if exit_if is not None:
        skip.add(id(exit_if))
        skip.update(id(n) for n in cfront.walk(exit_if))
    for n in nodes:
        skip.update(id(x) for x in cfront.walk(n))
    for node in dict.fromkeys(steer):
        bit = c_ast.BinaryOp("&", c_ast.BinaryOp(">>", c_ast.ID(acc), c_ast.Constant("int", str(rng.below(64)))),
                             c_ast.Constant("int", "1"))
        node.cond = c_ast.BinaryOp("^", c_ast.BinaryOp("!=", node.cond, c_ast.Constant("int", "0")), bit)
    if fold_returns:
        op = "+" if rkind == "float" else rng.choice(["^", "+", "-"])
        for slot in list(stmt_slots(fd.body)):
            node = slot.get()
            if isinstance(node, c_ast.Return) and node.expr is not None and id(node) not in skip:
                node.expr = c_ast.BinaryOp(op, node.expr, c_ast.Cast(typename(return_type(fd)), c_ast.ID(acc)))
    accs.append(acc)
    host_names = {n for site in segs for n, k in site.vis.items() if k == "int"} - set(accs) - {t, acc, *extras}
    used = {n.name for x in nodes for n in cfront.walk(x) if isinstance(n, c_ast.ID)}
    ctx.setdefault("synth_log", []).append({
        "function": fname, "segments": len(segs), "temps": [t, *extras], "acc": acc,
        "host_reads": sorted(used & (host_names | set(plain_params))),
        "field_reads": sorted({n.field.name for x in nodes for n in cfront.walk(x) if isinstance(n, c_ast.StructRef)}),
        "sink_writes": sorted({n.lvalue.name for x in nodes for n in cfront.walk(x)
                               if isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID)} & sinks), "steered_ifs": len(set(map(id, steer))),
    })
    return True


def _file_types(unit: c_ast.FileAST) -> dict[str, c_ast.Node]:
    return {e.name: e.type for e in unit.ext if isinstance(e, c_ast.Decl) and e.name}
