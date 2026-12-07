"""The Proving Ground mutation grammar.

The grammar is public by design; a validator's secret is only its seed. Every
operator below rewrites a pycparser AST in place and reports whether it found a
site to apply to. `mutate` composes them deterministically from a seed:

1. fuse: splice the bodies of one or two donor corpus functions into the host,
   binding donor parameters to host parameters or constants, and feed the
   donor's result back into the host (xor/add into its returns, or an early-exit
   guard) so the fused code stays live;
2. control-flow rewrites (1 to 4): for->while, while->for, loop inversion,
   do-while->for(;;), if-chain->switch, switch->if-chain, single exit,
   if/else swap;
3. small edits (2 to 6): expression split/merge, compound-assignment
   expansion/contraction, constant and operator perturbation, integer-width
   changes of locals and parameters.

Renaming of every identifier happens afterwards, in gate.strip.
"""

from __future__ import annotations

import copy
import hashlib
import struct
from collections.abc import Callable, Iterator, Sequence
from dataclasses import dataclass, field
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


def local_names(fd: c_ast.FuncDef) -> set[str]:
    names = {p.name for p in params(fd)}
    for n in walk_own(fd.body, (c_ast.Struct, c_ast.Union)):
        if isinstance(n, c_ast.Decl) and n.name and not isinstance(n.type, c_ast.FuncDecl):
            names.add(n.name)
    return names


def label_names(node: c_ast.Node) -> set[str]:
    return {n.name for n in cfront.walk(node) if isinstance(n, c_ast.Label)}


def all_names(node: c_ast.Node) -> set[str]:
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


# --------------------------------------------------------------------------- fusion


