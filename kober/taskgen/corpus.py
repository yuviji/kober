"""Load the public corpus and its compiled images (disk-cached per checker version)."""

from __future__ import annotations

import hashlib
import json
import multiprocessing
import os
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass, field
from functools import cached_property
from pathlib import Path

from pycparser import c_ast

from kober.checker import FunctionImage, Reloc
from kober.taskgen import cfront
from kober.taskgen.toolchain import Image, Toolchain, defined_functions

CORPUS_DIR = Path(__file__).resolve().parents[2] / "corpus"
CACHE_SCHEMA = "images-v2"


@dataclass(frozen=True)
class Unit:
    id: str
    function: str
    path: Path
    n_insns: dict[str, int]

    @cached_property
    def text(self) -> str:
        return self.path.read_text()

    @cached_property
    def ast(self) -> c_ast.FileAST:
        return cfront.parse(self.text)

    @property
    def issuable(self) -> bool:
        """Units the checker's allow-list would reject (a `#pragma`) never become task material."""
        return "#pragma" not in self.text


@dataclass
class TierImages:
    """Every corpus unit compiled at one tier."""

    main: dict[str, Image]  # unit id -> its function
    helpers: dict[str, Image] = field(default_factory=dict)  # "unit id:symbol" -> every other function it emits
    data: dict[str, bytes] = field(default_factory=dict)  # content digest -> every data object those reach


class Corpus:
    def __init__(self, root: Path = CORPUS_DIR):
        self.root = root
        raw = (root / "index.json").read_bytes()
        self.digest = hashlib.sha256(raw).hexdigest()
        self.units = [
            Unit(u["id"], u["function"], root / u["unit"], u["n_insns"]) for u in json.loads(raw)["units"]
        ]
        self.by_id = {u.id: u for u in self.units}
        self._images: dict[str, TierImages] = {}

    def images(self, tier: str, toolchain: Toolchain) -> TierImages:
        """Every unit compiled at `tier` (disk-cached by corpus digest and checker version)."""
        if tier in self._images:
            return self._images[tier]
        key = hashlib.sha256(f"{CACHE_SCHEMA}\0{self.digest}\0{toolchain.version}".encode()).hexdigest()[:16]
        cache = _cache_dir() / f"corpus-{key}-{tier}.json"
        if cache.exists():
            imgs = _load(json.loads(cache.read_text()))
        else:
            jobs = [(u.id, u.path, u.function, tier) for u in self.units]
            ctx = multiprocessing.get_context("fork")
            with ProcessPoolExecutor(os.cpu_count() or 4, mp_context=ctx) as pool:
                rows = list(pool.map(_build_unit, jobs, chunksize=8))
            failed = sorted(uid for uid, main, _, _ in rows if main is None)
            if failed:  # a partial index would make gate decisions depend on this machine's luck
                raise RuntimeError(f"{len(failed)} corpus units did not compile at {tier}: {failed[:5]}")
            imgs = TierImages({})
            for uid, main, helpers, data in rows:
                imgs.main[uid] = main
                imgs.helpers.update({f"{uid}:{name}": img for name, img in helpers.items()})
                imgs.data.update(data)
            cache.parent.mkdir(parents=True, exist_ok=True)
            tmp = cache.with_suffix(".tmp")
            tmp.write_text(json.dumps(_dump(imgs)))
            tmp.replace(cache)
        self._images[tier] = imgs
        return imgs


def _build_unit(job: tuple[str, Path, str, str]):
    uid, path, function, tier = job
    tc = Toolchain()
    obj = None
    for _ in range(3):  # a compile can hit the sandbox's wall-clock limit on a loaded machine
        obj = tc.compile(path.read_text(), tier)
        if obj is not None:
            break
    if obj is None:
        return uid, None, {}, {}
    main = tc.image(obj, function)
    helpers: dict[str, Image] = {}
    data: dict[str, bytes] = dict(main.fn.data) if main else {}
    for name in defined_functions(obj):
        if name == function:
            continue
        img = tc.image(obj, name)
        if img is not None:
            helpers[name] = img
            data.update(img.fn.data)
    return uid, main, helpers, data


def _dump_image(img: Image) -> dict:
    fn = img.fn
    return {
        "symbol": fn.symbol, "binding": fn.binding, "align": fn.align, "code": fn.code.hex(),
        "relocs": [[r.offset, r.type, r.target, r.addend] for r in fn.relocs],
        "instructions": [list(i) for i in fn.instructions], "tokens": list(img.tokens),
    }


def _load_image(d: dict) -> Image:
    fn = FunctionImage(
        symbol=d["symbol"], binding=d["binding"], align=d["align"], code=bytes.fromhex(d["code"]),
        relocs=tuple(Reloc(*r) for r in d["relocs"]), instructions=tuple(tuple(i) for i in d["instructions"]),
    )
    return Image(fn, tuple(d["tokens"]))


def _dump(imgs: TierImages) -> dict:
    return {
        "main": {k: _dump_image(v) for k, v in sorted(imgs.main.items())},
        "helpers": {k: _dump_image(v) for k, v in sorted(imgs.helpers.items())},
        "data": {k: v.hex() for k, v in sorted(imgs.data.items())},
    }


def _load(d: dict) -> TierImages:
    return TierImages(
        {k: _load_image(v) for k, v in d["main"].items()},
        {k: _load_image(v) for k, v in d["helpers"].items()},
        {k: bytes.fromhex(v) for k, v in d["data"].items()},
    )


def _cache_dir() -> Path:
    base = os.environ.get("XDG_CACHE_HOME") or str(Path.home() / ".cache")
    return Path(base) / "kober" / "taskgen"
