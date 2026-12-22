"""Season 1 scoring: verdicts -> batch score -> running score -> weights.

Pure functions, no chain or I/O. Section numbers such as 4.4 and
4.5 refer to the Kober design proposal, which is not part of this repository.
"""

from __future__ import annotations

import math
from dataclasses import dataclass
from typing import Iterable, Mapping

from .config import SEASON_1, SeasonConfig


def task_score(exact: bool, m: float, rejected: bool = False, cfg: SeasonConfig = SEASON_1) -> float:
    """s = 1 for an exact match; 0.2 * ((m - 0.9) / 0.1)^2 for 0.9 < m < 1; else 0.

    A rejected or late submission scores 0 whatever m says. A non-exact
    submission with m >= 1 (identical instruction text, different bytes, e.g.
    a relocation to the wrong symbol) is paid as the m -> 1 limit of the
    near-miss curve, i.e. the cap, never as a match.
    """
    if rejected:
        return 0.0
    if exact:
        return 1.0
    lo = cfg.near_miss_threshold
    if m < lo:
        return 0.0
    m = min(m, 1.0)
    return cfg.near_miss_cap * ((m - lo) / (1.0 - lo)) ** 2


def task_weight(instruction_count: int, tier: str, cfg: SeasonConfig = SEASON_1) -> float:
    """w = sqrt(instruction_count) * opt_factor, opt_factor by flag tier or 'long'."""
    if instruction_count < 0:
        raise ValueError("instruction_count must be >= 0")
    try:
        factor = cfg.opt_factors[tier]
    except KeyError:
        raise ValueError(f"unknown tier {tier!r}; expected one of {sorted(cfg.opt_factors)}") from None
    return math.sqrt(instruction_count) * factor


@dataclass(frozen=True)
class ScoredTask:
    weight: float
    score: float


def batch_score(tasks: Iterable[ScoredTask]) -> float:
    """B = sum(w * s) / sum(w); 0 for an empty or zero-weight batch."""
    tasks = list(tasks)
    total = sum(t.weight for t in tasks)
    if total <= 0:
        return 0.0
    return sum(t.weight * t.score for t in tasks) / total


def update_running(previous: float, batch: float, cfg: SeasonConfig = SEASON_1) -> float:
    """S <- 0.9 S + 0.1 B. New hotkeys start from previous = 0."""
    return (1.0 - cfg.ema_alpha) * previous + cfg.ema_alpha * batch


@dataclass(frozen=True)
class WeightVector:
    """Normalised weights over UIDs (they sum to 1) plus the terms that made them."""

    weights: dict[int, float]
    utilisation: float
    burn_uid: int
    burn_weight: float
    q: dict[int, float]


def compute_weights(
    running: Mapping[int, float],
    burn_uid: int,
    cfg: SeasonConfig = SEASON_1,
) -> WeightVector:
    """Running scores per miner UID -> the weight vector a validator sets (4.5).

    q_i = max(0, S_i - F); U = min(1, sum q / Q_target); w_i = U q_i^2 / sum q^2;
    the burn UID gets 1 - U. With no miner above the floor all weight burns.
    The burn UID is never treated as a miner, even if it appears in `running`.
    """
    q = {uid: max(0.0, s - cfg.floor) for uid, s in running.items() if uid != burn_uid}
    total_q = sum(q.values())
    utilisation = min(1.0, total_q / cfg.q_target) if cfg.q_target > 0 else 0.0
    sum_sq = sum(v * v for v in q.values())

    weights: dict[int, float] = {}
    if sum_sq > 0:
        for uid, v in q.items():
            if v > 0:
                weights[uid] = utilisation * v * v / sum_sq
    burn_weight = 0.0 if utilisation >= 1.0 else max(0.0, 1.0 - sum(weights.values()))
    weights[burn_uid] = burn_weight
    return WeightVector(
        weights=weights,
        utilisation=utilisation,
        burn_uid=burn_uid,
        burn_weight=burn_weight,
        q=q,
    )
