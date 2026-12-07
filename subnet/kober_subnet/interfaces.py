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


JUDGED = "judged"
NOT_JUDGED = "not_judged"


@dataclass(frozen=True)
class Verdict:
    """Outcome of checking one submission against one task.

    reject_reason is None when the submission compiled and was compared.
    status is NOT_JUDGED when the validator, not the submission, failed (its
    toolchain, an unusable target): such a verdict is not scored at all,
    neither as a match nor as a zero, and the check can be retried.
    """

    exact: bool
    m: float
    reject_reason: Optional[str]
    checker_version: str
    status: str = JUDGED
    # How a not-judged first check was settled: "retried" (judged on the quiet
    # retry), "fault_follows_submission" (the task's own source still judged
    # exact, so the answer scores 0), "over_cap" (past max_unjudged_tasks).
    settled: Optional[str] = None

    @property
    def judged(self) -> bool:
        return self.status == JUDGED


class TaskSource(Protocol):
    def batch(self, hotkey: str, tempo: int) -> list[Task]: ...


class Checker(Protocol):
    version: str

    def check(self, task: Task, source: str) -> Verdict:
        """Judge `source` against `task`. May raise on a validator-side fault; the validator records that as NOT_JUDGED."""
        ...
