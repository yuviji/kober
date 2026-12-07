"""Per-miner Proving Ground batches: seed -> host and donors -> mutate -> strip -> gates -> task."""

from __future__ import annotations

import time
from collections import Counter
from dataclasses import dataclass, field

from kober.taskgen.corpus import Corpus, Unit
from kober.taskgen.gate import NearestNeighbours, Rejected, Task, issue
from kober.taskgen.mutate import Rng, derive_seed, mutate
from kober.taskgen.toolchain import TemporaryGcc13, Toolchain

TIER_WEIGHTS = (("O0", 1), ("O1", 2), ("O2", 3), ("Os", 2))
HOST_INSNS_O2 = (12, 300)
DONOR_INSNS_O2 = (6, 120)
MAX_ATTEMPTS = 64


class TaskGenError(Exception):
    pass


@dataclass
class Stats:
    attempts: int = 0
    rejections: Counter = field(default_factory=Counter)
    seconds: float = 0.0


class Generator:
    def __init__(self, corpus: Corpus | None = None, toolchain: Toolchain | None = None):
        self.corpus = corpus or Corpus()
        self.toolchain = toolchain or TemporaryGcc13()
        self._nn: dict[str, NearestNeighbours] = {}
        o2 = {u.id: u.n_insns["O2"] for u in self.corpus.units}
        self.hosts = [u for u in self.corpus.units if HOST_INSNS_O2[0] <= o2[u.id] <= HOST_INSNS_O2[1]]
        self.donors = [u for u in self.corpus.units if DONOR_INSNS_O2[0] <= o2[u.id] <= DONOR_INSNS_O2[1]]

    def nn(self, tier: str) -> NearestNeighbours:
        if tier not in self._nn:
            self._nn[tier] = NearestNeighbours(self.corpus.images(tier, self.toolchain), self.toolchain)
        return self._nn[tier]

    def task(self, rng: Rng, avoid_hosts: set[str] = frozenset(), stats: Stats | None = None) -> Task:
        """One task from one task seed. Deterministic: same seed, corpus and toolchain -> same task."""
        stats = stats if stats is not None else Stats()
        started = time.perf_counter()
        tier = rng.child("tier").weighted(TIER_WEIGHTS)
        nn = self.nn(tier)
        for attempt in range(MAX_ATTEMPTS):
            arng = rng.child(f"attempt{attempt}")
            stats.attempts += 1
            host = self._pick(arng.child("host"), self.hosts, avoid_hosts)
            host_image = nn.images.get(host.id)
            if host_image is None:
                stats.rejections["host_missing"] += 1
                continue
            n_donors = 1 if arng.chance(0.65) else 2
            donors: list[Unit] = []
            for k in range(n_donors):
                donors.append(self._pick(arng.child(f"donor{k}"), self.donors, {host.id, *(d.id for d in donors)}))
            mutant = mutate(host.id, (host.ast, host.function),
                            [(d.id, d.ast, d.function) for d in donors], arng.child("mutate"))
            if mutant is None:
                stats.rejections["fuse"] += 1
                continue
            try:
                task = issue(mutant, tier, arng.child("name").seed.hex()[:10], self.toolchain, host_image, nn)
            except Rejected as rej:
                stats.rejections[rej.reason] += 1
                continue
            task.secret["attempts"] = attempt + 1
            task.secret["task_seed"] = rng.seed.hex()
            stats.seconds += time.perf_counter() - started
            return task
        stats.seconds += time.perf_counter() - started
        raise TaskGenError(f"no mutant passed the gates in {MAX_ATTEMPTS} attempts")

    @staticmethod
    def _pick(rng: Rng, pool: list[Unit], avoid: set[str]) -> Unit:
        for _ in range(1000):
            u = rng.choice(pool)
            if u.id not in avoid:
                return u
        raise TaskGenError("candidate pool exhausted")

    def batch(self, validator_seed: bytes, hotkey: str, tempo: int, n: int = 8,
              stats: Stats | None = None) -> list[Task]:
        root = Rng(derive_seed(validator_seed, hotkey, tempo))
        tasks: list[Task] = []
        used: set[str] = set()
        for i in range(n):
            t = self.task(root.child(f"task{i}"), used, stats)
            used.add(t.secret["host"])
            tasks.append(t)
        return tasks


_default: Generator | None = None


def batch(validator_seed: bytes, hotkey: str, tempo: int, n: int = 8) -> list[Task]:
    """The n tasks miner `hotkey` gets from this validator in `tempo`."""
    global _default
    if _default is None:
        _default = Generator()
    return _default.batch(validator_seed, hotkey, tempo, n)
