"""Local permuter search that runs on the CPU while the agent waits for its model.

The moves are the public grammar's rewrites and the generic permuter moves (`kober.floor.permute`), plus the ones that
turn almost-right C into matching C by hand: moving a statement or declaration, splitting a declaration from its
initialiser, `?:` to and from if/else, swapping the arms of a ternary, and adding or dropping an integer cast. A step
applies one move and compiles once (the pinned gcc in the checker's sandbox; the allow-list scan is left for the final
check, as task generation does), so a core tries about 5 to 25 candidates a second.

The search climbs the mean of two similarities: the checker's own (instruction bytes and relocations) and the same edit
distance over mnemonics only. The second one rewards the right instructions in the wrong registers, which the first
cannot see. What is returned is the source with the best checker similarity.

`polish` is a plain function of its arguments and a time limit; `Polisher` runs it in a pool of worker processes.
"""

from __future__ import annotations

import copy
import hashlib
import math
import multiprocessing
import os
import re
import threading
import time
from concurrent.futures import Future, ProcessPoolExecutor
from concurrent.futures.process import BrokenProcessPool
from dataclasses import dataclass

from pycparser import c_ast
from rapidfuzz.distance import Levenshtein

from kober.checker import ExtractError, extract
from kober.checker.compare import instruction_tokens
from kober.checker.flags import CONTEXT_HEADER_NAME, SOURCE_NAME, compile_flags
from kober.checker.sandbox import HostFault, run_gcc
from kober.floor.permute import GENERIC
from kober.floor.task import FloorTask
from kober.taskgen import cfront
from kober.taskgen.core import Rng, find_funcdef, mk_decl, set_child, unit_functions
from kober.taskgen.mutate import EDITS, statement_count
from kober.taskgen.toolchain import CONTEXT_INCLUDE, Image

OBJECT = "out.o"
STALL = 250  # evaluations without a new best before going back to it
TEMPERATURE = 0.0015  # a step that loses this much is taken with probability 1/e
EXACT_SCORE = 2.0


@dataclass(frozen=True)
class Polished:
    source: str
    m: float  # edit similarity of `source`; 1.0 only if its image equals the target's
    exact: bool
    evals: int


# ----------------------------------------------------------------- moves


def _blocks(fd: c_ast.FuncDef) -> list[c_ast.Compound]:
    return [n for n in cfront.walk(fd.body) if isinstance(n, c_ast.Compound) and n.block_items]


