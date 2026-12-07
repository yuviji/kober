"""A miner that answers every task with text that is not C. Expected verdict: compile_error."""

from __future__ import annotations

from ..protocol import TaskRequest


def solve(task: TaskRequest, hotkey: str) -> str:
    return f"this is not C {task.task_id} )))\n"
