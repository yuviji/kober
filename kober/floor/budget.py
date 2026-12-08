"""The floor miner's fixed, published budgets. F is only reproducible if these are."""

from __future__ import annotations

from dataclasses import asdict, dataclass

FLOOR_VERSION = "kober-floor/1"


@dataclass(frozen=True)
class Budget:
    """Everything that bounds one task's search.

    Evaluations are compiles through the checker's sandbox (about 0.2 CPU-seconds each), so
    a task costs at most `max_evals` of them plus the full `kober.checker.check` of each source whose
    function image equals the target's, plus one final check. The budget is counted in evaluations,
    not seconds, so F does not depend on the machine; `max_seconds` is an optional wall-clock cap per
    task for smoke runs and is off for a measurement of record.
    """

    seed: str = "kober-floor-seed-v1"
    # Stage a: retrieval. The best `header_k` units by header containment and the best `image_k` by
    # instruction-token similarity to the target object, deduplicated; each is compiled and scored once.
    header_k: int = 3
    image_k: int = 3
    # Stage b: hill-climb from the best candidate; each step is one edit and one compile.
    permute_evals: int = 300
    # Restart from the next-best retrieved candidate after this many evaluations without improvement.
    stall_restart: int = 100
    # Stage c: an external decompiler pass (off unless asked for and installed).
    decompiler: bool = False
    max_seconds: float | None = None
    # How many of the best sources get the full checker verdict, best first, until one is not rejected
    # (an allow-list reject of the best source must not zero a task a lower candidate would pay).
    final_checks: int = 3

    @property
    def max_evals(self) -> int:
        """Retrieved candidates may be scored twice (as retrieved, then with the target's extern names)."""
        return 2 * (self.header_k + self.image_k) + self.permute_evals + (1 if self.decompiler else 0)

    def as_dict(self) -> dict:
        return {**asdict(self), "max_evals": self.max_evals}


OFFLINE_BUDGET = Budget()
"""The reference-miner gate when a season's base pool is built offline (proposal 4.3 step 4): the full budget."""

RETRIEVAL_BUDGET = Budget(permute_evals=0)
"""What a validator re-checks on privately mutated tasks: retrieval only (compiles, no climb), CPU only."""
