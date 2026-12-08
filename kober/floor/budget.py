"""The floor miner's fixed, published budgets. F is only reproducible if these are."""

from __future__ import annotations

from dataclasses import asdict, dataclass

FLOOR_VERSION = "kober-floor/1"


@dataclass(frozen=True)
class Budget:
    """Everything that bounds one task's search.

    Evaluations are compiles through the checker's sandbox (about 0.2 CPU-seconds each), so
    a task costs at most `max_evals` of them plus one final `kober.checker.check`.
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

    @property
    def max_evals(self) -> int:
        return self.header_k + self.image_k + self.permute_evals + (1 if self.decompiler else 0)

    def as_dict(self) -> dict:
        return {**asdict(self), "max_evals": self.max_evals}


GATE_BUDGET = Budget(permute_evals=60, stall_restart=30)
"""What `floor_matches` spends per candidate task: retrieval and a short climb, CPU only."""
