"""Seeds, deterministic randomness and the AST plumbing the grammar's operators share."""

from __future__ import annotations

import copy
import hashlib
import struct
from collections.abc import Iterator, Sequence
from dataclasses import dataclass
from typing import TypeVar

from pycparser import c_ast

from kober.taskgen import cfront

T = TypeVar("T")

SEED_DOMAIN = b"kober/taskgen/v1"


def derive_seed(validator_seed: bytes, hotkey: str, tempo: int) -> bytes:
    """H(seed || hotkey || tempo), length-prefixed so no two inputs share an encoding."""
    hk = hotkey.encode()
    msg = SEED_DOMAIN + struct.pack(">I", len(validator_seed)) + validator_seed
    msg += struct.pack(">I", len(hk)) + hk + struct.pack(">Q", tempo)
    return hashlib.sha256(msg).digest()


class Rng:
    """Deterministic randomness from SHA-256 in counter mode (stable across Python versions)."""

    def __init__(self, seed: bytes):
        self.seed = seed
        self._ctr = 0

    def child(self, label: str | int) -> Rng:
        return Rng(hashlib.sha256(self.seed + b"/" + str(label).encode()).digest())

    def _u64(self) -> int:
        self._ctr += 1
        return int.from_bytes(hashlib.sha256(self.seed + self._ctr.to_bytes(8, "big")).digest()[:8], "big")

    def below(self, n: int) -> int:
        if n <= 0:
            raise ValueError("below(n) needs n > 0")
        limit = (1 << 64) - ((1 << 64) % n)
        while True:
            x = self._u64()
            if x < limit:
                return x % n

    def random(self) -> float:
        return (self._u64() >> 11) / float(1 << 53)

    def chance(self, p: float) -> bool:
        return self.random() < p

    def choice(self, seq: Sequence[T]) -> T:
        return seq[self.below(len(seq))]

    def weighted(self, items: Sequence[tuple[T, int]]) -> T:
        total = sum(w for _, w in items)
        x = self.below(total)
        for item, w in items:
            if x < w:
                return item
            x -= w
        raise AssertionError("unreachable")


# --------------------------------------------------------------------------- AST plumbing


@dataclass
class Slot:
    """A place that holds one statement: a list element or a node attribute."""

    owner: object
    key: int | str

    def get(self) -> c_ast.Node:
        return self.owner[self.key] if isinstance(self.key, int) else getattr(self.owner, self.key)

    def set(self, node: c_ast.Node) -> None:
        if isinstance(self.key, int):
            self.owner[self.key] = node
        else:
            setattr(self.owner, self.key, node)


def stmt_slots(root: c_ast.Node) -> Iterator[Slot]:
    for n in cfront.walk(root):
        if isinstance(n, c_ast.Compound) and n.block_items:
            for i in range(len(n.block_items)):
                yield Slot(n.block_items, i)
        elif isinstance(n, (c_ast.Case, c_ast.Default)) and n.stmts:
            for i in range(len(n.stmts)):
                yield Slot(n.stmts, i)
        if isinstance(n, (c_ast.If, c_ast.For, c_ast.While, c_ast.DoWhile, c_ast.Label, c_ast.Switch)):
            for attr in ("iftrue", "iffalse", "stmt"):
                if getattr(n, attr, None) is not None:
                    yield Slot(n, attr)


def block(*stmts: c_ast.Node) -> c_ast.Compound:
    items: list[c_ast.Node] = []
    for s in stmts:
        if isinstance(s, c_ast.Compound):
            items.extend(s.block_items or [])
        elif s is not None:
            items.append(s)
    return c_ast.Compound(items)


def as_block(s: c_ast.Node | None) -> c_ast.Compound:
    if isinstance(s, c_ast.Compound):
        return s
    return c_ast.Compound([s] if s is not None else [])


def walk_own(node: c_ast.Node, stop: tuple[type, ...]) -> Iterator[c_ast.Node]:
    """Walk a subtree but do not descend into nodes of the `stop` types (the root itself is walked)."""
    stack = [node]
    while stack:
        n = stack.pop()
        yield n
        for _, child in n.children():
            if not isinstance(child, stop):
                stack.append(child)


LOOPS = (c_ast.For, c_ast.While, c_ast.DoWhile)


def has_own_continue(body: c_ast.Node) -> bool:
    return any(isinstance(n, c_ast.Continue) for n in walk_own(body, LOOPS))


def has_own_break(body: c_ast.Node) -> bool:
    return any(isinstance(n, c_ast.Break) for n in walk_own(body, (*LOOPS, c_ast.Switch)))


def side_effect_free(e: c_ast.Node) -> bool:
    for n in cfront.walk(e):
        if isinstance(n, (c_ast.FuncCall, c_ast.Assignment)):
            return False
        if isinstance(n, c_ast.UnaryOp) and n.op in ("++", "--", "p++", "p--"):
            return False
    return True


def mentions(e: c_ast.Node, name: str) -> bool:
    return any(isinstance(n, c_ast.ID) and n.name == name for n in cfront.walk(e))


def int_const(c: c_ast.Node) -> int | None:
    if not isinstance(c, c_ast.Constant) or c.type == "char" or "." in c.value:
        return None
    text = c.value.rstrip("uUlL")
    try:
        if text.lower().startswith("0x"):
            return int(text, 16)
        if len(text) > 1 and text.startswith("0"):
            return int(text, 8)
        return int(text)
    except ValueError:
        return None


def suffix_of(c: c_ast.Constant) -> str:
    v = c.value
    i = len(v)
    while i and v[i - 1] in "uUlL":
        i -= 1
    return v[i:]


