"""Surviving-helper check, ported from the critic's review script (`helpers.py`).

For every helper function that survives in a task's object, it asks whether
the checker would call it an exact match for any function the unmutated host
or donor units compile to at the same tier (a helper the miner could paste
from the corpus).

    uv run python -m kober.taskgen.attacks.helpers --tasks corpus/sample-tasks
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path

from kober.taskgen.corpus import Corpus
from kober.taskgen.toolchain import Toolchain, defined_functions


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tasks", type=Path, required=True)
    ap.add_argument("--out", type=Path)
    args = ap.parse_args()
    corpus, tc = Corpus(), Toolchain()
    total = identical = 0
    hits = []
    for td in sorted(p for p in args.tasks.iterdir() if (p / "task.json").exists()):
        pub = json.loads((td / "task.json").read_text())
        sec = json.loads((td / "secret.json").read_text())
        obj = (td / "target.o").read_bytes()
        helpers = [f for f in defined_functions(obj) if f != pub["symbol"]]
        if not helpers:
            continue
        ref = []
        for uid in [sec["host"], *sec["donors"]]:
            o = tc.compile(corpus.by_id[uid].text, pub["tier"])
            ref += [img for f in defined_functions(o) if (img := tc.image(o, f))]
        for h in helpers:
            img = tc.image(obj, h)
            total += 1
            if any(img.same_as(r) for r in ref):
                identical += 1
                hits.append({"task": td.name, "helper": h, "n_insns": img.n_insns})
    summary = {"surviving_helpers": total, "identical_to_unmutated_corpus_function": identical, "hits": hits}
    print(json.dumps(summary, indent=1))
    if args.out:
        args.out.write_text(json.dumps(summary, indent=1) + "\n")


if __name__ == "__main__":
    main()
