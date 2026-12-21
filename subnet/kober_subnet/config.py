"""The Season 1 mechanism config and its on-chain hash.

The config is a frozen dataclass. Its canonical JSON (sorted keys, no
whitespace, ASCII) is hashed with sha256; that hex digest is the config hash
every validator commits on chain at startup, so anyone can check which rules a
validator scored under. Changing any field changes the hash, and a change only
takes effect at an announced season boundary (proposal 4.4).
"""

from __future__ import annotations

import hashlib
import json
from collections.abc import Mapping
from dataclasses import dataclass, field, fields
from types import MappingProxyType

COMMITMENT_PREFIX = "kober:cfg:"


def _frozen(d: dict[str, float]) -> Mapping[str, float]:
    return MappingProxyType(dict(d))


@dataclass(frozen=True)
class SeasonConfig:
    season: int = 1
    target: str = "C11, x86-64 ELF relocatable, GCC 13.x pinned image"
    flag_tiers: tuple[str, ...] = ("O0", "O1", "O2", "Os")

    # Batch and timing (4.4)
    batch_size: int = 8
    deadline_blocks: int = 225
    tempo_blocks: int = 360
    min_task_instructions: int = 12

    # Task score (4.4): exact = 1; near miss pays only for m in [threshold, 1)
    near_miss_threshold: float = 0.9
    near_miss_cap: float = 0.2

    # Task weight w = sqrt(instruction_count) * opt_factor (4.4)
    opt_factors: Mapping[str, float] = field(
        default_factory=lambda: _frozen(
            {"O0": 0.5, "O1": 1.0, "O2": 1.5, "Os": 1.5, "long": 2.0}
        )
    )

    # Long-horizon tier (4.4)
    long_horizon_max_tasks: int = 2
    long_horizon_min_instructions: int = 300
    long_horizon_deadline_tempos: int = 3

    # Running score S <- (1 - ema_alpha) * S + ema_alpha * B (4.4)
    ema_alpha: float = 0.1

    # A task the checker could not judge (a validator-side fault) is left out
    # of B. At most this many per miner per round; beyond it they score 0, so
    # a miner cannot turn unsolved tasks into exclusions by loading the host.
    max_unjudged_tasks: int = 1

    # Once every miner's checks are done, the unjudged ones are re-checked one
    # at a time; each miner gets this much check time per round for that
    # (3x the checker's 10 s CPU limit), and past it they score 0.
    settle_budget_s: float = 30.0

    # Floor and utilisation (4.5). Q_target = target_miners * (1 - floor): the
    # sum of q when target_miners miners each match every task, so each has
    # B = 1 every tempo and its running score has converged to S = 1.
    #
    # F is the higher of the reference (floor) miner's and the retrieval
    # attacker's converged running score, measured with this exact task_score,
    # near-miss credit included (4.9). It REPLACES the proposal's 0.05
    # pre-measurement start value (4.5). Measured, docs/floor/season1-floor.json
    # and docs/taskgen.md "Season 1 floor F": the floor miner's p99 steady-state
    # running score on the ungated distribution is 0.0 (no task reached
    # m >= 0.9, so none was paid), and the attacker's last measured result is
    # 0 exact and 0 paid too. F = 0.0. The consequence: any miner whose running
    # score is above 0 earns weight at once, there is no margin below which
    # emission burns. A miner with m = 0.99 on every task and no exact match
    # converges to S = 0.162 and earns on that, so near-miss farming is paid
    # at this F; the floor miner itself still sits at S = 0 and earns nothing.
    floor: float = 0.0
    target_miners: int = 8

    # Where the unspent 1 - U goes: the UID holding the subnet owner hotkey,
    # whose miner emission the chain burns.
    burn_uid_rule: str = "subnet_owner_hotkey"

    # The checker build every validator must run, part of the committed hash so
    # a validator cannot swap checkers without changing its commitment. It is
    # what `kober checker-version` prints on a Season host (x86-64, pinned GCC
    # 13, Python 3.13); an x86 CI test fails with the new value after any edit
    # to kober/checker/*.py. On any non-local network the validator refuses to
    # run a checker whose version differs.
    checker_version: str = "kober-checker/0.1.0+py3.13+gcc-13.3.0-16-x86_64-linux-gnu+2d48eb2fa7e9+38f770e09f5d"

    @property
    def q_target(self) -> float:
        return self.target_miners * (1.0 - self.floor)

    def canonical_json(self) -> str:
        data = {f.name: getattr(self, f.name) for f in fields(self)}
        data["opt_factors"] = dict(self.opt_factors)
        data["flag_tiers"] = list(self.flag_tiers)
        return json.dumps(data, sort_keys=True, separators=(",", ":"), ensure_ascii=True)

    def config_hash(self) -> str:
        return hashlib.sha256(self.canonical_json().encode("ascii")).hexdigest()

    def commitment_payload(self) -> str:
        """What a validator commits on chain: prefix + sha256 hex (74 bytes)."""
        return f"{COMMITMENT_PREFIX}{self.config_hash()}"


SEASON_1 = SeasonConfig()
