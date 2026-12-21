"""The local (non-paid) miner: the floor miner's search, spent differently and with one extra move.

It is a separate strategy from the public reference miner. `kober.floor.miner.FloorMiner` with
`kober.floor.budget.Budget()` is what measures F, and nothing here changes it. `LocalMiner` differs in three
ways, all deterministic and free (no model, no network):

1. Wider retrieval: more header and image candidates (`LOCAL_BUDGET`), so more starting points.
2. Successive halving instead of one climb with restarts. Every promising start gets a short probe, the best
   few continue, and the rest of the evaluation budget goes to the best chain. The floor miner commits 100
   evaluations to its first start before it looks at another.
3. Constant snapping: some steps replace an integer literal in the current source with an immediate the
   target's machine code uses and the source does not yet contain. `m` is flat under most single edits, and a
   wrong constant is the one difference a miner can read straight off the object.

The search climbs on the exact edit similarity (`kober.taskgen.toolchain.similarity`), as the floor miner does,
and not on `kober.checker.similarity`. The two are equal once instruction counts are within 10%, which is the
only place m can pay (m >= 0.9). Outside it the checker returns the length bound, an upper bound that is
flat in everything but length; a climb on it parks every candidate just outside the 10% window at m just under
0.9 with an edit similarity near 0.04 (measured, `docs/miners.md`).

Every random choice is a counter-mode SHA-256 stream of `(seed, task id, step)`, so a run is a function of
the budget and the task. Evaluations are compiles through the checker's sandbox, as for the floor miner, and
the final verdict comes from `kober.checker.check` through the floor miner's own `_finish`.
"""

from __future__ import annotations

import copy
import hashlib
import time
from dataclasses import dataclass

import capstone
from pycparser import c_ast

from kober.floor.budget import Budget
from kober.floor.miner import FloorMiner, _Search
from kober.floor.permute import neighbour
from kober.taskgen import cfront
from kober.taskgen.core import Rng, find_funcdef, int_const, suffix_of
from kober.taskgen.corpus import Corpus
from kober.taskgen.toolchain import Toolchain

LOCAL_VERSION = "kober-local/1"

LOCAL_BUDGET = Budget(seed="kober-local-seed-v1", header_k=5, image_k=8, permute_evals=600, stall_restart=60,
                     final_checks=8)

PROBE_STARTS = 4  # starts that get a probe
PROBE_EVALS = 40  # evaluations per probe
MID_CHAINS = 2  # chains that continue after the probes
MID_EVALS = 150  # evaluations per continuing chain
SNAP_SHARE = 0.3  # of steps, while there is an immediate left to try
MAX_SNAP_POOL = 64
CHECKER_SIZE_FACTOR = 8  # docs/checker.md: more than 8 times the target's instructions is `candidate_too_large`

_NOT_IMMEDIATES = {capstone.x86.X86_GRP_JUMP, capstone.x86.X86_GRP_CALL, capstone.x86.X86_GRP_RET}


def target_immediates(code: bytes) -> list[int]:
    """The literal operands of the target's instructions, in order of first use, branches and calls left out.

    Values 0 and 1, and anything that does not fit in 32 bits, are dropped: they are in nearly every function,
    or are addresses, so they say nothing about a constant the source is missing.
    """
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    md.skipdata = True
    seen: dict[int, None] = {}
    for insn in md.disasm(code, 0):
        if not insn.id or _NOT_IMMEDIATES & set(insn.groups):
            continue
        for op in insn.operands:
            if op.type != capstone.x86.X86_OP_IMM:
                continue
            for v in (op.imm, op.imm & 0xFFFFFFFF if op.imm < 0 else op.imm):
                if 1 < v < (1 << 32):
                    seen.setdefault(v, None)
    return list(seen)[:MAX_SNAP_POOL]


def _spell(old: c_ast.Constant, value: int) -> str:
    text = old.value.rstrip("uUlL")
    body = hex(value) if text.lower().startswith("0x") else str(value)
    return body + suffix_of(old)


def snap_constant(unit: c_ast.FileAST, symbol: str, pool: list[int], rng: Rng) -> bool:
    """Replace one integer literal in `symbol` with a pool value the function does not contain. In place."""
    try:
        fd = find_funcdef(unit, symbol)
    except (KeyError, ValueError):
        return False
    sites = [(n, int_const(n)) for n in cfront.walk(fd.body) if isinstance(n, c_ast.Constant)]
    sites = [(n, v) for n, v in sites if v is not None]
    have = {v for _, v in sites}
    fresh = [v for v in pool if v not in have]
    if not sites or not fresh:
        return False
    node, _ = rng.choice(sites)
    node.value = _spell(node, rng.choice(fresh))
    return True


