"""The two seams the validator is built around.

`TaskSource` makes each miner's private batch; `Checker` judges one
submission. The dev implementations live in `kober_subnet.dev`; the real
ones (kober.taskgen, kober.checker) plug in here without touching the
validator loop.
"""

from __future__ import annotations

from dataclasses import dataclass
from typing import Optional, Protocol

from .protocol import TaskRequest


@dataclass(frozen=True)
class Task:
    """A Proving Ground task as the validator holds it.

    `request` is what goes to the miner. `instruction_count` feeds the task
    weight; the mutated source never leaves the validator.
    """

    request: TaskRequest
    instruction_count: int
    source: str

    @property
    def task_id(self) -> str:
        return self.request.task_id

    @property
    def tier(self) -> str:
        return self.request.tier


@dataclass(frozen=True)
class Verdict:
    """Outcome of checking one submission against one task.

    reject_reason is None when the submission compiled and was compared.
    """

    exact: bool
    m: float
    reject_reason: Optional[str]
    checker_version: str


class TaskSource(Protocol):
    def batch(self, hotkey: str, tempo: int) -> list[Task]: ...


class Checker(Protocol):
    version: str

    def check(self, task: Task, source: str) -> Verdict: ...
