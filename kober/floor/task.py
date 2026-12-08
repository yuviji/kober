"""What a miner receives, and nothing else (task.json, target.o, context.h)."""

from __future__ import annotations

import json
from dataclasses import dataclass
from pathlib import Path


@dataclass(frozen=True)
class FloorTask:
    task_id: str
    symbol: str
    tier: str
    object: bytes
    context_header: str
    n_insns: int
    helpers: tuple[str, ...] = ()

    @classmethod
    def from_dir(cls, d: Path) -> FloorTask:
        """Read only the public files; `secret.*` is never opened."""
        pub = json.loads((d / "task.json").read_text())
        return cls(pub["task_id"], pub["symbol"], pub["tier"], (d / pub["object_file"]).read_bytes(),
                   (d / pub["context_header_file"]).read_text(), pub["n_insns"], tuple(pub["helpers"]))

    @classmethod
    def from_task(cls, t) -> FloorTask:
        """From a `kober.taskgen.gate.Task` (its `secret` is not touched)."""
        return cls(t.task_id, t.symbol, t.tier, t.object, t.context_header, t.n_insns, tuple(t.helpers))