@dataclass
class _Chain:
    m: float
    unit: c_ast.FileAST
    steps: int = 0


class LocalMiner(FloorMiner):
    def __init__(self, budget: Budget = LOCAL_BUDGET, corpus: Corpus | None = None, toolchain: Toolchain | None = None,
                 decompiler=None):
        super().__init__(budget, corpus, toolchain, decompiler)

    def _finish(self, s: _Search, started: float):
        """The floor miner's final checks, with two guards against spending them on rejects.

        The best few by m can all be one oversized retrieved unit and its edits (a small target, a huge corpus
        function). So candidates over the checker's size limit are dropped first, and if every remaining best
        candidate is still rejected, the retrieved sources (which no edit has touched) are checked instead.
        Both only change which source is submitted, not how it is scored.
        """
        everything = s.ranked
        fits = {src: v for src, v in everything.items() if _within_size_limit(s, src)}
        s.ranked = fits or everything
        result = super()._finish(s, started)
        if result.reject_reason is not None and result.judged:
            retrieved = {src: v for src, v in everything.items() if v[1].startswith("retrieval")}
            if retrieved:
                s.ranked = retrieved
                again = super()._finish(s, started)
                if again.reject_reason is None or not again.judged:
                    return again
        return result

    def _climb(self, s: _Search, starts: list[tuple[float, str]]) -> None:
        b = self.budget
        rng = Rng(hashlib.sha256(f"{b.seed}/{s.task.task_id}".encode()).digest()).child("local")
        pool = target_immediates(getattr(s.target.fn, "code", b""))
        spent0 = s.evals
        deadline = None if b.max_seconds is None else time.perf_counter() + b.max_seconds

        def left() -> int:
            return b.permute_evals - (s.evals - spent0)

        def done() -> bool:
            return s.exact or left() <= 0 or (deadline is not None and time.perf_counter() > deadline)

        def advance(chain: _Chain, budget_evals: int, tag: str) -> None:
            stop_at = s.evals + min(budget_evals, left())
            tries = 0
            while s.evals < stop_at and tries < 3 * budget_evals and not done():
                tries += 1
                chain.steps += 1
                step_rng = rng.child(f"{tag}/{chain.steps}")
                if pool and step_rng.chance(SNAP_SHARE):
                    unit = _copy_snap(chain.unit, s.task.symbol, pool, step_rng)
                else:
                    nb = neighbour(chain.unit, s.task.symbol, step_rng)
                    unit = nb[0] if nb else None
                if unit is None:
                    continue
                m = s.score(cfront.generate(unit), "permute")
                if m is not None and m >= chain.m:
                    chain.m, chain.unit = m, unit

        chains: list[_Chain] = []
        for m, source in starts[:PROBE_STARTS]:
            try:
                chains.append(_Chain(m, cfront.parse(source)))
            except cfront.ParseError:
                continue
        if not chains:
            return
        for i, chain in enumerate(chains):
            advance(chain, PROBE_EVALS, f"probe{i}")
        chains.sort(key=lambda c: -c.m)
        for i, chain in enumerate(chains[:MID_CHAINS]):
            advance(chain, MID_EVALS, f"mid{i}")
        best = max(chains[:MID_CHAINS], key=lambda c: c.m)
        advance(best, left(), "final")


def _within_size_limit(s: _Search, source: str) -> bool:
    """False if the checker would reject this source's function as `candidate_too_large` (over 8x the target)."""
    obj = s.seen[hashlib.sha256(source.encode()).hexdigest()][1]
    img = s.tc.image(obj, s.task.symbol) if obj else None
    if img is None:
        return False
    n, limit = getattr(img, "n_insns", None), getattr(s.target, "n_insns", None)
    return n is None or limit is None or n <= CHECKER_SIZE_FACTOR * limit


def _copy_snap(unit: c_ast.FileAST, symbol: str, pool: list[int], rng: Rng) -> c_ast.FileAST | None:
    cand = copy.deepcopy(unit)
    return cand if snap_constant(cand, symbol, pool, rng) else None
