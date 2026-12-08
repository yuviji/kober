"""Per-task s, batch score B, running score S and the floor F, with the subnet's own scoring code.

`kober_subnet.scoring` is pure (it imports only its config), so it is imported from `subnet/` directly
instead of being copied. Nothing here talks to a chain.

The floor from a finite measurement. A hotkey's running score follows S <- 0.9 S + 0.1 B (proposal 4.4), so
a hotkey that runs this miner has an S that scatters around the mean batch score mu, and q = max(0, S - F) is
convex: with F = mu the clone is above F about half the time and earns a small positive weight, which proposal
4.8 rules out ("earns nothing by construction"). So F is not the mean. `steady_state` resamples the measured
batch scores with replacement, runs the subnet's own `update_running` for `STEPS` batches from S = 0 and takes
the final S, `RUNS` times from a fixed seed, and the recommended Season F is its 99th percentile. The mean
batch score, its bootstrap interval and the percentiles are all reported; the mean is a diagnostic only.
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
RUNS = 4000
STEPS = 80  # the EMA forgets 0.9^80 of its start, below 3e-4
STEADY_SEED = 20261208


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


def steady_state(xs: list[float]) -> dict:
    """p50, p95 and p99 of the running score a hotkey converges to when its batch scores are draws from `xs`."""
    rng = random.Random(STEADY_SEED)
    finals = []
    for _ in range(RUNS):
        s = 0.0
        for _ in range(STEPS):
            s = update_running(s, rng.choice(xs))
        finals.append(s)
    finals.sort()

    def q(p: float) -> float:
        return finals[min(RUNS - 1, int(p * RUNS))]

    return {"runs": RUNS, "steps": STEPS, "p50": q(0.50), "p95": q(0.95), "p99": q(0.99)}


def floor_estimate(bs: list[dict]) -> dict:
    """Descriptive statistics of the batch scores and the recommended floor (`steady_state.p99`)."""
    xs = [b["B"] for b in bs]
    if not xs:
        return {"batches": 0}
    rng = random.Random(BOOTSTRAP_SEED)
    means = sorted(statistics.fmean(rng.choices(xs, k=len(xs))) for _ in range(BOOTSTRAP))
    ss = steady_state(xs)
    return {"batches": len(xs), "B_mean": statistics.fmean(xs), "B_stdev": statistics.pstdev(xs),
            "B_mean_bootstrap_95": [means[int(0.025 * BOOTSTRAP)], means[int(0.975 * BOOTSTRAP) - 1]],
            "steady_state": ss, "recommended_F": ss["p99"], "season_floor_in_use": SEASON_1.floor}
