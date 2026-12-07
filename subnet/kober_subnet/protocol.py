"""Validator <-> miner wire protocol.

bittensor 11 has no axon/dendrite classes: miners publish ip:port on chain
with `ServeAxon`, and validators call them over plain HTTP with requests
signed by the validator hotkey (`bittensor.http_auth`, btauth/1). These two
JSON messages are the whole protocol: one POST per Proving Ground task.
"""

from __future__ import annotations

import base64
import json
from dataclasses import asdict, dataclass, field

SOLVE_PATH = "/kober/v1/solve"
MAX_SOURCE_BYTES = 64 * 1024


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

    def to_json(self) -> bytes:
        d = asdict(self)
        d["flags"] = list(self.flags)
        return json.dumps(d, sort_keys=True, separators=(",", ":")).encode()

    @classmethod
    def from_json(cls, raw: bytes) -> "TaskRequest":
        d = json.loads(raw)
        d["flags"] = tuple(d["flags"])
        return cls(**d)


@dataclass(frozen=True)
class TaskResponse:
    """The miner's answer: one C translation unit defining `symbol`."""

    task_id: str
    source: str
    notes: dict = field(default_factory=dict)

    def to_json(self) -> bytes:
        return json.dumps(asdict(self), sort_keys=True, separators=(",", ":")).encode()

    @classmethod
    def from_json(cls, raw: bytes) -> "TaskResponse":
        d = json.loads(raw)
        if not isinstance(d.get("source"), str) or not isinstance(d.get("task_id"), str):
            raise ValueError("response needs string task_id and source")
        return cls(task_id=d["task_id"], source=d["source"], notes=d.get("notes") or {})
