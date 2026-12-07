"""DEV ONLY: a miner that knows the dev answers.

It holds the public DEV_SEED, re-derives its own DevTaskSource batch for the
task's round, and returns the exact source the validator compiled. It proves
the perfect-score path end to end (real compile, real byte match, real
weight). It also shows why the dev task source can never be used for
emission: whoever holds the seed inverts every task.
"""

from __future__ import annotations

from ..config import SEASON_1
from ..dev.tasks import DevTaskSource, render
from ..protocol import TaskRequest

_SOURCE = DevTaskSource()
MAX_ATTEMPTS = 8


def lookup(task: TaskRequest, hotkey: str):
    """(template, ks) for this task_id, or None if it is not a dev task of ours."""
    for index in range(SEASON_1.batch_size):
        for attempt in range(MAX_ATTEMPTS):
            template, _tier, ks, symbol, task_id = _SOURCE.derive(hotkey, task.round, index, attempt)
            if task_id == task.task_id and symbol == task.symbol:
                return template, ks
    return None


def solve(task: TaskRequest, hotkey: str) -> str:
    found = lookup(task, hotkey)
    if found is None:
        return f"/* unknown task {task.task_id} */\n"
    template, ks = found
    return render(template, task.symbol, ks)
