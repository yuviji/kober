"""Validator <-> miner wire protocol.

bittensor 11 has no axon/dendrite classes: miners publish ip:port on chain
with `ServeAxon`, and validators call them over plain HTTP with requests
signed by the validator hotkey (`bittensor.http_auth`, btauth/1).

The protocol is asynchronous, so the 225-block answer window (45 minutes on
testnet) never rides on one open HTTP request:

1. POST TASKS_PATH, body `TaskBatch`: the validator issues a miner's private
   batch. The miner answers 202 at once and solves in the background.
2. POST ANSWERS_PATH, body `AnswerQuery`: the validator polls for the task ids
   it issued until every one is answered or the chain passes the batch's
   `deadline_block`. The miner replies with an `AnswerSet` holding whatever is
   ready, and signs that response body with its own hotkey (method
   RESPONSE_METHOD), so an answer cannot be altered in transit or attributed
   to the wrong miner.

Lateness is decided by chain block: an answer counts only if the validator
holds it at a block <= deadline_block.
"""

from __future__ import annotations

import base64
import json
from dataclasses import asdict, dataclass, field

TASKS_PATH = "/kober/v1/tasks"
ANSWERS_PATH = "/kober/v1/answers"
RESPONSE_METHOD = "RESPONSE"  # btauth method label for a miner-signed response body

MAX_SOURCE_BYTES = 64 * 1024
MAX_TASKS_PER_BATCH = 16


def max_answer_body(n_tasks: int) -> int:
    """Largest AnswerSet body the validator reads for n tasks; anything bigger is dropped unread."""
    return n_tasks * (MAX_SOURCE_BYTES + 4096) + 4096


def _dumps(obj) -> bytes:
    return json.dumps(obj, sort_keys=True, separators=(",", ":"), ensure_ascii=False).encode()


@dataclass(frozen=True)
class TaskRequest:
    """What a miner sees: the object file and how it was built, never the source."""

    task_id: str
    round: int
    object_b64: str
    symbol: str
    tier: str
    flags: tuple[str, ...]
    context_header: str
    deadline_block: int

    @property
    def object_bytes(self) -> bytes:
        return base64.b64decode(self.object_b64)

    def to_dict(self) -> dict:
        d = asdict(self)
        d["flags"] = list(self.flags)
        return d

    @classmethod
    def from_dict(cls, d: dict) -> TaskRequest:
        d = dict(d)
        d["flags"] = tuple(d["flags"])
        return cls(**d)

    def to_json(self) -> bytes:
        return _dumps(self.to_dict())

    @classmethod
    def from_json(cls, raw: bytes) -> TaskRequest:
        return cls.from_dict(json.loads(raw))


@dataclass(frozen=True)
class TaskBatch:
    tasks: tuple[TaskRequest, ...]

    def to_json(self) -> bytes:
        return _dumps({"tasks": [t.to_dict() for t in self.tasks]})

    @classmethod
    def from_json(cls, raw: bytes) -> TaskBatch:
        tasks = json.loads(raw)["tasks"]
        if not isinstance(tasks, list) or not 0 < len(tasks) <= MAX_TASKS_PER_BATCH:
            raise ValueError(f"a batch holds 1 to {MAX_TASKS_PER_BATCH} tasks")
        return cls(tuple(TaskRequest.from_dict(t) for t in tasks))


@dataclass(frozen=True)
class AnswerQuery:
    task_ids: tuple[str, ...]

    def to_json(self) -> bytes:
        return _dumps({"task_ids": list(self.task_ids)})

    @classmethod
    def from_json(cls, raw: bytes) -> AnswerQuery:
        ids = json.loads(raw)["task_ids"]
        if not isinstance(ids, list) or len(ids) > MAX_TASKS_PER_BATCH or not all(isinstance(i, str) for i in ids):
            raise ValueError(f"task_ids must be a list of at most {MAX_TASKS_PER_BATCH} strings")
        return cls(tuple(ids))


@dataclass(frozen=True)
class AnswerSet:
    """The miner's ready answers: task_id -> one C translation unit defining the task's symbol."""

    answers: dict[str, str] = field(default_factory=dict)
    notes: dict = field(default_factory=dict)

    def to_json(self) -> bytes:
        return _dumps({"answers": self.answers, "notes": self.notes})

    @classmethod
    def from_json(cls, raw: bytes) -> AnswerSet:
        d = json.loads(raw)
        answers = d.get("answers")
        if not isinstance(answers, dict) or not all(
            isinstance(k, str) and isinstance(v, str) for k, v in answers.items()
        ):
            raise ValueError("answers must map task_id strings to source strings")
        notes = d.get("notes")
        return cls(answers=answers, notes=notes if isinstance(notes, dict) else {})
