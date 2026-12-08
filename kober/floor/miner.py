"""The reference miner: retrieval, a bounded permuter climb, an optional decompiler pass."""

from __future__ import annotations

import hashlib
import time
from dataclasses import asdict, dataclass

from kober.checker import check
from kober.floor.budget import Budget
from kober.floor.decompiler import Decompiler, ExternalDecompiler
from kober.floor.permute import neighbour
from kober.floor.retrieve import Retriever, align_externs, rename_function
from kober.floor.task import FloorTask
from kober.taskgen import cfront
from kober.taskgen.core import Rng
from kober.taskgen.corpus import Corpus
from kober.taskgen.toolchain import CompileLimit, Image, Toolchain, similarity

CHECK_TRIES = 3
NOT_EXACT = 0.9999  # a near-identical image the checker has not called exact must not stop the search


@dataclass(frozen=True)
class FloorResult:
    task_id: str
    source: str
    exact: bool
    m: float
    stage: str  # retrieval:header | retrieval:image | permute | decompiler | none
    evals: int
    reject_reason: str | None = None
    seconds: float = 0.0
    judged: bool = True  # False: the host stopped a check (or the target is unreadable); the row is not a score
    compile_limits: int = 0  # compiles the sandbox limits or the host stopped (outcome unknown, not "does not compile")
    unjudged_checks: int = 0  # full checks the host stopped, counting every retry

    def as_dict(self) -> dict:
        return asdict(self)


@dataclass
class _Best:
    m: float = -1.0
    source: str | None = None
    stage: str = "none"


class _Search:
    """One task's evaluations: compile through the checker's sandbox, score against the target."""

    def __init__(self, miner: FloorMiner, task: FloorTask):
        self.miner, self.task = miner, task
        self.tc = miner.tc
        self.target: Image = self.tc.image(task.object, task.symbol)
        self.evals = 0
        self.best = _Best()
        self.seen: dict[str, tuple[float | None, bytes | None]] = {}
        self.ranked: dict[str, tuple[float, str]] = {}  # source -> (m, stage that first found it), for the final checks
        self.exact = False
        self.last_obj: bytes | None = None
        self.compile_limits = 0
        self.unjudged_checks = 0

    def check(self, source: str, task_id: str = ""):
        """The checker's verdict, retried while the host (not the source) stops it."""
        t = self.task
        v = None
        for _ in range(CHECK_TRIES):
            v = check(t.object, t.symbol, source, t.tier, t.context_header, task_id)
            if getattr(v, "judged", True):
                return v
            self.unjudged_checks += 1
        return v

    def score(self, source: str, stage: str) -> float | None:
        """m of `source`, or None if it does not compile. Counts one evaluation per distinct source.

        `last_obj` is the object of this source, also on a cache hit.
        """
        key = hashlib.sha256(source.encode()).hexdigest()
        if key in self.seen:
            m, self.last_obj = self.seen[key]
            return m
        self.evals += 1
        try:
            obj = self.tc.compile(source, self.task.tier)
        except CompileLimit:
            self.compile_limits += 1  # unknown, not "does not compile": not cached, so a repeat tries again
            self.last_obj = None
            return None
        self.last_obj = obj
        img = self.tc.image(obj, self.task.symbol) if obj else None
        m = None
        if img is not None:
            m = min(similarity(img, self.target), NOT_EXACT)  # only an exact check earns 1.0
            if img.same_as(self.target):
                v = self.check(source)
                if getattr(v, "judged", True) and v.exact:
                    m, self.exact = 1.0, True
        self.seen[key] = (m, obj)
        if m is not None:
            self.ranked[source] = (m, stage)
            if m > self.best.m:
                self.best = _Best(m, source, stage)
        return m


