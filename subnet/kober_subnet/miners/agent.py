"""An iterative LLM agent miner (xAI Grok) as a subnet strategy, behind a hard, persistent USD cap.

Per task: the model sees the target listing, writes C, the checker's sandbox compiles it and returns the
instruction similarity m and a diff, the model revises (up to ``rounds``), then a permuter climb polishes
the best answer. Every request first reserves its worst-case cost in a ``SpendLedger`` file; when the cap
would be passed nothing is sent, and the task is answered by the public floor miner instead.

Environment: ``XAI_API_KEY`` (never logged), ``KOBER_LLM_SPEND_FILE``, ``KOBER_LLM_MAX_USD``,
``KOBER_AGENT_PARALLEL`` (tasks at once, default 2), ``KOBER_AGENT_RESULTS`` (JSONL of per-task results,
default /tmp/kober-agent-results.jsonl; no prompts, no key).
"""

from __future__ import annotations

import json
import logging
import os
import threading
import time
from pathlib import Path

from kober.agent.budget import SpendLedger
from kober.agent.miner import AgentBudget, AgentMiner
from kober.agent.model import DEFAULT_MODEL, XaiModel
from kober.floor.task import FloorTask

from ..protocol import TaskRequest
from .floor import FloorStrategy, fallback

log = logging.getLogger("kober.miner.agent")
RESULTS_ENV = "KOBER_AGENT_RESULTS"
DEFAULT_RESULTS = "/tmp/kober-agent-results.jsonl"
TRACE_KEYS = ("round", "m", "reject_reason", "seconds", "chars", "evals", "count", "error")  # numbers and reasons, no code


class AgentStrategy:
    def __init__(self, miner: AgentMiner, ledger: SpendLedger | None, results_path: str | os.PathLike | None = None,
                 parallel: int | None = None, floor: FloorStrategy | None = None) -> None:
        self.miner, self.ledger = miner, ledger
        self.results_path = Path(results_path or os.environ.get(RESULTS_ENV) or DEFAULT_RESULTS)
        self.parallel = max(1, parallel or int(os.environ.get("KOBER_AGENT_PARALLEL", "2")))
        self.slots = threading.BoundedSemaphore(self.parallel)
        self._floor = floor
        self._floor_lock = threading.Lock()
        self._write_lock = threading.Lock()

    def floor(self) -> FloorStrategy:
        with self._floor_lock:
            if self._floor is None:
                self._floor = FloorStrategy(parallel=self.parallel)
            return self._floor

    def seed(self, ft: FloorTask) -> str | None:
        """The public floor miner's best source for the task: the agent's head start."""
        pool = self.floor().miners
        miner = pool.get()
        try:
            r = miner.solve(ft)
        finally:
            pool.put(miner)
        log.info("task %s: floor seed m=%.4f exact=%s %.1fs", ft.task_id, r.m, r.exact, r.seconds)
        return r.source or None

    def too_big(self, ft: FloorTask) -> int | None:
        """The target's instruction count if it is over KOBER_AGENT_MAX_INSNS (then the free floor miner answers)."""
        limit = int(os.environ.get("KOBER_AGENT_MAX_INSNS", "0"))
        if not limit:
            return None
        try:
            from kober.checker import extract

            n = len(extract(ft.object, ft.symbol).instructions)
        except Exception:  # noqa: BLE001
            return None
        return n if n > limit else None

    def attempt(self, task: TaskRequest, ft: FloorTask):
        """The agent's result for one task, or None to leave it to the floor miner. Called holding a slot."""
        return self.miner.solve(ft)

    def solve(self, task: TaskRequest, hotkey: str) -> str:
        ft = FloorTask(task.task_id, task.symbol, task.tier, task.object_bytes, task.context_header, 0)
        res = None
        n = self.too_big(ft)
        if n is not None:
            log.info("task %s: %d instructions, over KOBER_AGENT_MAX_INSNS: floor miner only", task.task_id, n)
            source = self.floor().solve(task, hotkey)
            self._record(task, None, fell_back=True)
            return source or fallback(task)
        with self.slots:
            try:
                res = self.attempt(task, ft)
            except Exception as exc:  # noqa: BLE001  (one bad task must not take the miner down)
                log.error("task %s: agent failed: %s", task.task_id, type(exc).__name__)
        if res is not None:
            log.info("task %s %s: exact=%s m=%.4f stage=%s rounds=%d evals=%d $%.4f tokens=%d+%d(+%d reasoning) "
                     "%.1fs stop=%s", task.task_id, task.tier, res.exact, res.m, res.stage, res.rounds, res.evals,
                     res.usd, res.prompt_tokens, res.completion_tokens, res.reasoning_tokens, res.seconds, res.error)
        if res is not None and res.source and res.rounds > 0:
            self._record(task, res, fell_back=False)
            return res.source
        source = self.floor().solve(task, hotkey)  # budget gone, model down, or nothing compiled: still answer
        self._record(task, res, fell_back=True)
        return source or fallback(task)

    def _record(self, task: TaskRequest, res, fell_back: bool) -> None:
        row = {"time": round(time.time(), 1), "task_id": task.task_id, "tier": task.tier,
               "model": self.miner.model.name, "fell_back_to_floor": fell_back}
        if res is not None:
            row.update(exact=res.exact, m=res.m, stage=res.stage, rounds=res.rounds, evals=res.evals, usd=res.usd,
                       prompt_tokens=res.prompt_tokens, completion_tokens=res.completion_tokens,
                       reasoning_tokens=res.reasoning_tokens, seconds=res.seconds, error=res.error,
                       reject_reason=res.reject_reason,
                       trace=[{k: t[k] for k in TRACE_KEYS if k in t} for t in res.trace])
        try:
            with self._write_lock, self.results_path.open("a") as f:
                f.write(json.dumps(row) + "\n")
        except OSError as exc:
            log.warning("could not append to %s: %s", self.results_path, type(exc).__name__)


