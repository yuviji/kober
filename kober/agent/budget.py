"""A hard, persistent USD cap on paid model calls.

`SpendLedger` is a JSON file shared by every thread and process that spends against the same cap.
Before each HTTP request the caller reserves a worst-case cost; if spent + reserved + that estimate
would pass the cap, `BudgetExceeded` is raised and nothing is sent. When the request ends the
reservation is replaced by the real cost, or released if the request was certainly not billed.

The file holds no prompts and no key: totals, a per-model split and a short per-call list.
"""

from __future__ import annotations

import contextlib
import fcntl
import json
import os
import tempfile
import threading
import time
from collections.abc import Iterator
from pathlib import Path

DEFAULT_PATH = "/tmp/kober-llm-spend.json"
PATH_ENV = "KOBER_LLM_SPEND_FILE"
MAX_CALLS_KEPT = 200
# The spend the owner approved for this miner. No cap, set or raised, may exceed it.
HARD_CEILING_USD = 10.0


class BudgetExceeded(RuntimeError):
    """The cap would be passed by this request. Nothing was sent."""


def _pid_alive(pid: int) -> bool:
    try:
        os.kill(pid, 0)
    except ProcessLookupError:
        return False
    except PermissionError:
        return True
    return True


def _empty(cap: float) -> dict:
    return {"cap_usd": cap, "spent_usd": 0.0, "reserved_usd": 0.0, "calls": 0, "prompt_tokens": 0,
            "completion_tokens": 0, "reasoning_tokens": 0, "per_model": {}, "last_updated": 0.0,
            "reservations": {}, "recent_calls": []}


