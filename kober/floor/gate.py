"""The reference-miner gate (proposal 4.3 step 4): does the public reference miner already solve this task?

Not wired into task issue yet. `floor_matches` runs the floor miner and says whether the task must not be
issued: the miner scores on it (an exact match, or m above the near-miss threshold `task_score` pays), or
the miner could not be tested on it. The gate **fails closed**: an unreadable target, a check the host
stopped and kept stopping, or any compile the sandbox limits stopped (`compile_limits > 0`, even if the
rest of the search finished) all answer True, because a task the reference miner could not be run in full
is not known to be hard.

Two budgets, two call sites:

- `reference_gate(task)` with `OFFLINE_BUDGET` (the full measurement budget): when a season's base pool is
  built offline, on the owner's hardware.
- `retrieval_gate(task)` with `RETRIEVAL_BUDGET` (retrieval only, no climb): the CPU-cheap re-check a
  validator applies to a privately mutated task.
"""

from __future__ import annotations

from kober.floor.budget import OFFLINE_BUDGET, RETRIEVAL_BUDGET, Budget
from kober.floor.miner import FloorMiner, FloorResult
from kober.floor.scoring import task_score
from kober.floor.task import FloorTask

_miners: dict[Budget, FloorMiner] = {}


def blocks(r: FloorResult) -> bool:
    """True if a floor result means the task must not be issued."""
    if not r.judged or r.reject_reason == "target_unreadable" or r.compile_limits > 0:
        return True
    return task_score(r.exact, r.m, r.reject_reason is not None) > 0


def floor_matches(task, budget: Budget = OFFLINE_BUDGET, miner: FloorMiner | None = None) -> bool:
    """True if `task` (a `kober.taskgen.gate.Task` or a `FloorTask`) must not be issued."""
    if miner is None:
        if budget not in _miners:
            _miners[budget] = FloorMiner(budget)
        miner = _miners[budget]
    ft = task if isinstance(task, FloorTask) else FloorTask.from_task(task)
    return blocks(miner.solve(ft))


def reference_gate(task, miner: FloorMiner | None = None) -> bool:
    return floor_matches(task, OFFLINE_BUDGET, miner)


def retrieval_gate(task, miner: FloorMiner | None = None) -> bool:
    return floor_matches(task, RETRIEVAL_BUDGET, miner)
