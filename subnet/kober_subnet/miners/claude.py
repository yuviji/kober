"""The Claude Code CLI miner as a subnet strategy: subscription login, no API key, $0.00 per task.

Per task: Ghidra (radare2 with r2ghidra) drafts the function, `claude -p` turns the draft and the listing into C, the
checker's sandbox compiles it and the diff goes back, while a local search tries small rewrites of the best answer on
the spare cores (`kober.agent.miner.claude_miner`). A task the model declines, or gives nothing for, is answered by the
public floor miner, and its row in the results file says so.

All tasks of an epoch are due at one block. The first one seen starts a clock of ``KOBER_AGENT_BATCH_SECONDS``; a
task that waited for a slot gets only what is left of it, so a slow batch ends in shorter searches, not late answers.

Environment: ``KOBER_AGENT_PARALLEL`` (tasks at once, default 4), ``KOBER_AGENT_ROUNDS``, ``KOBER_AGENT_MAX_SECONDS``,
``KOBER_AGENT_POLISH_SECONDS``, ``KOBER_AGENT_CALL_SECONDS``, ``KOBER_AGENT_BATCH_SECONDS``, ``KOBER_AGENT_MAX_INSNS``
and ``KOBER_AGENT_RESULTS``. Set ``KOBER_SOLVE_CONCURRENCY`` above the parallel count to let floor answers for
declined tasks run beside the model's slots.
"""

from __future__ import annotations

import logging
import os
import threading
import time

from kober.agent.miner import AgentMiner, claude_miner
from kober.floor.task import FloorTask

from ..protocol import TaskRequest
from .agent import AgentStrategy
from .floor import FloorStrategy

log = logging.getLogger("kober.miner.claude")
BATCH_SECONDS = 2400.0  # of the 2,700 s from the epoch start to the deadline: 225 blocks of 12 s
MIN_ATTEMPT_SECONDS = 60.0  # less than this left for the model: the floor miner answers
KNOBS = {"rounds": ("KOBER_AGENT_ROUNDS", int), "max_seconds": ("KOBER_AGENT_MAX_SECONDS", float),
         "polish_seconds": ("KOBER_AGENT_POLISH_SECONDS", float)}


class ClaudeStrategy(AgentStrategy):
    def __init__(self, miner: AgentMiner, results_path: str | os.PathLike | None = None, parallel: int | None = None,
                 floor: FloorStrategy | None = None, batch_seconds: float = BATCH_SECONDS, clock=time.monotonic) -> None:
        super().__init__(miner, None, results_path, parallel, floor)
        self.batch_seconds, self.clock = batch_seconds, clock
        self.first_seen: dict[int, float] = {}  # deadline block -> when its first task arrived
        self._clock_lock = threading.Lock()

    def solve(self, task: TaskRequest, hotkey: str) -> str:
        with self._clock_lock:
            self.first_seen.setdefault(task.deadline_block, self.clock())
        return super().solve(task, hotkey)

    def attempt(self, task: TaskRequest, ft: FloorTask):
        spent = self.clock() - self.first_seen[task.deadline_block]
        left = self.batch_seconds - spent - self.miner.budget.polish_seconds
        if left < MIN_ATTEMPT_SECONDS:
            log.warning("task %s: %.0f s into its batch, no time for the model: floor miner only", task.task_id, spent)
            return None
        return self.miner.solve(ft, max_seconds=left)


def build_strategy(model: str | None = None, reasoning_effort: str | None = None, results_path: str | None = None,
                   parallel: int | None = None) -> ClaudeStrategy:
    env = os.environ
    budget = {k: kind(env[name]) for k, (name, kind) in KNOBS.items() if env.get(name)}
    options = {"name": model, "effort": reasoning_effort,
               "call_seconds": float(env["KOBER_AGENT_CALL_SECONDS"]) if env.get("KOBER_AGENT_CALL_SECONDS") else None}
    miner = claude_miner(model={k: v for k, v in options.items() if v}, budget=budget)
    strategy = ClaudeStrategy(miner, results_path, parallel or int(env.get("KOBER_AGENT_PARALLEL", "4")),
                              batch_seconds=float(env.get("KOBER_AGENT_BATCH_SECONDS") or BATCH_SECONDS))
    log.info("claude miner: model=%s effort=%s parallel=%d batch=%.0fs ghidra=%s budget=%s, subscription CLI, no API key",
             miner.model.name, miner.model.effort, strategy.parallel, strategy.batch_seconds, miner.draft is not None,
             miner.budget.as_dict())
    return strategy
