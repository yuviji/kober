"""The third-party notices bundle every miner package ships.

Task objects are built from MIT, BSD-2-Clause, BSD-3-Clause, ISC, SunPro, Zlib
and public-domain sources, and the BSD licences require their notices to travel
with binary redistributions. Every task points at the same bundle: the licence
text of each corpus project and the verbatim notice of every contributing file.
It is deliberately global; a per-task attribution list would name the task's host.

    uv run python -m kober.taskgen.notices > corpus/NOTICES.txt
"""

from __future__ import annotations

import hashlib
from pathlib import Path

from kober.taskgen.corpus import CORPUS_DIR

BUNDLE = CORPUS_DIR / "NOTICES.txt"


def bundle(corpus: Path = CORPUS_DIR) -> str:
    parts = [
        "Third-party notices for the Kober corpus and every Proving Ground task built from it.\n\n"
        "ALTERED SOURCE: every unit in corpus/units and every task built from one is an altered extract of the\n"
        "projects named below, not the original software. Each unit was preprocessed, regenerated as plain C\n"
        "without comments, and reduced to one function and what it references by kober/taskgen/corpus_build.py.\n"
        "Tasks are further mutated and renamed by kober/taskgen. The notices and licences below apply to the\n"
        "original sources and are reproduced as their terms require.\n"
    ]
    for kind in ("licenses", "notices"):
        for f in sorted((corpus / kind).glob("*.txt")):
            parts.append(f"\n===== {kind}/{f.name} =====\n\n{f.read_text()}")
    return "".join(parts)


def bundle_sha256() -> str:
    return hashlib.sha256(BUNDLE.read_bytes()).hexdigest()


if __name__ == "__main__":
    print(bundle(), end="")
