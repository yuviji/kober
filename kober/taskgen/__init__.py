"""Kober Proving Ground task generation (see docs/taskgen.md)."""

from kober.taskgen.mutate import derive_seed
from kober.taskgen.pipeline import batch

__all__ = ["batch", "derive_seed"]
