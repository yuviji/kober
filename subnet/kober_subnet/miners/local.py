"""The local (non-paid) miner as a subnet strategy: ``--strategy local``.

``kober.floor.local.LocalMiner``: wider retrieval, a successive-halving climb and constant snapping. It
is not the public reference miner (``--strategy floor``, whose budget measures F). It reads only what the
validator sent, calls no model and no network, and at most ``KOBER_LOCAL_PARALLEL`` tasks (default 2) run at
once, each on its own miner.
"""

from __future__ import annotations

import os
import queue

from kober.floor.local import LOCAL_BUDGET, LocalMiner

from .floor import FloorStrategy


class LocalStrategy(FloorStrategy):
    def __init__(self, parallel: int | None = None) -> None:
        self.budget = LOCAL_BUDGET
        n = parallel or int(os.environ.get("KOBER_LOCAL_PARALLEL", "2"))
        self.miners: queue.Queue[LocalMiner] = queue.Queue()
        for _ in range(max(1, n)):
            self.miners.put(LocalMiner(LOCAL_BUDGET))


def build_strategy() -> LocalStrategy:
    return LocalStrategy()