def build_strategy(model: str | None = None, max_usd: float | None = None, spend_file: str | None = None,
                   reasoning_effort: str | None = None, rounds: int | None = None,
                   results_path: str | None = None, parallel: int | None = None) -> AgentStrategy:
    """Env knobs: KOBER_AGENT_ROUNDS, KOBER_AGENT_USD_PER_TASK, KOBER_AGENT_MAX_SECONDS, KOBER_AGENT_SEED_FLOOR (1: start each task from the
    public floor miner's best answer; off by default), KOBER_AGENT_MAX_INSNS (larger tasks: floor miner only),
    KOBER_AGENT_MAX_TOKENS, KOBER_AGENT_CALL_SECONDS."""
    if max_usd is None and os.environ.get("KOBER_LLM_MAX_USD"):
        max_usd = float(os.environ["KOBER_LLM_MAX_USD"])
    ledger = SpendLedger(spend_file, max_usd)  # a cap is required: from here, the env, or the ledger file
    knobs = {}
    rounds = rounds or int(os.environ.get("KOBER_AGENT_ROUNDS", "0"))
    if rounds:
        knobs["rounds"] = rounds
    if os.environ.get("KOBER_AGENT_USD_PER_TASK"):
        knobs["usd_per_task"] = float(os.environ["KOBER_AGENT_USD_PER_TASK"])
    if os.environ.get("KOBER_AGENT_MAX_SECONDS"):
        knobs["max_seconds"] = float(os.environ["KOBER_AGENT_MAX_SECONDS"])
    budget = AgentBudget(**knobs)
    xai = XaiModel(ledger, model or DEFAULT_MODEL, reasoning_effort=reasoning_effort)
    if os.environ.get("KOBER_AGENT_MAX_TOKENS"):
        xai.max_tokens = int(os.environ["KOBER_AGENT_MAX_TOKENS"])
    if os.environ.get("KOBER_AGENT_CALL_SECONDS"):
        xai.max_call_seconds = float(os.environ["KOBER_AGENT_CALL_SECONDS"])
    miner = AgentMiner(xai, budget)
    strategy = AgentStrategy(miner, ledger, results_path, parallel)
    if os.environ.get("KOBER_AGENT_SEED_FLOOR", "0") == "1":
        miner.seed = strategy.seed
    log.info("agent miner: model=%s effort=%s cap=$%.2f ledger=%s budget=%s seed=%s", miner.model.name,
             reasoning_effort, ledger.cap_usd, ledger.path, budget.as_dict(), miner.seed is not None)
    return strategy
