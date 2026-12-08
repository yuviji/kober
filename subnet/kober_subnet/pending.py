"""PendingChecker: the checker slot of a validator that has no real checker yet.

kober.checker needs the pinned x86-64 GCC 13 sandbox, which is not wired into
the validator yet. This one carries the Season's own `checker_version` (the
placeholder) so a validator on a live network can run, commit its config and
set weights, but it judges nothing: it raises, and `load_components` refuses to
pair it with a task source that issues tasks.
"""

from __future__ import annotations

from .config import SEASON_1, SeasonConfig
from .interfaces import Task


class PendingChecker:
    dev_only = False

    def __init__(self, cfg: SeasonConfig = SEASON_1):
        self.version = cfg.checker_version

    def check(self, task: Task, source: str):
        raise RuntimeError("no checker is wired into this validator; it must not be issued tasks")
