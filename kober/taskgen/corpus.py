"""Load the public corpus and its compiled images (cached per toolchain)."""

from __future__ import annotations

import hashlib
import json
import os
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from functools import cached_property
from pathlib import Path

from pycparser import c_ast

from kober.taskgen import cfront
from kober.taskgen.toolchain import Image, Toolchain

CORPUS_DIR = Path(__file__).resolve().parents[2] / "corpus"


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


class Corpus:
    def __init__(self, root: Path = CORPUS_DIR):
        self.root = root
        raw = (root / "index.json").read_bytes()
        self.digest = hashlib.sha256(raw).hexdigest()
        self.units = [
            Unit(u["id"], u["function"], root / u["unit"], u["n_insns"]) for u in json.loads(raw)["units"]
        ]
        self.by_id = {u.id: u for u in self.units}
        self._images: dict[str, dict[str, Image]] = {}

    def images(self, tier: str, toolchain: Toolchain, cache_key: str = "temporary-gcc13") -> dict[str, Image]:
        """Every unit compiled at `tier`, keyed by unit id (disk-cached by corpus digest + toolchain)."""
        if tier in self._images:
            return self._images[tier]
        cache = _cache_dir() / f"corpus-{self.digest[:16]}-{cache_key}-{tier}.json"
        if cache.exists():
            data = json.loads(cache.read_text())
            imgs = {k: Image(bytes.fromhex(v["code"]), tuple(v["insns"])) for k, v in data.items()}
        else:
            def build(u: Unit) -> tuple[str, Image | None]:
                obj = toolchain.compile(u.text, tier)
                return u.id, (toolchain.image(obj, u.function) if obj else None)

            with ThreadPoolExecutor(os.cpu_count() or 4) as pool:
                imgs = {k: v for k, v in pool.map(build, self.units) if v is not None}
            cache.parent.mkdir(parents=True, exist_ok=True)
            tmp = cache.with_suffix(".tmp")
            tmp.write_text(json.dumps({k: {"code": v.code.hex(), "insns": list(v.insns)} for k, v in imgs.items()}))
            tmp.replace(cache)
        self._images[tier] = imgs
        return imgs


def _cache_dir() -> Path:
    base = os.environ.get("XDG_CACHE_HOME") or str(Path.home() / ".cache")
    return Path(base) / "kober" / "taskgen"