def move_statement(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    blocks = [b for b in _blocks(fd) if len(b.block_items) > 2]
    if not blocks:
        return False
    items = rng.choice(blocks).block_items
    i = rng.below(len(items))
    node = items.pop(i)
    items.insert(max(0, min(len(items), i + rng.choice([-4, -3, -2, 2, 3, 4]))), node)
    return True


def move_declaration(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """Declaration order fixes the stack slots at -O0 and seeds register allocation above it."""
    sites = [(b.block_items, [i for i, x in enumerate(b.block_items) if isinstance(x, c_ast.Decl)]) for b in _blocks(fd)]
    sites = [(items, at) for items, at in sites if len(at) > 1]
    if not sites:
        return False
    items, at = rng.choice(sites)
    i, j = rng.choice(at), rng.choice(at)
    items.insert(j, items.pop(i))
    return i != j


def split_declaration(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = [(b.block_items, i) for b in _blocks(fd) for i, x in enumerate(b.block_items)
             if isinstance(x, c_ast.Decl) and x.init is not None and isinstance(x.type, c_ast.TypeDecl)
             and not isinstance(x.init, c_ast.InitList) and "const" not in (x.quals or [])]
    if not sites:
        return False
    items, i = rng.choice(sites)
    d = items[i]
    items.insert(i + 1, c_ast.Assignment("=", c_ast.ID(d.name), d.init))
    d.init = None
    return True


def join_declaration(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = []
    for b in _blocks(fd):
        bare = {x.name: i for i, x in enumerate(b.block_items) if isinstance(x, c_ast.Decl) and x.init is None}
        for j, x in enumerate(b.block_items):
            if isinstance(x, c_ast.Assignment) and x.op == "=" and isinstance(x.lvalue, c_ast.ID):
                i = bare.pop(x.lvalue.name, None)
                if i is not None and i < j:
                    sites.append((b.block_items, i, j))
    if not sites:
        return False
    items, i, j = rng.choice(sites)
    d = items[i]
    d.init = items[j].rvalue
    items[j] = d
    del items[i]
    return True


def _sole(s: c_ast.Node | None) -> c_ast.Node | None:
    while isinstance(s, c_ast.Compound) and len(s.block_items or []) == 1:
        s = s.block_items[0]
    return s


def ternary_to_if(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = [(b.block_items, i) for b in _blocks(fd) for i, x in enumerate(b.block_items)
             if (isinstance(x, c_ast.Assignment) and isinstance(x.rvalue, c_ast.TernaryOp))
             or (isinstance(x, c_ast.Return) and isinstance(x.expr, c_ast.TernaryOp))]
    if not sites:
        return False
    items, i = rng.choice(sites)
    x = items[i]
    if isinstance(x, c_ast.Return):
        t = x.expr
        items[i : i + 1] = [c_ast.If(t.cond, c_ast.Return(t.iftrue), None), c_ast.Return(t.iffalse)]
    else:
        t = x.rvalue
        items[i] = c_ast.If(t.cond, c_ast.Assignment(x.op, x.lvalue, t.iftrue),
                            c_ast.Assignment(x.op, copy.deepcopy(x.lvalue), t.iffalse))
    return True


def if_to_ternary(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = []
    for b in _blocks(fd):
        for i, x in enumerate(b.block_items):
            if isinstance(x, c_ast.If):
                p, q = _sole(x.iftrue), _sole(x.iffalse)
                if (isinstance(p, c_ast.Assignment) and isinstance(q, c_ast.Assignment) and p.op == q.op
                        and isinstance(p.lvalue, c_ast.ID) and isinstance(q.lvalue, c_ast.ID) and p.lvalue.name == q.lvalue.name):
                    sites.append((b.block_items, i, p, q))
    if not sites:
        return False
    items, i, p, q = rng.choice(sites)
    items[i] = c_ast.Assignment(p.op, p.lvalue, c_ast.TernaryOp(items[i].cond, p.rvalue, q.rvalue))
    return True


_NEGATED = {"<": ">=", ">": "<=", "<=": ">", ">=": "<", "==": "!=", "!=": "=="}


def swap_arms(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = [n for n in cfront.walk(fd.body) if isinstance(n, c_ast.TernaryOp)]
    if not sites:
        return False
    n = rng.choice(sites)
    if isinstance(n.cond, c_ast.BinaryOp) and n.cond.op in _NEGATED:
        n.cond.op = _NEGATED[n.cond.op]
    else:
        n.cond = c_ast.UnaryOp("!", n.cond)
    n.iftrue, n.iffalse = n.iffalse, n.iftrue
    return True


_CASTS = (["unsigned", "int"], ["unsigned", "long"], ["int"], ["long"])


def toggle_cast(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    sites = []
    for n in cfront.walk(fd.body):
        for name, child in n.children():
            if isinstance(child, c_ast.Cast):
                sites.append((n, name, child.expr))
            elif isinstance(n, c_ast.BinaryOp) and isinstance(child, (c_ast.ID, c_ast.BinaryOp, c_ast.StructRef)):
                sites.append((n, name, None))
    if not sites:
        return False
    parent, name, inner = rng.choice(sites)
    if inner is None:
        inner = dict(parent.children())[name]
        words = list(rng.choice(_CASTS))
        inner = c_ast.Cast(c_ast.Typename(None, [], None, c_ast.TypeDecl(None, [], None, c_ast.IdentifierType(words))), inner)
    set_child(parent, name, inner)
    return True


def fresh_local(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """`x = e;` followed by reads of x in the same block: give that live range its own variable."""
    types = {d.name: d.type for d in cfront.walk(fd.body) if isinstance(d, c_ast.Decl) and isinstance(d.type, c_ast.TypeDecl)}
    sites = [(b.block_items, i) for b in _blocks(fd) for i, x in enumerate(b.block_items)
             if isinstance(x, c_ast.Assignment) and x.op == "=" and isinstance(x.lvalue, c_ast.ID) and x.lvalue.name in types]
    if not sites:
        return False
    items, i = rng.choice(sites)
    old = items[i].lvalue.name
    new = f"{old}_{rng.below(10**6)}"
    t = copy.deepcopy(types[old])
    t.declname = new
    items[i] = mk_decl(new, t, items[i].rvalue)
    for x in items[i + 1 :]:
        for n in cfront.walk(x):
            if isinstance(n, c_ast.ID) and n.name == old:
                n.name = new
    return True


OWN = {"move_statement": (move_statement, 6), "move_declaration": (move_declaration, 4), "split_declaration": (split_declaration, 2),
       "join_declaration": (join_declaration, 2), "ternary_to_if": (ternary_to_if, 3), "if_to_ternary": (if_to_ternary, 3),
       "swap_arms": (swap_arms, 3), "toggle_cast": (toggle_cast, 4), "fresh_local": (fresh_local, 2)}
_GENERIC = {name: ((lambda fd, rng, ctx, move=move: move(fd, rng)), 3) for name, move in GENERIC.items()}
# Constants and operators are read off the target, so perturbing them is rarely the fix.
_WEIGHT = {"perturb_const": 0, "perturb_op": 1, "retype_local": 5, "introduce_temp": 4, "merge_expr": 4, "split_expr": 3}
MOVES = {**{n: (f, _WEIGHT.get(n, w)) for n, (f, w) in EDITS.items() if _WEIGHT.get(n, w)}, **_GENERIC, **OWN}


def step(unit: c_ast.FileAST, symbol: str, rng: Rng) -> c_ast.FileAST | None:
    """A copy of `unit` one or two moves away."""
    cand = copy.deepcopy(unit)
    funcs = unit_functions(cand)
    ctx = {"typedefs": cfront.typedef_map(cand), "unit": cand, "symbol": symbol}
    moved = False
    for _ in range(2 if rng.chance(0.2) else 1):
        fd = rng.weighted([(f, statement_count(f.body) + 1) for f in funcs])
        name = rng.weighted([(n, w) for n, (_, w) in MOVES.items()])
        try:
            moved |= bool(MOVES[name][0](fd, rng, ctx))
        except (KeyError, ValueError, IndexError, AttributeError, TypeError):
            return None  # a move that does not fit this unit costs nothing
    return cand if moved else None


# ----------------------------------------------------------------- search


def _mnemonics(fn) -> list[str]:
    import capstone

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.skipdata = True
    return [mn for _, _, mn, _ in md.disasm_lite(fn.code, 0)]


class Scorer:
    def __init__(self, task: FloorTask):
        self.task = task
        self.target = extract(task.object, task.symbol)
        self.image = Image.of(self.target)
        self.tokens, self.mnems = instruction_tokens(self.target), _mnemonics(self.target)
        self.args = [*compile_flags(task.tier), "-w", "-o", OBJECT, SOURCE_NAME]
        self.evals = 0

    def __call__(self, source: str) -> tuple[float, float] | None:
        """(objective, checker similarity), or None if it does not compile. An exact image scores EXACT_SCORE."""
        self.evals += 1
        try:
            run = run_gcc(self.args, {SOURCE_NAME: source, CONTEXT_HEADER_NAME: self.task.context_header}, [OBJECT])
            obj = run.outputs.get(OBJECT)
            if run.returncode != 0 or obj is None:
                return None
            fn = extract(obj, self.task.symbol)
        except (HostFault, ExtractError):
            return None
        if Image.of(fn).same_as(self.image):
            return EXACT_SCORE, 1.0
        toks, mnems = instruction_tokens(fn), _mnemonics(fn)
        longest = max(len(toks), len(self.tokens), 1)
        m = 1.0 - Levenshtein.distance(toks, self.tokens) / longest
        k = 1.0 - Levenshtein.distance(mnems, self.mnems) / max(len(mnems), len(self.mnems), 1)
        return (m + k) / 2, min(m, 0.9999)


_NOINLINE = re.compile(r"__attribute__\s*\(\(\s*(?:__)?noinline(?:__)?\s*\)\)")


def parse(task: FloorTask, source: str) -> tuple[c_ast.FileAST, int]:
    """`source` under its header as a syntax tree, and how many of the tree's items are the header's.

    The parser knows neither directives, comments nor attributes. The pinned gcc expands the first two; `noinline`
    goes through as a function specifier the parser does know. Raises ParseError or KeyError for anything else.
    """
    header, body = task.context_header, source.replace(CONTEXT_INCLUDE, "", 1)
    if "#" in body or "//" in body or "/*" in body:
        run = run_gcc(["-E", "-P", "-std=c11", "-nostdinc", "-w", "-o", "out.i", SOURCE_NAME], {SOURCE_NAME: body}, ["out.i"])
        if run.returncode != 0 or "out.i" not in run.outputs:
            raise cfront.ParseError("cannot preprocess the source")
        body = run.outputs["out.i"].decode(errors="replace")
    noinline = "_Noreturn" not in body
    unit = cfront.parse(header + "\n" + (_NOINLINE.sub("_Noreturn", body) if noinline else body))
    n_hdr = len(cfront.parse(header).ext)
    for d in cfront.walk(c_ast.FileAST(unit.ext[n_hdr:])):
        if noinline and isinstance(d, c_ast.Decl) and "_Noreturn" in (d.funcspec or []):
            d.funcspec = ["__attribute__((noinline))" if w == "_Noreturn" else w for w in d.funcspec]
    find_funcdef(unit, task.symbol)
    return unit, n_hdr


def polish(task: FloorTask, source: str, seconds: float, seed: str) -> Polished:
    """The best source the search reaches from `source` within `seconds` of wall clock."""
    until = time.monotonic() + seconds
    score = Scorer(task)
    first = score(source)
    if first is None:
        return Polished(source, 0.0, False, score.evals)
    best_src, best_m = source, first[1]
    if best_m == 1.0:
        return Polished(source, 1.0, True, score.evals)
    try:
        unit, n_hdr = parse(task, source)
    except (cfront.ParseError, HostFault, KeyError, ValueError):
        return Polished(source, best_m, False, score.evals)  # C the parser does not know (another GNU attribute, say)
    rng = Rng(hashlib.sha256(f"{seed}/{task.task_id}/{hashlib.sha256(source.encode()).hexdigest()}".encode()).digest())
    cur, cur_obj = unit, first[0]
    top, top_obj, since, n = unit, first[0], 0, 0
    seen: set[bytes] = set()
    while time.monotonic() < until:
        n += 1
        r = rng.child(n)
        cand = step(cur, task.symbol, r)
        if cand is None:
            continue
        try:
            text = CONTEXT_INCLUDE + cfront.generate(cand.ext[n_hdr:])
        except Exception:  # noqa: BLE001  (a move the printer cannot render costs nothing)
            continue
        key = hashlib.sha256(text.encode()).digest()
        if key in seen:
            continue
        seen.add(key)
        got = score(text)
        since += 1
        if got is not None:
            obj, m = got
            if m > best_m:
                best_src, best_m = text, m
                if m == 1.0:
                    return Polished(text, 1.0, True, score.evals)
            if obj > top_obj:
                top, top_obj, since = cand, obj, 0
            if obj >= cur_obj or r.chance(math.exp((obj - cur_obj) / TEMPERATURE)):
                cur, cur_obj = cand, obj
        if since >= STALL:
            cur, cur_obj, since = top, top_obj, 0
    return Polished(best_src, best_m, False, score.evals)


def _job(task: FloorTask, source: str, seconds: float, until: float, seed: str) -> Polished:
    """`polish`, shortened by the time the job spent queued. The monotonic clock is shared by the host's processes."""
    return polish(task, source, max(0.0, min(seconds, until - time.monotonic())), seed)


class Polisher:
    """`polish` on worker processes shared by every task of a miner. The workers start with the first job."""

    def __init__(self, workers: int | None = None):
        self.workers = workers or max(1, (os.cpu_count() or 2) - 1)
        self._pool: ProcessPoolExecutor | None = None
        self._lock = threading.Lock()

    def start(self, task: FloorTask, source: str, seconds: float, seed: str) -> Future:
        """A `Polished` within `seconds` from now, whether or not a worker is free at once."""
        with self._lock:
            if self._pool is None:  # spawn: the caller has threads, which a fork would copy half-way
                self._pool = ProcessPoolExecutor(self.workers, mp_context=multiprocessing.get_context("spawn"),
                                                 initializer=os.nice, initargs=(5,))
            try:
                return self._pool.submit(_job, task, source, seconds, time.monotonic() + seconds, seed)
            except BrokenProcessPool as exc:  # a worker was killed: this search fails, the next starts a new pool
                self._pool = None
                failed: Future = Future()
                failed.set_exception(exc)
                return failed

    def close(self) -> None:
        with self._lock:
            if self._pool is not None:
                self._pool.shutdown(cancel_futures=True)
                self._pool = None
