"""Per-miner Proving Ground batches: seed -> host and donors -> mutate -> strip -> gates -> task."""

from __future__ import annotations

import dataclasses
import logging
import time
from collections import Counter
from dataclasses import dataclass, field

from kober.checker.sandbox import HostFault
from kober.taskgen.corpus import Corpus, Unit
from kober.taskgen.gate import CorpusData, GateContext, NearestNeighbours, Rejected, Task, issue
from kober.taskgen.mutate import Mutant, Rng, derive_seed, mutate
from kober.taskgen.resample import ProcessEvaluator, ResampleGate
from kober.taskgen.toolchain import TIERS, CompileLimit, Toolchain

log = logging.getLogger(__name__)
TIER_WEIGHTS = (("O0", 1), ("O1", 2), ("O2", 3), ("Os", 2))
HOST_INSNS_O2 = (12, 300)
DONOR_INSNS_O2 = (6, 120)
MAX_ATTEMPTS = 64
SEASON_1_RESAMPLE = ResampleGate()


class TaskGenError(Exception):
    pass


@dataclass
class Stats:
    attempts: int = 0
    evaluations: int = 0  # grammar-resample candidates scored, accepted or not
    rejections: Counter = field(default_factory=Counter)
    seconds: float = 0.0


class Generator:
    def __init__(self, corpus: Corpus | None = None, toolchain: Toolchain | None = None,
                 resample: ResampleGate | None = SEASON_1_RESAMPLE, workers: int | None = None):
        """`resample=None` switches the grammar-resample gate off (only for measuring what it costs)."""
        self.corpus = corpus or Corpus()
        self.toolchain = toolchain or Toolchain()
        self.evaluator = ProcessEvaluator(self.corpus, workers) if resample is not None and workers != 1 else None
        if resample is not None and self.evaluator is not None:
            resample = dataclasses.replace(resample, evaluate=self.evaluator)
        self.resample = resample
        self._nn: dict[str, NearestNeighbours] = {}
        self._data: CorpusData | None = None
        o2 = {u.id: u.n_insns["O2"] for u in self.corpus.units}
        self.hosts = [u for u in self.corpus.units if HOST_INSNS_O2[0] <= o2[u.id] <= HOST_INSNS_O2[1]]
        self.donors = [u for u in self.corpus.units if DONOR_INSNS_O2[0] <= o2[u.id] <= DONOR_INSNS_O2[1]]

    def nn(self, tier: str) -> NearestNeighbours:
        if tier not in self._nn:
            imgs = self.corpus.images(tier, self.toolchain)
            self._nn[tier] = NearestNeighbours({**imgs.main, **imgs.helpers})
        return self._nn[tier]

    def host_image(self, tier: str, unit_id: str):
        return self.corpus.images(tier, self.toolchain).main.get(unit_id)

    @property
    def data(self) -> CorpusData:
        if self._data is None:
            self._data = CorpusData(b for t in TIERS for b in self.corpus.images(t, self.toolchain).data.values())
        return self._data

    def close(self) -> None:
        if self.evaluator is not None:
            self.evaluator.close()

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
            host_image = self.host_image(tier, host.id)
            if host_image is None:
                stats.rejections["host_missing"] += 1
                continue
            n_donors = 1 if arng.chance(0.65) else 2
            donors: list[Unit] = []
            for k in range(n_donors):
                donors.append(self._pick(arng.child(f"donor{k}"), self.donors, {host.id, *(d.id for d in donors)}))
            g = GateContext(self.toolchain, host_image, nn, self.data, self.resample)
            try:
                mutant = mutate(host.id, (host.ast, host.function),
                                [(d.id, d.ast, d.function) for d in donors], arng.child("mutate"))
                if mutant is None:
                    stats.rejections["fuse"] += 1
                    continue
                task = issue(mutant, tier, arng.child("name").seed.hex()[:10], g, arng.child("header"))
            except Rejected as rej:
                stats.rejections[rej.reason] += 1
                stats.evaluations += rej.evaluations
                continue
            except (CompileLimit, HostFault):  # the mutant's own compile kept hitting a limit or a host fault
                stats.rejections["compile_limit"] += 1
                continue
            except Exception as exc:  # a grammar bug on one input: counted and logged, never a crashed batch
                log.exception("task attempt failed (host %s)", host.id)
                stats.rejections[f"error:{type(exc).__name__}"] += 1
                continue
            stats.evaluations += task.secret["resample"].get("evaluations", 0)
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


def fragment_seed(secret: dict) -> bytes:
    """The seed of the stream an issued task's synthesised fragments were drawn from."""
    arng = Rng(bytes.fromhex(secret["task_seed"])).child(f"attempt{secret['attempts'] - 1}")
    return arng.child("mutate").child("fragments").seed


def mutant_for(secret: dict, host: Unit, donors: list[Unit]) -> Mutant | None:
    """Rebuild an issued task's mutant from its secret record (task seed and attempt number)."""
    arng = Rng(bytes.fromhex(secret["task_seed"])).child(f"attempt{secret['attempts'] - 1}")
    return mutate(host.id, (host.ast, host.function), [(d.id, d.ast, d.function) for d in donors],
                  arng.child("mutate"))


_default: Generator | None = None


def batch(validator_seed: bytes, hotkey: str, tempo: int, n: int = 8) -> list[Task]:
    """The n tasks miner `hotkey` gets from this validator in `tempo`."""
    global _default
    if _default is None:
        _default = Generator()
    return _default.batch(validator_seed, hotkey, tempo, n)
