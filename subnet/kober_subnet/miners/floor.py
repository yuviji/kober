"""The public reference miner (the floor) as a subnet strategy.

It runs ``kober.floor.FloorMiner`` with its published budget: nearest-corpus
retrieval, then a bounded permuter climb, each candidate compiled through the
checker's sandbox. It reads only what the validator sent (object, symbol,
tier, context header); it never sees a task's source or seed.

The search is CPU-bound, so at most ``KOBER_FLOOR_PARALLEL`` tasks (default 2)
run at once, each on its own ``FloorMiner`` (the retriever's caches are not
shared across threads).
"""

from __future__ import annotations

import logging
import os
import queue

from kober.floor.budget import Budget
from kober.floor.miner import FloorMiner
from kober.floor.task import FloorTask

from ..protocol import TaskRequest

log = logging.getLogger("kober.miner.floor")


def fallback(task: TaskRequest) -> str:
    return f"int {task.symbol}(void)\n{{\n    return 0;\n}}\n"


class FloorStrategy:
    def __init__(self, budget: Budget = Budget(), parallel: int | None = None) -> None:
        self.budget = budget
        n = parallel or int(os.environ.get("KOBER_FLOOR_PARALLEL", "2"))
        self.miners: queue.Queue[FloorMiner] = queue.Queue()
        for _ in range(max(1, n)):
            self.miners.put(FloorMiner(budget))

    def solve(self, task: TaskRequest, hotkey: str) -> str:
        ft = FloorTask(task.task_id, task.symbol, task.tier, task.object_bytes, task.context_header, 0)
        miner = self.miners.get()
        try:
            r = miner.solve(ft)
        except Exception:  # noqa: BLE001  (one bad task must not take the miner down)
            log.exception("task %s: floor search failed", task.task_id)
            return fallback(task)
        finally:
            self.miners.put(miner)
        log.info("task %s %s: exact=%s m=%.4f stage=%s evals=%d %.1fs reject=%s", task.task_id, task.tier,
                 r.exact, r.m, r.stage, r.evals, r.seconds, r.reject_reason)
        return r.source or fallback(task)


def build_strategy() -> FloorStrategy:
    return FloorStrategy()
