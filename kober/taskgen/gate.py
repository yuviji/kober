"""Issue gates and the corpus indexes they use.

A mutant becomes a task only if, at its flags tier, every gate below passes
(cheap gates first, the grammar-resample gate last):

  compile             the stripped source compiles and defines the target
  too_short/too_long  MIN_INSNS <= instructions <= MAX_INSNS
  bytes_equal         it is not the unmutated host's function
  ud2_trap            it contains a `ud2` the unmutated host's function does not
  close_to_original   m(target, host) <= MAX_SIM_TO_ORIGINAL
  close_to_corpus     m(target, nearest corpus function or helper) < NN_THRESHOLD
  helper_*            every helper that survives in the object is not a corpus
                      function and, from MIN_INSNS up, is as far from the corpus
                      as the target must be
  corpus_data         no data object the target reaches shares a
                      DATA_WINDOW-byte run (with at least DATA_MIN_DISTINCT
                      distinct byte values) with any corpus data object
  header_*            the context header needs no data and changes no code
  allowlist:*         the secret source passes the checker's own allow-list
                      and compiles to the same bytes there
  resample_*          see resample.py
"""

from __future__ import annotations

import hashlib
from collections.abc import Iterable
from dataclasses import asdict, dataclass, field

from kober.taskgen.mutate import Mutant
from kober.taskgen.notices import bundle_sha256
from kober.taskgen.resample import ResampleGate
from kober.taskgen.strip import KEEP_NAMES, strip  # noqa: F401  (re-exported: gate.strip is the public name)
from kober.taskgen.toolchain import Image, Toolchain, defined_functions, similarity, undefined_symbols

MIN_INSNS = 12
MAX_INSNS = 1000
MAX_SIM_TO_ORIGINAL = 0.6
NN_THRESHOLD = 0.6
DATA_WINDOW = 16
DATA_MIN_DISTINCT = 8


class NearestNeighbours:
    """Nearest-corpus similarity over every function the corpus emits (unit functions and their helpers).

    Edit similarity obeys m <= min(len)/max(len), so functions whose length
    ratio is below the threshold can never reach it and are skipped exactly;
    every other function gets the exact score. The decision therefore equals
    an exhaustive search.
    """

    def __init__(self, images: dict[str, Image]):
        self.images = images
        self._exact = {_identity(img) for img in images.values()}

    def query(self, img: Image, must: Iterable[str] = (), threshold: float = NN_THRESHOLD) -> tuple[str | None, float]:
        n = img.n_insns
        ids = {k for k, other in self.images.items() if min(n, other.n_insns) / max(n, other.n_insns, 1) >= threshold}
        ids |= {k for k in must if k in self.images}
        return self._best(img, ids)

    def exhaustive(self, img: Image) -> tuple[str | None, float]:
        return self._best(img, self.images)

    def contains(self, img: Image) -> bool:
        """True if some corpus function matches `img` exactly (the checker's rule)."""
        return _identity(img) in self._exact

    def _best(self, img: Image, ids: Iterable[str]) -> tuple[str | None, float]:
        best: tuple[str | None, float] = (None, 0.0)
        for k in sorted(ids):
            s = similarity(img, self.images[k])
            if s > best[1]:
                best = (k, s)
        return best


def _identity(img: Image) -> tuple:
    fn = img.fn
    return fn.code, fn.relocs, fn.binding, fn.align


def data_windows(blob: bytes) -> set[bytes]:
    """Every DATA_WINDOW-byte run of a data object that is varied enough to identify it."""
    return {blob[i : i + DATA_WINDOW] for i in range(len(blob) - DATA_WINDOW + 1)
            if len(set(blob[i : i + DATA_WINDOW])) >= DATA_MIN_DISTINCT}


class CorpusData:
    """The identifying runs of every data object any corpus function reaches, at any tier."""

    def __init__(self, blobs: Iterable[bytes]):
        self.windows: set[bytes] = set()
        for b in blobs:
            self.windows |= data_windows(b)

    def hit(self, blob: bytes) -> bool:
        return not self.windows.isdisjoint(data_windows(blob))


@dataclass
class Task:
    """A Proving Ground task. Only `public()` is ever sent to a miner."""

    task_id: str
    symbol: str
    tier: str
    flags: list[str]
    toolchain_id: str
    checker_version: str
    object: bytes
    context_header: str
    n_insns: int
    helpers: list[str]
    notices: str
    secret: dict = field(repr=False)

    def public(self) -> dict:
        d = asdict(self)
        d.pop("secret")
        d["object"] = self.object.hex()
        return d


