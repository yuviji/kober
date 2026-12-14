"""The 32 public sample tasks, as a miner receives them.

``secret.c`` and ``secret.json`` are never opened. The index records which
demo hotkey each task belongs to: four hotkeys, eight tasks each, in order.
"""

from __future__ import annotations

import base64
import json
from dataclasses import dataclass
from pathlib import Path

from ..protocol import TaskRequest

_REPO = Path(__file__).resolve().parents[3]


def repo_root() -> Path:
    return _REPO


def samples_dir() -> Path:
    return _REPO / "corpus" / "sample-tasks"


@dataclass(frozen=True)
class Sample:
    request: TaskRequest
    n_insns: int
    hotkey: str


def load_samples(root: Path | None = None) -> list[Sample]:
    root = root or samples_dir()
    index = json.loads((root / "index.json").read_text())
    hotkeys = list(index["hotkeys"])
    rows = list(index["tasks"])
    if not hotkeys or len(rows) % len(hotkeys) != 0:
        raise ValueError(f"{root} index has {len(rows)} tasks and {len(hotkeys)} hotkeys")
    per = len(rows) // len(hotkeys)
    samples = []
    for position, row in enumerate(rows):
        directory = root / row["task_id"]
        public = json.loads((directory / "task.json").read_text())
        obj = (directory / public["object_file"]).read_bytes()
        header_name = public.get("context_header_file") or ""
        header = (directory / header_name).read_text() if header_name and (directory / header_name).is_file() else ""
        request = TaskRequest(
            task_id=public["task_id"],
            round=int(index.get("tempo") or 0),
            object_b64=base64.b64encode(obj).decode(),
            symbol=public["symbol"],
            tier=public["tier"],
            flags=tuple(public["flags"]),
            context_header=header,
            deadline_block=0,
        )
        samples.append(Sample(request, int(row["n_insns"]), hotkeys[position // per]))
    return samples