class Fusion:
    """Splice one donor function into the host function of a unit."""

    def __init__(self, unit: c_ast.FileAST, host: str, tag: str):
        self.unit = unit
        self.host = host
        self.tag = tag

    def merge_items(self, donor_unit: c_ast.FileAST, donor_fn: str) -> None:
        """Add the donor unit's top-level items before the host, renaming clashes."""
        host_idx = next(i for i, e in enumerate(self.unit.ext)
                        if isinstance(e, c_ast.FuncDef) and e.decl.name == self.host)
        existing: dict[str, list[str]] = {}
        for e in self.unit.ext:
            sig = _item_signature(e)
            for name in cfront.defines(e):
                existing.setdefault(name, []).append(sig)
        clashes: dict[str, str] = {}
        keep: list[c_ast.Node] = []
        for e in donor_unit.ext:
            if isinstance(e, c_ast.FuncDef) and e.decl.name == donor_fn:
                continue
            names = cfront.defines(e)
            sig = _item_signature(e)
            if names and all(sig in existing.get(n, []) for n in names):
                continue  # identical item already present
            for n in names:
                if n in existing or n == self.host:
                    clashes[n] = f"{n}_{self.tag}"
            keep.append(e)
        if clashes:
            plain = {k: v for k, v in clashes.items() if " " not in k}
            tags = {k.split(" ", 1)[1]: v.split(" ", 1)[1] for k, v in clashes.items() if " " in k}
            for e in donor_unit.ext:
                cfront.rename(e, ids=plain, tags=tags)
        self.unit.ext[host_idx:host_idx] = keep

    def splice(self, donor: c_ast.FuncDef, typedefs: dict[str, c_ast.Node], rng: Rng) -> bool:
        host = find_funcdef(self.unit, self.host)
        hparams = params(host)
        hkind = {p.name: cfront.classify(param_type(p), typedefs) for p in hparams}
        donor = copy.deepcopy(donor)
        tag = self.tag
        dparams = params(donor)
        rkind = cfront.classify(return_type(donor), typedefs)
        if rkind not in ("int", "float", "ptr", "void"):
            return False
        locals_map = {n: f"{n}_{tag}" for n in local_names(donor)}
        labels_map = {n: f"{n}_{tag}" for n in label_names(donor.body)}
        # names introduced below must not collide with host names or the donor's renamed ones
        taken = all_names(self.unit) | all_names(donor) | set(locals_map.values()) | set(labels_map.values())
        bindings: list[c_ast.Node] = []
        scratch: str | None = None
        for p in dparams:
            kind = cfront.classify(param_type(p), typedefs)
            ptype = param_type(p)
            if kind == "ptr":
                pool = [n for n, k in hkind.items() if k == "ptr"]
                if pool:
                    init: c_ast.Node = c_ast.Cast(typename(ptype), c_ast.ID(rng.choice(pool)))
                else:  # no pointer to bind: point at a zeroed scratch buffer
                    if scratch is None:
                        scratch = fresh_name(f"buf_{tag}", taken)
                    init = c_ast.Cast(typename(ptype), c_ast.ID(scratch))
            elif kind in ("int", "float"):
                pool = [n for n, k in hkind.items() if k in ("int", "float")]
                if pool and not rng.chance(0.3):
                    init = c_ast.Cast(typename(ptype), c_ast.ID(rng.choice(pool)))
                else:
                    init = c_ast.Constant("int", str(1 + rng.below(63)))
            else:
                return False
            decl = mk_decl(p.name, ptype, init)
            decl.quals = [q for q in p.quals if q != "register"]
            bindings.append(decl)
        cfront.rename(donor.body, ids=locals_map, labels=labels_map)
        for d in bindings:  # the initializers name host identifiers, so only the declarator is renamed
            d.name = locals_map[d.name]
            set_declname(d.type, d.name)
        result = fresh_name(f"res_{tag}", taken)
        end = fresh_name(f"end_{tag}", taken)
        for slot in list(stmt_slots(donor.body)):
            node = slot.get()
            if isinstance(node, c_ast.Return):
                if rkind == "void" or node.expr is None:
                    slot.set(c_ast.Goto(end))
                else:
                    assign = c_ast.Assignment("=", c_ast.ID(result), c_ast.Cast(typename(return_type(donor)), node.expr))
                    slot.set(block(assign, c_ast.Goto(end)))
        if scratch is not None:
            buf_type = c_ast.ArrayDecl(c_ast.TypeDecl(scratch, [], None, c_ast.IdentifierType(["long"])),
                                       c_ast.Constant("int", "64"), [])
            zero = c_ast.InitList([c_ast.Constant("int", "0")])
            bindings.insert(0, c_ast.Decl(scratch, [], [], [], [], buf_type, zero, None))
        fused = c_ast.Compound([*bindings, donor.body, c_ast.Label(end, c_ast.EmptyStatement())])
        body = host.body.block_items or []
        pos = rng.below(max(1, len(body)))
        if rkind == "void":
            host.body.block_items = body[:pos] + [fused] + body[pos:]
            return True
        # the result lives at function scope: the feedback may rewrite any return of the host
        result_decl = mk_decl(result, return_type(donor), c_ast.Constant("int", "0"))
        feedback = self._feedback(host, result, rkind, typedefs, rng)
        host.body.block_items = [result_decl, *body[:pos], fused, feedback, *body[pos:]]
        return True

    def _feedback(self, host: c_ast.FuncDef, result: str, rkind: str, typedefs: dict[str, c_ast.Node],
                  rng: Rng) -> c_ast.Node:
        hk = cfront.classify(return_type(host), typedefs)
        if hk in ("int", "float") and rkind in ("int", "float") and rng.chance(0.5):
            op = "+" if "float" in (hk, rkind) else rng.choice(["^", "+", "-", "|"])
            rt = return_type(host)
            for slot in list(stmt_slots(host.body)):
                node = slot.get()
                if isinstance(node, c_ast.Return) and node.expr is not None:
                    node.expr = c_ast.BinaryOp(op, node.expr, c_ast.Cast(typename(rt), c_ast.ID(result)))
            return c_ast.EmptyStatement()
        if rkind == "ptr":
            cond = c_ast.BinaryOp("==", c_ast.ID(result), c_ast.Constant("int", "0"))
        else:
            cond = c_ast.BinaryOp(rng.choice(["==", ">", "<"]), c_ast.ID(result),
                                  c_ast.Constant("int", str(rng.below(16))))
        if hk == "void":
            ret = c_ast.Return(None)
        elif hk == "ptr":
            ret = c_ast.Return(c_ast.Constant("int", "0"))
        elif hk in ("int", "float") and rkind in ("int", "float"):
            ret = c_ast.Return(c_ast.Cast(typename(return_type(host)), c_ast.ID(result)))
        else:
            ret = c_ast.Return(c_ast.Constant("int", str(rng.below(4))))
        return c_ast.If(cond, block(ret), None)