class Rejected(Exception):
    def __init__(self, reason: str, detail: str = "", evaluations: int = 0):
        super().__init__(reason)
        self.reason = reason
        self.detail = detail
        self.evaluations = evaluations  # grammar-resample candidates scored before the rejection


@dataclass
class GateContext:
    toolchain: Toolchain
    host_image: Image
    nn: NearestNeighbours
    data: CorpusData
    resample: ResampleGate | None


def issue(mutant: Mutant, tier: str, task_hash: str, g: GateContext, header_rng) -> Task:
    """Strip and gate a mutant at one tier. Raises Rejected with the failing gate's name."""
    tc = g.toolchain
    s = strip(mutant, task_hash)
    if s.header_needs_data:
        raise Rejected("header_needs_data")
    obj = tc.compile(s.source, tier, s.header())
    if obj is None:
        raise Rejected("compile")
    img = tc.image(obj, s.symbol)
    if img is None:
        raise Rejected("no_symbol")
    if img.n_insns < MIN_INSNS:
        raise Rejected("too_short", str(img.n_insns))
    if img.n_insns > MAX_INSNS:
        raise Rejected("too_long", str(img.n_insns))
    if img.same_as(g.host_image):
        raise Rejected("bytes_equal")
    if "ud2" in img.mnemonics and "ud2" not in g.host_image.mnemonics:
        raise Rejected("ud2_trap")  # the compiler proved undefined behaviour in the mutant and trapped on it
    sim_host = similarity(img, g.host_image)
    if sim_host > MAX_SIM_TO_ORIGINAL:
        raise Rejected("close_to_original", f"{sim_host:.3f}")
    nn_id, nn_sim = g.nn.query(img, must=[mutant.host, *mutant.donors])
    if nn_sim >= NN_THRESHOLD:
        raise Rejected("close_to_corpus", f"{nn_id} {nn_sim:.3f}")
    helpers = [f for f in defined_functions(obj) if f != s.symbol]
    helper_rows = []
    for h in helpers:
        himg = tc.image(obj, h)
        if himg is None:
            raise Rejected("helper_unreadable", h)
        if g.nn.contains(himg):
            raise Rejected("helper_in_corpus", h)
        hid, hsim = g.nn.query(himg) if himg.n_insns >= MIN_INSNS else (None, 0.0)
        if hsim >= NN_THRESHOLD:
            raise Rejected("helper_close_to_corpus", f"{h} {hid} {hsim:.3f}")
        helper_rows.append({"symbol": h, "n_insns": himg.n_insns, "nn_id": hid, "nn_sim": round(hsim, 4)})
    if any(g.data.hit(b) for b in img.data_blobs):
        raise Rejected("corpus_data")
    declared = {s.symbol, *helpers, *undefined_symbols(obj),
                *(n for n, (_, d) in s.protos.items() if getattr(d, "storage", None) == ["extern"])}
    header = s.header(declared, header_rng)
    checked, reason = tc.compile_checked(s.source, tier, header)
    if reason is not None:
        raise Rejected(f"allowlist:{reason}")
    if checked != obj:
        raise Rejected("header_changes_code")
    resample_stats = {}
    if g.resample is not None:
        verdict, resample_stats = g.resample.run(mutant, tier, task_hash, img)
        if verdict is not None:
            raise Rejected(verdict, str(resample_stats), resample_stats["evaluations"])
    task_id = hashlib.sha256(b"\0".join([s.symbol.encode(), tier.encode(), header.encode(), obj])).hexdigest()[:24]
    return Task(
        task_id=task_id,
        symbol=s.symbol,
        tier=tier,
        flags=tc.flags(tier),
        toolchain_id=tc.toolchain_id,
        checker_version=tc.version,
        object=obj,
        context_header=header,
        n_insns=img.n_insns,
        helpers=helpers,
        notices=f"corpus/NOTICES.txt sha256:{bundle_sha256()}",
        secret={
            "source": s.source,
            "host": mutant.host,
            "donors": mutant.donors,
            "ops": mutant.ops,
            "sim_to_host": round(sim_host, 4),
            "nn_id": nn_id,
            "nn_sim": round(nn_sim, 4),
            "helpers": helper_rows,
            "resample": resample_stats,
        },
    )
