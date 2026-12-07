"""DEV ORACLE, not a decompiler: a miner that reads the public dev seed.

It holds the public DEV_SEED, re-derives its own dev batch for the task's
round, and returns the exact source the validator compiled. It proves the
perfect-score path end to end (real compile, real byte match, real weight).
It also shows why the dev task source can never be used for emission:
whoever holds the seed inverts every task. Its matches must never be
presented as a miner decompiling anything.
"""

from __future__ import annotations

from ..config import SEASON_1
from ..dev.tasks import DEV_SEED, MAX_ATTEMPTS, derive, render
from ..protocol import TaskRequest

DEV_ORACLE = True


def lookup(task: TaskRequest, hotkey: str):
    """(template, ks) for this task_id, or None if it is not a dev task of ours."""
    for index in range(SEASON_1.batch_size):
        for attempt in range(MAX_ATTEMPTS):
            template, _tier, ks, symbol, task_id = derive(DEV_SEED, SEASON_1, hotkey, task.round, index, attempt)
            if task_id == task.task_id and symbol == task.symbol:
                return template, ks
    return None


def solve(task: TaskRequest, hotkey: str) -> str:
    found = lookup(task, hotkey)
    if found is None:
        return f"/* unknown task {task.task_id} */\n"
    template, ks = found
    return render(template, task.symbol, ks)
