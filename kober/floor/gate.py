"""The free-task gate (proposal 4.3 step 4): does the public reference miner already solve this task?

Not wired into task issue yet. `floor_matches` runs the floor miner with `GATE_BUDGET` (retrieval and a
short climb, CPU only) and says whether the task would pay it anything: an exact match, or m >= 0.9, the
near-miss band `kober_subnet.scoring.task_score` pays.
"""

from __future__ import annotations

from kober.floor.budget import GATE_BUDGET, Budget
from kober.floor.miner import FloorMiner
from kober.floor.scoring import task_score
from kober.floor.task import FloorTask

_miner: FloorMiner | None = None


def floor_matches(task, budget: Budget = GATE_BUDGET, miner: FloorMiner | None = None) -> bool:
    """True if the reference miner scores s > 0 on `task` (a `kober.taskgen.gate.Task` or a `FloorTask`)."""
    global _miner
    if miner is None:
        if _miner is None or _miner.budget != budget:
            _miner = FloorMiner(budget)
        miner = _miner
    ft = task if isinstance(task, FloorTask) else FloorTask.from_task(task)
    r = miner.solve(ft)
    return task_score(r.exact, r.m, r.reject_reason is not None) > 0
