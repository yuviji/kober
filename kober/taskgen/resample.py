"""The grammar-resample gate: would an attacker who knows the host, the donors and the grammar solve this task?

The grammar is public and the host is usually easy to retrieve, so the
cheapest attack is to re-draw the grammar on the same host and donors and
keep whatever lands closest to the target. This gate runs that attack before
a task is issued, from a stronger position than a real attacker has: every
draw gets the task's own host and donors, its visible seed (struct layouts,
data values and string literals, all of which a miner reads off the task) and
its function signatures (shown in context.h).

1. `draws` fresh draws of the grammar.
2. A greedy climb from the `starts` best draws by m: `rounds` rounds, each
   trying `batch` single grammar edits on every chain and keeping the best if
   it raises m.

A task is also rejected (`resample_incomplete`) when too few candidates could be
scored (`min_scored` of the budget, `min_draws_scored` of the draws): a search
that mostly failed to build says nothing about the task.

A task is rejected if any candidate is an exact match, reaches m >= `max_m`
or mnemonic-only similarity >= `max_mnemonic`, or leaves less than
`min_unaligned` of the target's instructions (by mnemonic) outside a longest
common subsequence with it. The last rule is what the synthesised fragments
are for: they are the share of each task that no resample can supply.

The same search runs a second time as the **fragment oracle**: every draw and
climb step is handed the stream the task's own fragments were drawn from
(`Mutant.fragment_seed`), the attacker who has lifted the fragments out of
the object. A task the oracle search solves, or gets close to, has fragments
that carry too little of the task, and is rejected with `fragoracle_*`
reasons (same thresholds). The oracle runs first: it is the stricter search,
so a doomed attempt stops there.
"""

from __future__ import annotations

import logging
import math
import multiprocessing
from collections.abc import Callable
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass

from kober.taskgen import cfront
from kober.taskgen.core import Rng
from kober.taskgen.corpus import Corpus
from kober.taskgen.mutate import Mutant, edit_once, mutate
from kober.taskgen.strip import strip
from kober.taskgen.toolchain import (
    CompileLimit,
    Image,
    Toolchain,
    available_cpus,
    mnemonic_similarity,
    similarity,
    unaligned_share,
)
from kober.taskgen.visible import adopt_signatures, signatures, sync_prototypes

log = logging.getLogger(__name__)

# One evaluation: (host id, donor ids, draw seed, climb step seeds, visible seed, signatures, tier, task hash, target,
# fragment seed or None)
Job = tuple
Score = tuple[bool, float, float, float]  # exact, m, mnemonic similarity, unaligned share
# A candidate whose compile kept hitting a sandbox limit: its score is unknown, so the gate cannot pass.
LIMIT = "limit"


@dataclass(frozen=True)
class ResampleGate:
    draws: int = 64
    starts: int = 3
    rounds: int = 12
    batch: int = 8
    max_m: float = 0.6
    max_mnemonic: float = 0.8
    min_unaligned: float = 0.3
    min_scored: float = 0.9  # a task is issued only if this share of the whole budget was scored
    min_draws_scored: float = 0.875  # and this share of the first draws (56 of 64)
    chunk: int = 16  # draws are scored in chunks so a doomed task stops early
    fragment_oracle: bool = True  # also search with the task's true fragment stream (rejects as fragoracle_*)
    evaluate: Callable[[list[Job]], list[Score | None]] | None = None

    @property
    def budget(self) -> int:
        return self.draws + self.starts * self.rounds * self.batch

    def verdict(self, r: Score, prefix: str = "resample") -> str | None:
        if r == LIMIT:
            return f"{prefix}_incomplete"
        exact, m, mn, un = r
        if exact:
            return f"{prefix}_exact"
        if m >= self.max_m:
            return f"{prefix}_m"
        if mn >= self.max_mnemonic:
            return f"{prefix}_mnemonic"
        if un < self.min_unaligned:
            return f"{prefix}_aligned"
        return None

    def run(self, mutant: Mutant, tier: str, task_hash: str, target: Image) -> tuple[str | None, dict]:
        """(rejection reason or None, statistics). The statistics hold both searches when the oracle runs."""
        if self.fragment_oracle and mutant.fragment_seed:
            verdict, oracle = self._search(mutant, tier, task_hash, target, mutant.fragment_seed, "fragoracle")
            if verdict is not None:
                return verdict, {**oracle, "evaluations": oracle["evaluations"], "fragment_oracle": oracle}
        else:
            oracle = None
        verdict, stats = self._search(mutant, tier, task_hash, target, None, "resample")
        if oracle is not None:
            stats = {**stats, "evaluations": stats["evaluations"] + oracle["evaluations"], "fragment_oracle": oracle}
        return verdict, stats

    def _search(self, mutant: Mutant, tier: str, task_hash: str, target: Image, frag: bytes | None,
                prefix: str) -> tuple[str | None, dict]:
        evaluate = self.evaluate or evaluate_inline
        sigs = signatures(mutant.unit)
        # deterministic per task; never the task's own streams
        base = Rng(mutant.visible).child("resample" if frag is None else "fragoracle")

        def job(draw_seed: bytes, steps: tuple[bytes, ...]) -> Job:
            return (mutant.host, tuple(mutant.donors), draw_seed, steps, mutant.visible, sigs, tier, task_hash, target,
                    frag)

        stats = {"evaluations": 0, "scored": 0, "best_m": 0.0, "best_mnemonic": 0.0, "min_unaligned": 1.0}

        def note(r: Score) -> str | None:
            stats["evaluations"] += 1
            if r == LIMIT:
                return self.verdict(r, prefix)
            stats["scored"] += 1
            stats["best_m"] = round(max(stats["best_m"], r[1]), 4)
            stats["best_mnemonic"] = round(max(stats["best_mnemonic"], r[2]), 4)
            stats["min_unaligned"] = round(min(stats["min_unaligned"], r[3]), 4)
            return self.verdict(r, prefix)

        seeds = [base.child(f"draw{i}").seed for i in range(self.draws)]
        scored: list[tuple[int, Score]] = []
        for lo in range(0, self.draws, self.chunk):
            idx = list(range(lo, min(lo + self.chunk, self.draws)))
            for i, r in zip(idx, evaluate([job(seeds[i], ()) for i in idx])):
                if r is None:
                    continue
                scored.append((i, r))
                if (v := note(r)) is not None:
                    return v, stats
        if len(scored) < math.ceil(self.min_draws_scored * self.draws):
            return f"{prefix}_incomplete", stats
        chains = [(i, (), r) for i, r in sorted(scored, key=lambda x: (-x[1][1], x[0]))[: self.starts]]
        for rnd in range(self.rounds):
            jobs, owners = [], []
            for c, (i, steps, _) in enumerate(chains):
                for b in range(self.batch):
                    jobs.append(job(seeds[i], (*steps, base.child(f"climb{c}.{rnd}.{b}").seed)))
                    owners.append(c)
            results = evaluate(jobs)
            for r in results:
                if r is not None and (v := note(r)) is not None:
                    return v, stats
            for c in range(len(chains)):
                i, steps, cur = chains[c]
                best = max(((r[1], -k, k) for k, r in enumerate(results) if owners[k] == c and r is not None),
                           default=None)
                if best is not None and best[0] > cur[1]:
                    k = best[2]
                    chains[c] = (i, jobs[k][3], results[k])
        if stats["scored"] < math.ceil(self.min_scored * self.budget):
            return f"{prefix}_incomplete", stats
        return None, stats


