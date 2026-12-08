"""Per-task s, batch score B, running score S and the floor F, with the subnet's own scoring code.

`kober_subnet.scoring` is pure (it imports only its config), so it is imported from `subnet/` directly
instead of being copied. Nothing here talks to a chain.

F from a finite measurement. A hotkey's running score follows S <- 0.9 S + 0.1 B (proposal 4.4). If its batch
scores B_t are draws from one distribution with mean mu, S converges to mu: E[S] = mu is the fixed point of
the recursion. So F is estimated as the mean batch score over the measured batches (one batch per demo
hotkey, 8 tasks each). A bootstrap interval over batches (2000 resamples, fixed seed) says how far that mean
may be from the long-run value. `S_replayed` replays the batches through the recursion from S = 0 as a
sanity figure; it starts below mu and is not F.
"""

from __future__ import annotations

import random
import statistics
import sys
from pathlib import Path

_SUBNET = Path(__file__).resolve().parents[2] / "subnet"
if str(_SUBNET) not in sys.path:
    sys.path.insert(0, str(_SUBNET))

from kober_subnet.config import SEASON_1  # noqa: E402
from kober_subnet.scoring import ScoredTask, batch_score, task_score, task_weight, update_running  # noqa: E402

BOOTSTRAP = 2000
BOOTSTRAP_SEED = 20261207


def task_row(task_id: str, hotkey: str, tier: str, n_insns: int, exact: bool, m: float, rejected: bool) -> dict:
    return {"task_id": task_id, "hotkey": hotkey, "tier": tier, "n_insns": n_insns, "exact": exact,
            "m": round(m, 6), "rejected": rejected,
            "s": task_score(exact, m, rejected), "w": task_weight(n_insns, tier)}


def batches(rows: list[dict]) -> list[dict]:
    """One batch per hotkey, in first-seen order: B = sum(w s) / sum(w)."""
    by: dict[str, list[dict]] = {}
    for r in rows:
        by.setdefault(r["hotkey"], []).append(r)
    return [{"hotkey": h, "tasks": len(rs), "exact": sum(r["exact"] for r in rs),
             "B": batch_score(ScoredTask(r["w"], r["s"]) for r in rs)} for h, rs in by.items()]


def floor_estimate(bs: list[dict]) -> dict:
    xs = [b["B"] for b in bs]
    if not xs:
        return {"batches": 0}
    rng = random.Random(BOOTSTRAP_SEED)
    means = sorted(statistics.fmean(rng.choices(xs, k=len(xs))) for _ in range(BOOTSTRAP))
    s = 0.0
    for x in xs:
        s = update_running(s, x)
    return {"batches": len(xs), "F": statistics.fmean(xs), "stdev": statistics.pstdev(xs),
            "bootstrap_95": [means[int(0.025 * BOOTSTRAP)], means[int(0.975 * BOOTSTRAP) - 1]],
            "S_replayed": s, "season_floor_in_use": SEASON_1.floor}
