"""Stage a: nearest-corpus retrieval.

Two rankings over the public corpus, both computed from what a miner receives:

- header: the header attack's IDF-weighted containment of each unit's stripped header items in `context.h`
  (`kober.taskgen.attacks.header.HeaderIndex`);
- image: the checker's instruction-token similarity between the target function and each corpus unit's
  function compiled at the task's tier (the corpus image cache).

The best `header_k` and `image_k` units, deduplicated, are the candidates.
"""

from __future__ import annotations

import re
from dataclasses import dataclass

from kober.floor.budget import Budget
from kober.floor.task import FloorTask
from kober.taskgen.attacks.header import HeaderIndex
from kober.taskgen.corpus import Corpus
from kober.taskgen.toolchain import Image, Toolchain, similarity, undefined_symbols


@dataclass(frozen=True)
class Candidate:
    unit_id: str
    via: str  # "header" or "image"
    rank: int  # 1-based within that ranking


def rename_function(text: str, old: str, new: str) -> str:
    return re.sub(rf"\b{re.escape(old)}\b", new, text)


def align_externs(source: str, cand_obj: bytes, cand_img: Image, target: Image) -> str:
    """Rename the candidate's external symbols to the ones the target calls, pairing relocations in order.

    Only done when both functions have the same number of relocations; a name that would map to two
    different target names is left alone.
    """
    a, b = cand_img.fn.relocs, target.fn.relocs
    if len(a) != len(b):
        return source
    external = set(undefined_symbols(cand_obj))
    pairs: dict[str, set[str]] = {}
    for x, y in zip(a, b, strict=True):
        if x.target != y.target and x.target in external and _plain(y.target):
            pairs.setdefault(x.target, set()).add(y.target)
    for old, new in sorted(pairs.items()):
        if len(new) == 1:
            source = rename_function(source, old, next(iter(new)))
    return source


def _plain(name: str) -> bool:
    return bool(re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", name))


class Retriever:
    def __init__(self, corpus: Corpus, tc: Toolchain):
        self.corpus, self.tc = corpus, tc
        self._header: HeaderIndex | None = None

    def warm(self, tiers) -> None:
        """Build the indexes now, so forked workers share them."""
        _ = self.header
        for t in tiers:
            self.corpus.images(t, self.tc)

    @property
    def header(self) -> HeaderIndex:
        if self._header is None:
            self._header = HeaderIndex(self.corpus)
        return self._header

    def candidates(self, task: FloorTask, target: Image, budget: Budget) -> list[Candidate]:
        out: list[Candidate] = []
        seen: set[str] = set()

        def take(ranking: list[str], via: str, k: int) -> None:
            """The first k units of a ranking that an earlier ranking has not already given."""
            got = 0
            for rank, uid in enumerate(ranking, 1):
                if got == k:
                    break
                if uid not in seen:
                    seen.add(uid)
                    out.append(Candidate(uid, via, rank))
                    got += 1

        hs = sorted(self.header.scores(task.context_header), key=lambda t: (-t[0], -t[1], t[2]))
        take([uid for _, _, uid in hs], "header", budget.header_k)
        main = self.corpus.images(task.tier, self.tc).main
        ims = sorted(((similarity(target, img), uid) for uid, img in main.items()), key=lambda t: (-t[0], t[1]))
        take([uid for _, uid in ims], "image", budget.image_k)
        return out