class FloorMiner:
    def __init__(self, budget: Budget = Budget(), corpus: Corpus | None = None, toolchain: Toolchain | None = None,
                 decompiler: Decompiler | None = None):
        self.budget = budget
        self.corpus = corpus or Corpus()
        self.tc = toolchain or Toolchain()
        self.retriever = Retriever(self.corpus, self.tc)
        self.decompiler = decompiler or ExternalDecompiler()

    def warm(self, tiers) -> None:
        self.retriever.warm(tiers)

    def solve(self, task: FloorTask) -> FloorResult:
        started = time.perf_counter()
        s = _Search(self, task)
        if s.target is None:
            return FloorResult(task.task_id, "", False, 0.0, "none", 0, "target_unreadable", judged=False)
        starts = self._retrieval(s)
        if not s.exact and self.budget.decompiler and getattr(self.decompiler, "available", False):
            src = self.decompiler.decompile(task)
            if src:
                m = s.score(src, "decompiler")
                if m is not None:
                    starts.append((m, src))
        if not s.exact:
            self._climb(s, sorted(starts, key=lambda t: -t[0]))
        return self._finish(s, started)

    def _retrieval(self, s: _Search) -> list[tuple[float, str]]:
        task, starts = s.task, []
        for c in self.retriever.candidates(task, s.target, self.budget):
            unit = self.corpus.by_id[c.unit_id]
            source = rename_function(unit.text, unit.function, task.symbol)
            stage = f"retrieval:{c.via}"
            m = s.score(source, stage)
            if m is None:
                continue
            if not s.exact:  # the candidate may call the corpus's names where the target calls its own
                obj = s.last_obj
                cand = self.tc.image(obj, task.symbol) if obj else None
                aligned = align_externs(source, obj, cand, s.target) if cand is not None else source
                if aligned != source:
                    m2 = s.score(aligned, stage)
                    if m2 is not None and m2 > m:
                        source, m = aligned, m2
            starts.append((m, source))
            if s.exact:
                break
        return starts

    def _climb(self, s: _Search, starts: list[tuple[float, str]]) -> None:
        b = self.budget
        rng = Rng(hashlib.sha256(f"{b.seed}/{s.task.task_id}".encode()).digest()).child("climb")
        idx, cur_m, cur_unit = -1, -1.0, None
        stall = steps = 0
        spent0 = s.evals
        deadline = None if b.max_seconds is None else time.perf_counter() + b.max_seconds

        def adopt_start() -> bool:
            nonlocal idx, cur_m, cur_unit, stall
            while idx + 1 < len(starts):
                idx += 1
                try:
                    cur_unit = cfront.parse(starts[idx][1])
                except cfront.ParseError:
                    continue
                cur_m, stall = starts[idx][0], 0
                return True
            return False

        if not adopt_start():
            return
        while s.evals - spent0 < b.permute_evals and steps < 3 * b.permute_evals and not s.exact:
            if deadline is not None and time.perf_counter() > deadline:
                break
            steps += 1
            nb = neighbour(cur_unit, s.task.symbol, rng.child(steps))
            if nb is None:
                continue
            unit, _move = nb
            m = s.score(cfront.generate(unit), "permute")
            if m is not None and m >= cur_m:
                stall = 0 if m > cur_m else stall + 1
                cur_m, cur_unit = m, unit
            else:
                stall += 1
            if stall >= b.stall_restart and not adopt_start():
                break

    def _finish(self, s: _Search, started: float) -> FloorResult:
        task = s.task
        counts = {"compile_limits": s.compile_limits}

        def seconds() -> float:
            return round(time.perf_counter() - started, 2)

        if not s.ranked:
            return FloorResult(task.task_id, "", False, 0.0, "none", s.evals, "no_candidate_compiled", seconds(),
                               judged=s.compile_limits == 0, unjudged_checks=s.unjudged_checks, **counts)
        order = sorted(s.ranked.items(), key=lambda kv: -kv[1][0])[: self.budget.final_checks]
        first = None
        for source, (_m, stage) in order:
            v = s.check(source, task.task_id)
            if not getattr(v, "judged", True):
                return FloorResult(task.task_id, source, False, 0.0, stage, s.evals, v.reject_reason, seconds(),
                                   judged=False, unjudged_checks=s.unjudged_checks, **counts)
            first = first or (source, v, stage)
            if v.reject_reason is None:
                return FloorResult(task.task_id, source, v.exact, v.m, stage, s.evals, None, seconds(),
                                   unjudged_checks=s.unjudged_checks, **counts)
        source, v, stage = first
        return FloorResult(task.task_id, source, v.exact, v.m, stage, s.evals, v.reject_reason, seconds(),
                           unjudged_checks=s.unjudged_checks, **counts)