def evaluate_one(job: Job, corpus) -> Score | None:
    try:
        return _evaluate(job, corpus)
    except CompileLimit:
        return LIMIT
    except Exception as exc:  # a draw the grammar cannot build is no candidate, for the gate as for an attacker
        log.warning("resample candidate unscored: %s: %s", type(exc).__name__, str(exc)[:200])
        return None


def _evaluate(job: Job, corpus) -> Score | None:
    host_id, donor_ids, draw_seed, steps, visible, sigs, tier, task_hash, target, frag = job
    host = corpus.by_id[host_id]
    donors = [corpus.by_id[d] for d in donor_ids]
    m = mutate(host.id, (host.ast, host.function), [(d.id, d.ast, d.function) for d in donors], Rng(draw_seed),
               visible=visible, sigs=sigs, fragment_seed=frag)
    if m is None:
        return None
    if steps:
        ctx = {"typedefs": cfront.typedef_map(m.unit), "unit": m.unit, "symbol": m.symbol}
        for st in steps:
            edit_once(m.unit, m.symbol, Rng(st), ctx, m.ops)
        adopt_signatures(m.unit, sigs)
        sync_prototypes(m.unit)
    s = strip(m, task_hash)
    tc = Toolchain()
    obj = tc.compile(s.source, tier, s.header())
    img = tc.image(obj, s.symbol) if obj else None
    if img is None:
        return None
    return img.same_as(target), similarity(img, target), mnemonic_similarity(img, target), unaligned_share(target, img)


_WORKER_CORPUS = None


def evaluate_inline(jobs: list[Job]) -> list[Score | None]:
    global _WORKER_CORPUS
    if _WORKER_CORPUS is None:
        _WORKER_CORPUS = Corpus()
    return [evaluate_one(j, _WORKER_CORPUS) for j in jobs]


def _evaluate_in_worker(job: Job) -> Score | None:
    return evaluate_one(job, _WORKER_CORPUS)


def _ready() -> None:
    pass


class ProcessEvaluator:
    """Scores jobs on a pool of forked workers that share the parent's corpus. Results keep job order.

    The workers are forked here, before the parent loads any corpus images, so
    each one holds only the corpus units it parses itself.
    """

    def __init__(self, corpus, workers: int | None = None):
        global _WORKER_CORPUS
        _WORKER_CORPUS = corpus  # inherited by the forked workers
        self.workers = workers or available_cpus()
        self._pool: ProcessPoolExecutor | None = ProcessPoolExecutor(
            self.workers, mp_context=multiprocessing.get_context("fork"))
        self._pool.submit(_ready).result()  # with fork, the first submit starts every worker

    def __call__(self, jobs: list[Job]) -> list[Score | None]:
        return list(self._pool.map(_evaluate_in_worker, jobs))

    def close(self) -> None:
        if self._pool is not None:
            self._pool.shutdown()
            self._pool = None
