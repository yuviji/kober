"""PoolTaskSource: tasks from a directory of pre-generated private tasks.

The directory is what `python -m kober.taskgen.measure --emit` writes (one
sub-directory per task: target.o, context.h, task.json, secret.c, plus an
index.json). The pool is generated elsewhere (an x86-64 box, from a seed that
never enters this repo) and read here.

Assignment is deterministic per (hotkey, tempo) and a task is never issued to
a second hotkey:

* a new (hotkey, tempo) takes the batch_size still-unassigned tasks that rank
  first under sha256(pool_id | hotkey | tempo | task_id);
* the choice is written to a ledger (`ledger.json` in the state directory)
  before the batch is returned, so a restarted validator regenerates exactly
  the batch it already issued, and no later batch of any hotkey reuses it;
* when fewer than batch_size tasks are left, the batch is whatever remains
  (possibly empty). The validator does not score a miner it could not issue to.

On any chain that is not a dev chain the source refuses a pool built from the
public demo seed, the public `corpus/sample-tasks` directory, or any index
that is not marked private (`check_chain`).
"""

from __future__ import annotations

import base64
import hashlib
import json
import threading
from pathlib import Path

from .config import SEASON_1, SeasonConfig
from .interfaces import Task
from .protocol import MAX_TASKS_PER_BATCH, TaskRequest

PUBLIC_DEMO_SEED = "kober-public-demo-seed-v1"
PUBLIC_SAMPLE_PARTS = ("corpus", "sample-tasks")


class PoolRefused(RuntimeError):
    pass


def _sha(*parts: str) -> str:
    return hashlib.sha256("\x1f".join(parts).encode()).hexdigest()


def public_reason(root: Path, index: dict) -> str | None:
    """Why this pool counts as public (None if it looks private)."""
    if tuple(root.resolve().parts[-2:]) == PUBLIC_SAMPLE_PARTS:
        return "it is the public sample-tasks directory"
    if index.get("seed") == PUBLIC_DEMO_SEED:
        return "its index names the public demo seed"
    if any(str(h).startswith("demo-hotkey") for h in index.get("hotkeys", [])):
        return "its tasks were generated for the public demo hotkeys"
    if index.get("private") is not True:
        return 'its index.json does not say "private": true'
    return None


TASK_FILES = ("task.json", "context.h", "secret.c")


class PoolTaskSource:
    dev_only = False
    finite = True  # the validator issues to one hotkey at a time, in a fixed order

    def __init__(self, root: Path | str, ledger: Path | str, cfg: SeasonConfig = SEASON_1):
        self.root = Path(root).expanduser()
        self.cfg = cfg
        self.ledger_path = Path(ledger).expanduser()
        index_path = self.root / "index.json"
        if not index_path.is_file():
            raise PoolRefused(f"{self.root} has no index.json: not a task pool")
        self.index = json.loads(index_path.read_text())
        self.pool_id = _sha("kober-pool", *sorted(t["task_id"] for t in self.index["tasks"]))[:16]
        self.task_ids = sorted(t["task_id"] for t in self.index["tasks"])
        for tid in self.task_ids:
            d = self.root / tid
            missing = [f for f in TASK_FILES if not (d / f).is_file()]
            if missing or not (d / "target.o").is_file():
                raise PoolRefused(f"pool task {tid} is incomplete in {self.root}: {missing or ['target.o']}")
        self.lock = threading.Lock()
        data = json.loads(self.ledger_path.read_text()) if self.ledger_path.exists() else {}
        if data and data.get("pool_id") != self.pool_id:
            raise PoolRefused(f"{self.ledger_path} belongs to pool {data.get('pool_id')}, not {self.pool_id}")
        self.batches: dict[str, list[str]] = data.get("batches", {})  # "hotkey|tempo" -> task ids
        self.assigned: dict[str, str] = {tid: k.split("|")[0] for k, ids in self.batches.items() for tid in ids}

    def check_chain(self, dev_chain: bool) -> None:
        """Refuse a public pool anywhere but a dev chain."""
        reason = public_reason(self.root, self.index)
        if reason and not dev_chain:
            raise PoolRefused(f"refusing pool {self.root}: {reason}; a public pool is for a dev chain only")

    def remaining(self) -> int:
        return len(self.task_ids) - len(self.assigned)

    def _save(self) -> None:
        self.ledger_path.parent.mkdir(parents=True, exist_ok=True)
        tmp = self.ledger_path.with_suffix(".tmp")
        tmp.write_text(json.dumps({"pool_id": self.pool_id, "batches": self.batches}, indent=1, sort_keys=True))
        tmp.replace(self.ledger_path)

    def _load(self, task_id: str, tempo: int) -> Task:
        d = self.root / task_id
        public = json.loads((d / "task.json").read_text())
        obj = (d / public["object_file"]).read_bytes()
        request = TaskRequest(
            task_id=public["task_id"],
            round=tempo,
            object_b64=base64.b64encode(obj).decode(),
            symbol=public["symbol"],
            tier=public["tier"],
            flags=tuple(public["flags"]),
            context_header=(d / public["context_header_file"]).read_text(),
            deadline_block=0,  # stamped by the validator when it sends the task
        )
        return Task(request=request, instruction_count=int(public["n_insns"]), source=(d / "secret.c").read_text())

    def batch(self, hotkey: str, tempo: int) -> list[Task]:
        key = f"{hotkey}|{tempo}"
        with self.lock:
            if key not in self.batches:
                free = [t for t in self.task_ids if t not in self.assigned]
                free.sort(key=lambda t: _sha(self.pool_id, hotkey, str(tempo), t))
                take = free[: min(self.cfg.batch_size, MAX_TASKS_PER_BATCH)]
                self.batches[key] = take
                self.assigned.update({t: hotkey for t in take})
                self._save()
            ids = list(self.batches[key])
        return [self._load(t, tempo) for t in ids]


class NoTasks:
    """Task source for a validator with no pool yet: issues nothing, so every round holds its weights."""

    dev_only = False

    def batch(self, hotkey: str, tempo: int) -> list[Task]:
        return []