def _item_signature(e: c_ast.Node) -> str:
    if isinstance(e, c_ast.Decl) and isinstance(e.type, c_ast.FuncDecl):
        return "proto:" + cfront.type_text(e.type)
    return cfront.generate([e])


# --------------------------------------------------------------------------- control-flow rewrites

Rewrite = Callable[[c_ast.FuncDef, Rng, dict], bool]


def _pick(rng: Rng, sites: list[T]) -> T | None:
    return rng.choice(sites) if sites else None


def for_to_while(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    slot = _pick(rng, [s for s in stmt_slots(fd.body)
                       if isinstance(s.get(), c_ast.For) and not has_own_continue(s.get().stmt)])
    if slot is None:
        return False
    f: c_ast.For = slot.get()
    init: list[c_ast.Node] = []
    if isinstance(f.init, c_ast.DeclList):
        init = list(f.init.decls)
    elif f.init is not None:
        init = [f.init]
    cond = f.cond if f.cond is not None else c_ast.Constant("int", "1")
    body = block(as_block(f.stmt), f.next) if f.next is not None else as_block(f.stmt)
    slot.set(c_ast.Compound([*init, c_ast.While(cond, body)]))
    return True


def while_to_for(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    slot = _pick(rng, [s for s in stmt_slots(fd.body) if isinstance(s.get(), c_ast.While)])
    if slot is None:
        return False
    w: c_ast.While = slot.get()
    slot.set(c_ast.For(None, w.cond, None, w.stmt))
    return True


def invert_loop(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    slot = _pick(rng, [s for s in stmt_slots(fd.body)
                       if isinstance(s.get(), c_ast.While) and side_effect_free(s.get().cond)])
    if slot is None:
        return False
    w: c_ast.While = slot.get()
    slot.set(c_ast.If(w.cond, block(c_ast.DoWhile(copy.deepcopy(w.cond), as_block(w.stmt))), None))
    return True


def dowhile_to_for(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    slot = _pick(rng, [s for s in stmt_slots(fd.body)
                       if isinstance(s.get(), c_ast.DoWhile) and not has_own_continue(s.get().stmt)
                       and not (isinstance(s.get().cond, c_ast.Constant) and s.get().cond.value == "0")])
    if slot is None:
        return False
    d: c_ast.DoWhile = slot.get()
    exit_if = c_ast.If(c_ast.UnaryOp("!", d.cond), block(c_ast.Break()), None)
    slot.set(c_ast.For(None, None, None, block(as_block(d.stmt), exit_if)))
    return True


def _if_chain(node: c_ast.Node) -> tuple[str, list[tuple[int, c_ast.Node, c_ast.Node]], c_ast.Node | None] | None:
    """Recognise `if (x == K1) A else if (x == K2) B ... else D` with a plain variable x."""
    var = None
    arms: list[tuple[int, c_ast.Node, c_ast.Node]] = []
    cur = node
    while isinstance(cur, c_ast.If):
        c = cur.cond
        if not (isinstance(c, c_ast.BinaryOp) and c.op == "=="):
            break
        x, k = (c.left, c.right) if isinstance(c.left, c_ast.ID) else (c.right, c.left)
        kv = int_const(k)
        if not isinstance(x, c_ast.ID) or kv is None or (var is not None and x.name != var):
            break
        if has_own_break(cur.iftrue):
            return None
        var = x.name
        arms.append((kv, k, cur.iftrue))
        cur = cur.iffalse
    if var is None or len(arms) < 2 or len({a[0] for a in arms}) != len(arms):
        return None
    if cur is not None and has_own_break(cur):
        return None
    return var, arms, cur


def ifchain_to_switch(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = [(s, ch) for s in stmt_slots(fd.body) if (ch := _if_chain(s.get())) is not None]
    if not sites:
        return False
    slot, (var, arms, rest) = rng.choice(sites)
    cases: list[c_ast.Node] = [c_ast.Case(k, [as_block(body), c_ast.Break()]) for _, k, body in arms]
    if rest is not None:
        cases.append(c_ast.Default([as_block(rest), c_ast.Break()]))
    slot.set(c_ast.Switch(c_ast.ID(var), c_ast.Compound(cases)))
    return True


def _switch_groups(sw: c_ast.Switch) -> list[tuple[list[c_ast.Node], list[c_ast.Node]]] | None:
    """[(case labels, statements)] for a switch without fallthrough, or None."""
    if not isinstance(sw.stmt, c_ast.Compound) or not side_effect_free(sw.cond):
        return None
    groups: list[tuple[list[c_ast.Node], list[c_ast.Node]]] = []
    labels: list[c_ast.Node] = []
    for item in sw.stmt.block_items or []:
        if not isinstance(item, (c_ast.Case, c_ast.Default)):
            return None
        labels.append(item)
        if item.stmts:
            groups.append((labels, list(item.stmts)))
            labels = []
    if labels or not groups:
        return None
    for _, stmts in groups:
        last = stmts[-1]
        if not isinstance(last, (c_ast.Break, c_ast.Return)):
            return None
        inner = stmts[:-1] if isinstance(last, c_ast.Break) else stmts
        if any(has_own_break(s) for s in inner):
            return None
        if any(isinstance(n, (c_ast.Case, c_ast.Default)) for s in inner for n in cfront.walk(s)):
            return None
    return groups


def switch_to_ifchain(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = [(s, g) for s in stmt_slots(fd.body)
             if isinstance(s.get(), c_ast.Switch) and (g := _switch_groups(s.get())) is not None]
    if not sites:
        return False
    slot, groups = rng.choice(sites)
    cond = slot.get().cond
    default_body: list[c_ast.Node] | None = None
    arms: list[tuple[c_ast.Node, list[c_ast.Node]]] = []
    for labels, stmts in groups:
        body = stmts[:-1] if isinstance(stmts[-1], c_ast.Break) else stmts
        if any(isinstance(lb, c_ast.Default) for lb in labels):
            default_body = body
            continue
        test: c_ast.Node | None = None
        for lb in labels:
            eq = c_ast.BinaryOp("==", copy.deepcopy(cond), lb.expr)
            test = eq if test is None else c_ast.BinaryOp("||", test, eq)
        arms.append((test, body))
    if not arms:
        return False
    tail: c_ast.Node | None = c_ast.Compound(default_body) if default_body is not None else None
    for test, body in reversed(arms):
        tail = c_ast.If(test, c_ast.Compound(body), tail)
    slot.set(tail)
    return True


def single_exit(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    returns = [s for s in stmt_slots(fd.body) if isinstance(s.get(), c_ast.Return)]
    if len(returns) < 2:
        return False
    rt = return_type(fd)
    void = cfront.classify(rt, ctx["typedefs"]) == "void"
    ret, out = "ret_x", "exit_x"
    if ret in local_names(fd) or out in label_names(fd.body):
        return False
    for slot in returns:
        node = slot.get()
        if void or node.expr is None:
            slot.set(c_ast.Goto(out))
        else:
            slot.set(block(c_ast.Assignment("=", c_ast.ID(ret), node.expr), c_ast.Goto(out)))
    items = list(fd.body.block_items or [])
    if void:
        fd.body.block_items = [*items, c_ast.Label(out, c_ast.Return(None))]
    else:
        fd.body.block_items = [mk_decl(ret, rt, None), *items, c_ast.Label(out, c_ast.Return(c_ast.ID(ret)))]
    return True


def if_swap(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    slot = _pick(rng, [s for s in stmt_slots(fd.body)
                       if isinstance(s.get(), c_ast.If) and s.get().iffalse is not None])
    if slot is None:
        return False
    n: c_ast.If = slot.get()
    slot.set(c_ast.If(c_ast.UnaryOp("!", n.cond), as_block(n.iffalse), as_block(n.iftrue)))
    return True


# --------------------------------------------------------------------------- small edits

ASSOC_OPS = ("+", "-", "*", "^", "|", "&")


def _expr_stmt_slots(fd: c_ast.FuncDef) -> list[tuple[list, int]]:
    out = []
    for n in cfront.walk(fd.body):
        if isinstance(n, c_ast.Compound) and n.block_items:
            out += [(n.block_items, i) for i in range(len(n.block_items))]
    return out


def split_expr(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = []
    for items, i in _expr_stmt_slots(fd):
        a = items[i]
        if (isinstance(a, c_ast.Assignment) and a.op == "=" and isinstance(a.lvalue, c_ast.ID)
                and isinstance(a.rvalue, c_ast.BinaryOp) and a.rvalue.op in ASSOC_OPS
                and isinstance(a.rvalue.left, c_ast.BinaryOp) and side_effect_free(a.rvalue)
                and not mentions(a.rvalue.right, a.lvalue.name)):
            sites.append((items, i))
    if not sites:
        return False
    items, i = rng.choice(sites)
    a = items[i]
    x = a.lvalue.name
    first = c_ast.Assignment("=", c_ast.ID(x), a.rvalue.left)
    second = c_ast.Assignment("=", c_ast.ID(x), c_ast.BinaryOp(a.rvalue.op, c_ast.ID(x), a.rvalue.right))
    items[i : i + 1] = [first, second]
    return True


def merge_expr(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = []
    for items, i in _expr_stmt_slots(fd):
        if i + 1 >= len(items):
            continue
        a, b = items[i], items[i + 1]
        if (isinstance(a, c_ast.Assignment) and a.op == "=" and isinstance(a.lvalue, c_ast.ID)
                and isinstance(b, c_ast.Assignment) and b.op == "=" and isinstance(b.lvalue, c_ast.ID)
                and a.lvalue.name == b.lvalue.name and isinstance(b.rvalue, c_ast.BinaryOp)
                and b.rvalue.op in ASSOC_OPS and isinstance(b.rvalue.left, c_ast.ID)
                and b.rvalue.left.name == a.lvalue.name and not mentions(b.rvalue.right, a.lvalue.name)
                and side_effect_free(a.rvalue)):
            sites.append((items, i))
    if not sites:
        return False
    items, i = rng.choice(sites)
    a, b = items[i], items[i + 1]
    items[i : i + 2] = [c_ast.Assignment("=", a.lvalue, c_ast.BinaryOp(b.rvalue.op, a.rvalue, b.rvalue.right))]
    return True


def compound_assign(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """x op= e  <->  x = x op e, for a plain variable x."""
    sites = []
    for n in cfront.walk(fd.body):
        if not isinstance(n, c_ast.Assignment) or not isinstance(n.lvalue, c_ast.ID):
            continue
        if n.op in ("+=", "-=", "*=", "^=", "|=", "&=", "<<=", ">>="):
            sites.append(n)
        elif (n.op == "=" and isinstance(n.rvalue, c_ast.BinaryOp) and n.rvalue.op in (*ASSOC_OPS, "<<", ">>")
              and isinstance(n.rvalue.left, c_ast.ID) and n.rvalue.left.name == n.lvalue.name):
            sites.append(n)
    if not sites:
        return False
    n = rng.choice(sites)
    if n.op == "=":
        n.op = n.rvalue.op + "="
        n.rvalue = n.rvalue.right
    else:
        n.rvalue = c_ast.BinaryOp(n.op[:-1], c_ast.ID(n.lvalue.name), n.rvalue)
        n.op = "="
    return True


_PERTURB_CTX = ("+", "-", "^", "|", "&", "<", ">", "<=", ">=", "==", "!=", "*")


def perturb_const(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites: list[tuple[c_ast.Constant, str]] = []
    banned: set[int] = set()
    for n in cfront.walk(fd.body):
        if isinstance(n, c_ast.Case):
            banned.add(id(n.expr))
        elif isinstance(n, c_ast.ArrayDecl) and n.dim is not None:
            banned.update(id(x) for x in cfront.walk(n.dim))
    for n in cfront.walk(fd.body):
        if isinstance(n, c_ast.BinaryOp):
            for side, c in (("l", n.left), ("r", n.right)):
                if id(c) in banned or int_const(c) is None:
                    continue
                if n.op in _PERTURB_CTX:
                    sites.append((c, "any"))
                elif n.op in ("<<", ">>") and side == "r":
                    sites.append((c, "shift"))
        elif isinstance(n, c_ast.Assignment) and int_const(n.rvalue) is not None and id(n.rvalue) not in banned:
            sites.append((n.rvalue, "any"))
    if not sites:
        return False
    c, kind = rng.choice(sites)
    old = int_const(c)
    if kind == "shift":
        new = old + rng.choice([-2, -1, 1, 2])
        if not 0 < new < 31 or new == old:
            return False
    elif old >= 256:
        new = old ^ (1 << rng.below(min(16, old.bit_length())))
    else:
        new = max(0, old + rng.choice([-3, -2, -1, 1, 2, 3, 5, 7]))
        if new == old:
            new = old + 1
    hexa = c.value.lower().startswith("0x")
    c.value = (hex(new) if hexa else str(new)) + suffix_of(c)
    return True


_OP_SWAPS = {
    "+": ("-",), "-": ("+",), "^": ("|", "&"), "|": ("^", "&"), "&": ("|", "^"),
    "<": ("<=",), "<=": ("<",), ">": (">=",), ">=": (">",), "==": ("!=",), "!=": ("==",),
    "<<": (">>",), ">>": ("<<",), "&&": ("||",), "||": ("&&",),
}


def perturb_op(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = [n for n in cfront.walk(fd.body) if isinstance(n, c_ast.BinaryOp) and n.op in _OP_SWAPS]
    if not sites:
        return False
    n = rng.choice(sites)
    n.op = rng.choice(_OP_SWAPS[n.op])
    return True


_WIDTHS = {
    ("int",): [("long",), ("unsigned", "int")],
    ("unsigned", "int"): [("unsigned", "long"), ("int",)],
    ("long",): [("int",), ("unsigned", "long")],
    ("unsigned", "long"): [("unsigned", "int"), ("long",)],
    ("short",): [("int",)],
    ("unsigned", "short"): [("unsigned", "int")],
    ("uint32_t",): [("uint64_t",), ("int32_t",)],
    ("uint64_t",): [("uint32_t",)],
    ("int32_t",): [("int64_t",), ("uint32_t",)],
    ("int64_t",): [("int32_t",)],
    ("uint16_t",): [("uint32_t",)],
    ("uint8_t",): [("uint32_t",), ("unsigned", "int")],
    ("size_t",): [("unsigned", "int")],
}


def retype_local(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    typedefs = ctx["typedefs"]
    decls = [p for p in params(fd)]
    decls += [n for n in walk_own(fd.body, (c_ast.Struct, c_ast.Union)) if isinstance(n, c_ast.Decl) and n.name]
    sites = []
    for d in decls:
        t = d.type
        if isinstance(t, c_ast.TypeDecl) and isinstance(t.type, c_ast.IdentifierType):
            key = tuple(t.type.names)
            opts = [o for o in _WIDTHS.get(key, []) if all(w in cfront.BASE_TYPE_WORDS or w in typedefs for w in o)]
            if opts:
                sites.append((t.type, opts))
    if not sites:
        return False
    it, opts = rng.choice(sites)
    it.names = list(rng.choice(opts))
    return True


CONTROL_FLOW: dict[str, tuple[Rewrite, int]] = {
    "for_to_while": (for_to_while, 3),
    "while_to_for": (while_to_for, 1),
    "invert_loop": (invert_loop, 3),
    "dowhile_to_for": (dowhile_to_for, 2),
    "ifchain_to_switch": (ifchain_to_switch, 3),
    "switch_to_ifchain": (switch_to_ifchain, 3),
    "single_exit": (single_exit, 2),
    "if_swap": (if_swap, 2),
}
SMALL_EDITS: dict[str, tuple[Rewrite, int]] = {
    "split_expr": (split_expr, 2),
    "merge_expr": (merge_expr, 2),
    "compound_assign": (compound_assign, 2),
    "perturb_const": (perturb_const, 4),
    "perturb_op": (perturb_op, 3),
    "retype_local": (retype_local, 3),
}


# --------------------------------------------------------------------------- composition


@dataclass
class Mutant:
    unit: c_ast.FileAST
    symbol: str
    host: str
    donors: list[str]
    ops: list[str] = field(default_factory=list)


def apply_ops(fd: c_ast.FuncDef, table: dict[str, tuple[Rewrite, int]], count: int, rng: Rng,
              ctx: dict, log: list[str]) -> None:
    for _ in range(count):
        order = list(table)  # draw operators by weight until one applies
        while order:
            name = rng.weighted([(n, table[n][1]) for n in order])
            order.remove(name)
            if table[name][0](fd, rng, ctx):
                log.append(name)
                break


def mutate(host_id: str, host: tuple[c_ast.FileAST, str], donors: list[tuple[str, c_ast.FileAST, str]],
           rng: Rng) -> Mutant | None:
    """Fuse donors into the host and rewrite it. ASTs passed in are not modified."""
    unit = copy.deepcopy(host[0])
    symbol = host[1]
    log: list[str] = []
    for k, (donor_id, donor_unit, donor_fn) in enumerate(donors):
        donor_unit = copy.deepcopy(donor_unit)
        fusion = Fusion(unit, symbol, f"k{k}")
        fusion.merge_items(donor_unit, donor_fn)
        donor_fd = find_funcdef(donor_unit, donor_fn)
        if not fusion.splice(donor_fd, cfront.typedef_map(unit), rng.child(f"fuse{k}")):
            return None
        log.append(f"fuse:{donor_id}")
    fd = find_funcdef(unit, symbol)
    ctx = {"typedefs": cfront.typedef_map(unit)}
    apply_ops(fd, CONTROL_FLOW, 1 + rng.below(4), rng.child("cf"), ctx, log)
    apply_ops(fd, SMALL_EDITS, 2 + rng.below(5), rng.child("small"), ctx, log)
    return Mutant(unit, symbol, host_id, [d[0] for d in donors], log)


def grammar() -> dict:
    """The published mutation grammar: operator names and their draw weights."""
    return {
        "fusion": {"donors": "1 (p=0.65) or 2 (p=0.35)", "feedback": ["xor/add/sub/or into returns", "guard"]},
        "control_flow": {"count": "1-4", "operators": {k: w for k, (_, w) in CONTROL_FLOW.items()}},
        "small_edits": {"count": "2-6", "operators": {k: w for k, (_, w) in SMALL_EDITS.items()}},
        "strip": ["rename target to fn_<hash>", "rename locals, helpers, globals, typedefs, tags, fields"],
    }