class SpendLedger:
    """`cap_usd` is the lower of the one given and any cap already in the file (a cap can only be tightened)."""

    def __init__(self, path: str | os.PathLike | None = None, cap_usd: float | None = None):
        self.path = Path(path or os.environ.get(PATH_ENV) or DEFAULT_PATH)
        self.lock_path = self.path.with_name(self.path.name + ".lock")
        self._thread_lock = threading.RLock()
        self._seq = 0
        self.path.parent.mkdir(parents=True, exist_ok=True)
        with self._open() as state:
            on_disk = state.get("cap_usd")
            caps = [c for c in (cap_usd, on_disk) if c is not None and (c == c)]
            if not caps:
                raise ValueError("a spend cap is required: pass cap_usd (the ledger file has none yet)")
            if min(caps) < 0:
                raise ValueError("cap_usd must be >= 0")
            state["cap_usd"] = min(*caps, HARD_CEILING_USD)

    @contextlib.contextmanager
    def _open(self) -> Iterator[dict]:
        """Exclusive across threads and processes; the state is written back on exit."""
        with self._thread_lock, open(self.lock_path, "a+") as lock:
            fcntl.flock(lock, fcntl.LOCK_EX)
            try:
                state = self._load()
                self._reap(state)
                yield state
                self._save(state)
            finally:
                fcntl.flock(lock, fcntl.LOCK_UN)

    def _load(self) -> dict:
        try:
            state = json.loads(self.path.read_text())
        except FileNotFoundError:
            return _empty(None)  # type: ignore[arg-type]
        except json.JSONDecodeError:
            # A torn file must never reset the books: refuse to continue.
            raise BudgetExceeded(f"spend ledger {self.path} is unreadable; fix or restore it before spending")
        base = _empty(state.get("cap_usd"))
        base.update(state)
        return base

    def _reap(self, state: dict) -> None:
        """A reservation whose process died may have been billed: charge it at its worst-case estimate."""
        for rid, r in list(state["reservations"].items()):
            if r.get("pid") != os.getpid() and not _pid_alive(int(r.get("pid", 0))):
                state["reservations"].pop(rid)
                self._charge(state, r["usd"], r["model"], 0, 0, 0, r.get("task_id", ""), note="orphaned")

    @staticmethod
    def _charge(state: dict, usd: float, model: str, ptok: int, ctok: int, rtok: int, task_id: str,
                note: str = "") -> None:
        state["spent_usd"] += usd
        state["calls"] += 1
        state["prompt_tokens"] += ptok
        state["completion_tokens"] += ctok
        state["reasoning_tokens"] += rtok
        m = state["per_model"].setdefault(model, {"calls": 0, "usd": 0.0, "prompt_tokens": 0,
                                                  "completion_tokens": 0, "reasoning_tokens": 0})
        m["calls"] += 1
        m["usd"] += usd
        m["prompt_tokens"] += ptok
        m["completion_tokens"] += ctok
        m["reasoning_tokens"] += rtok
        entry = {"time": round(time.time(), 1), "model": model, "task_id": task_id, "prompt_tokens": ptok,
                 "completion_tokens": ctok, "reasoning_tokens": rtok, "usd": round(usd, 6)}
        if note:
            entry["note"] = note
        state["recent_calls"] = (state["recent_calls"] + [entry])[-MAX_CALLS_KEPT:]

    def _save(self, state: dict) -> None:
        state["reserved_usd"] = round(sum(r["usd"] for r in state["reservations"].values()), 8)
        state["spent_usd"] = round(state["spent_usd"], 8)
        state["last_updated"] = round(time.time(), 1)
        fd, tmp = tempfile.mkstemp(dir=self.path.parent, prefix=self.path.name + ".")
        try:
            with os.fdopen(fd, "w") as f:
                json.dump(state, f, indent=1)
                f.write("\n")
                f.flush()
                os.fsync(f.fileno())
            os.replace(tmp, self.path)
        except BaseException:
            with contextlib.suppress(OSError):
                os.unlink(tmp)
            raise

    # --- public API -------------------------------------------------------------------------------

    @property
    def cap_usd(self) -> float:
        with self._open() as s:
            return s["cap_usd"]

    def snapshot(self) -> dict:
        with self._open() as s:
            return json.loads(json.dumps(s))

    def set_cap(self, cap_usd: float) -> float:
        """Operator action: set the cap (also raise it, e.g. after a temporary tightening), never above
        HARD_CEILING_USD and never below what is already spent. Recorded in recent_calls."""
        if not 0 <= cap_usd <= HARD_CEILING_USD:
            raise ValueError(f"cap must be within [0, {HARD_CEILING_USD}]")
        with self._open() as s:
            old = s["cap_usd"]
            s["cap_usd"] = max(cap_usd, s["spent_usd"])
            s["recent_calls"] = (s["recent_calls"] + [{"time": round(time.time(), 1), "note":
                                 f"cap {old} -> {s['cap_usd']}"}])[-MAX_CALLS_KEPT:]
            return s["cap_usd"]

    def remaining(self) -> float:
        with self._open() as s:
            return s["cap_usd"] - s["spent_usd"] - sum(r["usd"] for r in s["reservations"].values())

    def reserve(self, estimate_usd: float, model: str = "", task_id: str = "") -> str:
        """Hold `estimate_usd` against the cap, or raise `BudgetExceeded`. Returns a reservation id."""
        if not estimate_usd >= 0:
            raise ValueError("estimate must be >= 0")
        with self._open() as s:
            held = sum(r["usd"] for r in s["reservations"].values())
            if s["spent_usd"] + held + estimate_usd > s["cap_usd"] + 1e-12:
                raise BudgetExceeded(
                    f"cap ${s['cap_usd']:.4f}: spent ${s['spent_usd']:.4f} + reserved ${held:.4f} + "
                    f"this call's worst case ${estimate_usd:.4f} would pass it")
            self._seq += 1
            rid = f"{os.getpid()}-{threading.get_ident()}-{self._seq}-{time.time_ns()}"
            s["reservations"][rid] = {"usd": estimate_usd, "model": model, "task_id": task_id,
                                      "pid": os.getpid(), "time": round(time.time(), 1)}
        return rid

    def settle(self, rid: str, usd: float, model: str, prompt_tokens: int = 0, completion_tokens: int = 0,
               reasoning_tokens: int = 0, task_id: str = "") -> None:
        """Replace the reservation with the real cost of a finished request."""
        with self._open() as s:
            s["reservations"].pop(rid, None)
            self._charge(s, usd, model, prompt_tokens, completion_tokens, reasoning_tokens, task_id)

    def release(self, rid: str, billed: bool = False, task_id: str = "") -> None:
        """Drop a reservation. `billed=True` (the request may have been served: a timeout after sending)
        keeps its worst-case estimate as spend."""
        with self._open() as s:
            r = s["reservations"].pop(rid, None)
            if r is not None and billed:
                self._charge(s, r["usd"], r["model"], 0, 0, 0, task_id or r.get("task_id", ""),
                             note="worst case, outcome unknown")