def mk_decl(name: str, type_node: c_ast.Node, init: c_ast.Node | None) -> c_ast.Decl:
    t = copy.deepcopy(type_node)
    set_declname(t, name)
    return c_ast.Decl(name, [], [], [], [], t, init, None)


def set_declname(t: c_ast.Node, name: str | None) -> None:
    for n in cfront.walk(t):
        if isinstance(n, c_ast.TypeDecl):
            n.declname = name
            return
        if isinstance(n, c_ast.FuncDecl):
            set_declname(n.type, name)
            return


def typename(t: c_ast.Node) -> c_ast.Typename:
    t = copy.deepcopy(t)
    set_declname(t, None)
    return c_ast.Typename(None, [], None, t)


def param_type(decl: c_ast.Decl) -> c_ast.Node:
    """Declared type of a parameter with arrays adjusted to pointers (C11 6.7.6.3p7)."""
    t = decl.type
    if isinstance(t, c_ast.ArrayDecl):
        return c_ast.PtrDecl(list(t.dim_quals or []), t.type)
    return t


def return_type(fd: c_ast.FuncDef) -> c_ast.Node:
    return fd.decl.type.type


def params(fd: c_ast.FuncDef) -> list[c_ast.Decl]:
    args = fd.decl.type.args
    if args is None:
        return []
    return [p for p in args.params if isinstance(p, c_ast.Decl) and p.name]


# Declarations under these nodes are struct members or prototype parameters, not locals.
_NOT_LOCAL = (c_ast.Struct, c_ast.Union, c_ast.FuncDecl)


def local_decls(fd: c_ast.FuncDef) -> list[c_ast.Decl]:
    """Every block-scope object declaration in the body, in source order."""
    return [n for n in walk_own(fd.body, _NOT_LOCAL)
            if isinstance(n, c_ast.Decl) and n.name and not isinstance(n.type, c_ast.FuncDecl)]


def local_names(fd: c_ast.FuncDef) -> set[str]:
    return {p.name for p in params(fd)} | {d.name for d in local_decls(fd)}


def var_types(fd: c_ast.FuncDef) -> dict[str, c_ast.Node]:
    """Declared type of each parameter and local whose name is declared exactly once in the function."""
    seen: dict[str, int] = {}
    types: dict[str, c_ast.Node] = {}
    for p in params(fd):
        seen[p.name] = seen.get(p.name, 0) + 1
        types[p.name] = param_type(p)
    for d in local_decls(fd):
        seen[d.name] = seen.get(d.name, 0) + 1
        types[d.name] = d.type
    return {k: v for k, v in types.items() if seen[k] == 1}


def set_child(parent: c_ast.Node, name: str, new: c_ast.Node) -> None:
    """Replace the child that `parent.children()` reports as `name` (e.g. 'left' or 'exprs[2]')."""
    if "[" in name:
        attr, idx = name[:-1].split("[")
        getattr(parent, attr)[int(idx)] = new
    else:
        setattr(parent, name, new)


def parent_links(root: c_ast.Node) -> Iterator[tuple[c_ast.Node, str, c_ast.Node]]:
    """(parent, child name, child) for every edge below `root`, in a fixed order."""
    stack = [root]
    while stack:
        n = stack.pop()
        kids = list(n.children())
        for name, child in kids:
            yield n, name, child
        stack.extend(child for _, child in reversed(kids))


def is_field_position(parent: c_ast.Node, name: str) -> bool:
    """True where an ID names a struct member or a designator rather than a variable."""
    if isinstance(parent, c_ast.StructRef) and name == "field":
        return True
    return isinstance(parent, c_ast.NamedInitializer) and name.startswith("name")


INT_OPS = ("+", "-", "*", "^", "|", "&", "<<", ">>")


def is_int_expr(e: c_ast.Node, int_vars: set[str]) -> bool:
    """A side-effect-free arithmetic expression over integer variables and integer constants."""
    if isinstance(e, c_ast.Constant):
        return int_const(e) is not None
    if isinstance(e, c_ast.ID):
        return e.name in int_vars
    if isinstance(e, c_ast.BinaryOp):
        return e.op in INT_OPS and is_int_expr(e.left, int_vars) and is_int_expr(e.right, int_vars)
    if isinstance(e, c_ast.UnaryOp):
        return e.op in ("-", "~") and is_int_expr(e.expr, int_vars)
    return False


def int_vars(fd: c_ast.FuncDef, typedefs: dict[str, c_ast.Node]) -> set[str]:
    return {k for k, t in var_types(fd).items() if cfront.classify(t, typedefs) == "int"}


def unit_functions(unit: c_ast.FileAST) -> list[c_ast.FuncDef]:
    return [e for e in unit.ext if isinstance(e, c_ast.FuncDef)]


def label_names(node: c_ast.Node) -> set[str]:
    return {n.name for n in cfront.walk(node) if isinstance(n, c_ast.Label)}


def all_names(node: c_ast.Node) -> set[str]:
    """Every identifier, label and type name in a subtree (for picking names that cannot clash)."""
    out: set[str] = set()
    for n in cfront.walk(node):
        if isinstance(n, (c_ast.ID, c_ast.Label, c_ast.Goto, c_ast.Enumerator)):
            out.add(n.name)
        elif isinstance(n, (c_ast.Decl, c_ast.Typedef)) and n.name:
            out.add(n.name)
        elif isinstance(n, c_ast.IdentifierType):
            out.update(n.names)
    return out


def fresh_name(base: str, taken: set[str]) -> str:
    name, i = base, 0
    while name in taken:
        i += 1
        name = f"{base}_{i}"
    taken.add(name)
    return name


def find_funcdef(ast: c_ast.FileAST, name: str) -> c_ast.FuncDef:
    for e in ast.ext:
        if isinstance(e, c_ast.FuncDef) and e.decl.name == name:
            return e
    raise KeyError(name)

