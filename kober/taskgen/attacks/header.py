"""Header-only retrieval attacker.

It ranks corpus units by IDF-weighted containment of their own normalised,
stripped header items in a task's context.h, without looking at the object.
Ties count against the attacker (a pessimistic rank). Each corpus unit's items
come from the same strip step the generator uses, unmutated.

    uv run python -m kober.taskgen.attacks.header --tasks corpus/sample-tasks --out /tmp/header.json
"""

from __future__ import annotations

import argparse
import collections
import json
import math
import re
from pathlib import Path

from kober.taskgen import cfront
from kober.taskgen.corpus import Corpus
from kober.taskgen.gate import strip
from kober.taskgen.mutate import Mutant

NORM = re.compile(r"\b(fn_[0-9a-f]{10}(_\d+)?|d_[0-9a-f]{10}_\d+|t\d+|s\d+|f\d+|E\d+|v\d+|L\d+)\b")
GENERIC = ("typedef unsigned", "typedef int", "typedef long", "typedef signed", "typedef short", "typedef float",
           "typedef double", "typedef char")


def items_of(header: str) -> set[str]:
    out = set()
    for e in cfront.parse(header).ext:
        txt = NORM.sub("_", cfront.generate([e])).strip()
        if not txt.startswith(GENERIC):  # generic libc integer typedefs carry no signal
            out.add(txt)
    return out


def unit_items(corpus: Corpus) -> dict[str, set[str]]:
    out = {}
    for u in corpus.units:
        s = strip(Mutant(u.ast, u.function, u.id, []), "0000000000")
        out[u.id] = items_of(s.header(set(s.protos)))
    return out


def idf_of(units: dict[str, set[str]]) -> dict[str, float]:
    df = collections.Counter(i for s in units.values() for i in s)
    return {i: math.log(len(units) / c) for i, c in df.items()}


def ranking(units: dict[str, set[str]], idf: dict[str, float], items: set[str]) -> list[str]:
    """Corpus unit ids, best header match first (ties broken by id, which is the attacker's luck)."""
    scores = []
    for uid, s in units.items():
        tot = math.fsum(idf[i] for i in s)  # fsum: exact, so set iteration order cannot change a tie
        if tot > 0:
            hit = math.fsum(idf[i] for i in s & items)
            scores.append((-hit / tot, -hit, uid))
    return [uid for _, _, uid in sorted(scores)]


class HeaderIndex:
    """IDF-weighted containment ranking of corpus units against a task's context header."""

    def __init__(self, corpus: Corpus):
        self.units = unit_items(corpus)
        self.idf = idf_of(self.units)

    def scores(self, header: str) -> list[tuple[float, float, str]]:
        """(containment, hit weight, unit id) for every unit with a header; rank by sorting descending."""
        items = items_of(header)
        out = []
        for uid, s in self.units.items():
            tot = math.fsum(self.idf[i] for i in s)  # fsum: exact, so set iteration order cannot change a tie
            if tot > 0:
                hit = math.fsum(self.idf[i] for i in s & items)
                out.append((hit / tot, hit, uid))
        return out


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tasks", type=Path, required=True)
    ap.add_argument("--out", type=Path)
    args = ap.parse_args()
    corpus = Corpus()
    index = HeaderIndex(corpus)
    rows = []
    for td in sorted(p for p in args.tasks.iterdir() if (p / "task.json").exists()):
        sec = json.loads((td / "secret.json").read_text())
        pub = json.loads((td / "task.json").read_text())
        items = items_of((td / "context.h").read_text())
        scores = index.scores((td / "context.h").read_text())
        key = {uid: (a, b) for a, b, uid in scores}

        def rank(uid: str, key=key, scores=scores) -> int | None:
            if uid not in key:
                return None
            return sum(1 for x, y, _ in scores if (x, y) >= key[uid])

        host_rank = rank(sec["host"])
        donor_ranks = [rank(d) for d in sec["donors"]]
        rows.append({"task": td.name, "tier": pub["tier"], "host": sec["host"], "host_rank": host_rank,
                     "donor_ranks": donor_ranks, "header_items": len(items)})
        print(json.dumps(rows[-1]), flush=True)
    hr = [r["host_rank"] for r in rows]
    summary = {
        "tasks": len(rows),
        "host_rank_1": sum(r == 1 for r in hr),
        "host_top_3": sum(1 for r in hr if r and r <= 3),
        "host_top_10": sum(1 for r in hr if r and r <= 10),
        "host_unranked": sum(r is None for r in hr),
        "host_and_every_donor_top_10": sum(all(x and x <= 10 for x in [r["host_rank"], *r["donor_ranks"]])
                                           for r in rows),
        "host_rank_median": sorted(x if x else 10**6 for x in hr)[len(hr) // 2] if hr else None,
        "rows": rows,
    }
    print(json.dumps({k: v for k, v in summary.items() if k != "rows"}, indent=1))
    if args.out:
        args.out.write_text(json.dumps(summary, indent=1) + "\n")


if __name__ == "__main__":
    main()
