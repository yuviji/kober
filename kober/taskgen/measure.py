"""Measure the task generator and write the public demo sample.

    uv run --no-project --with pycparser==3.12 --with rapidfuzz==3.14.7 \
        python -m kober.taskgen.measure --hotkeys 16 --tempos 2 --report docs/taskgen-measurements.json
    uv run --no-project --with pycparser==3.12 --with rapidfuzz==3.14.7 \
        python -m kober.taskgen.measure --hotkeys 4 --tempos 1 --emit corpus/sample-tasks

The seed below is public on purpose: it is for reproducible measurements and the
committed sample only, never a validator secret.
"""

from __future__ import annotations

import argparse
import json
import statistics
from collections import Counter, defaultdict
from pathlib import Path

from kober.taskgen.gate import Task
from kober.taskgen.mutate import Rng, derive_seed
from kober.taskgen.pipeline import TIER_WEIGHTS, Generator, Stats, TaskGenError
from kober.taskgen.toolchain import TIERS, Image, edit_similarity

DEMO_SEED = b"kober-public-demo-seed-v1"


def pct(xs: list[float], q: float) -> float:
    xs = sorted(xs)
    return xs[min(len(xs) - 1, int(q * len(xs)))]


def summary(xs: list[float]) -> dict:
    if not xs:
        return {}
    return {
        "n": len(xs),
        "min": round(min(xs), 4),
        "p10": round(pct(xs, 0.1), 4),
        "median": round(statistics.median(xs), 4),
        "p90": round(pct(xs, 0.9), 4),
        "max": round(max(xs), 4),
    }


def mnemonics(img: Image) -> tuple[str, ...]:
    return tuple(i.split(" ", 1)[0] for i in img.insns)


def run(gen: Generator, hotkeys: int, tempos: int) -> tuple[list[Task], dict]:
    per_tier: dict[str, dict] = defaultdict(lambda: {"tasks": 0, "attempts": 0, "rejections": Counter(),
                                                     "seconds": [], "insns": [], "attempts_per_task": []})
    tasks: list[Task] = []
    failures = 0
    for e in range(tempos):
        for h in range(hotkeys):
            root = Rng(derive_seed(DEMO_SEED, f"demo-hotkey-{h}", e))
            used: set[str] = set()
            for i in range(8):
                trng = root.child(f"task{i}")
                tier = trng.child("tier").weighted(TIER_WEIGHTS)
                st = Stats()
                try:
                    t = gen.task(trng, used, st)
                except TaskGenError:
                    failures += 1
                    t = None
                row = per_tier[tier]
                row["attempts"] += st.attempts
                row["rejections"].update(st.rejections)
                if t is not None:
                    used.add(t.secret["host"])
                    tasks.append(t)
                    row["tasks"] += 1
                    row["seconds"].append(st.seconds)
                    row["insns"].append(t.n_insns)
                    row["attempts_per_task"].append(t.secret["attempts"])
    report = {"seed": DEMO_SEED.decode(), "hotkeys": hotkeys, "tempos": tempos, "failed_tasks": failures,
              "tiers": {}}
    for tier in TIERS:
        row = per_tier.get(tier)
        if not row:
            continue
        report["tiers"][tier] = {
            "tasks": row["tasks"],
            "attempts": row["attempts"],
            "acceptance_rate": round(row["tasks"] / row["attempts"], 4) if row["attempts"] else None,
            "rejections": dict(row["rejections"].most_common()),
            "seconds_per_task": summary(row["seconds"]),
            "insns": summary(row["insns"]),
            "attempts_per_task": summary(row["attempts_per_task"]),
        }
    return tasks, report


def similarity_report(gen: Generator, tasks: list[Task]) -> dict:
    """How far issued tasks are from the corpus, and whether the shortlist ever misses the true NN."""
    sim_host, nn_sim, mn_host = [], [], []
    misses = 0
    for t in tasks:
        nn = gen.nn(t.tier)
        img = gen.toolchain.image(t.object, t.symbol)
        host = nn.images[t.secret["host"]]
        sim_host.append(t.secret["sim_to_host"])
        nn_sim.append(t.secret["nn_sim"])
        mn_host.append(edit_similarity(mnemonics(img), mnemonics(host)))
        if nn.exhaustive(img)[1] > t.secret["nn_sim"] + 1e-9:
            misses += 1
    return {
        "sim_to_host": summary(sim_host),
        "nn_sim": summary(nn_sim),
        "mnemonic_only_sim_to_host": summary(mn_host),
        "shortlist_misses_vs_exhaustive": misses,
        "tasks_checked": len(tasks),
    }


def corpus_baseline(gen: Generator, tier: str = "O2", sample: int = 200) -> dict:
    """Nearest *other* corpus function for a fixed sample of corpus functions: how close real code already is."""
    nn = gen.nn(tier)
    ids = sorted(nn.images)
    rng = Rng(b"corpus-baseline")
    picked = sorted({ids[rng.below(len(ids))] for _ in range(sample)})
    sims = []
    for k in picked:
        img = nn.images[k]
        best = max(gen.toolchain.similarity(img, nn.images[o]) for o in ids if o != k)
        sims.append(best)
    return {"tier": tier, "nn_sim_to_other_corpus_fn": summary(sims),
            "share_at_or_above_0.6": round(sum(s >= 0.6 for s in sims) / len(sims), 4)}


def emit(tasks: list[Task], out: Path) -> None:
    out.mkdir(parents=True, exist_ok=True)
    index = []
    for t in tasks:
        d = out / t.task_id
        d.mkdir(exist_ok=True)
        (d / "target.o").write_bytes(t.object)
        (d / "context.h").write_text(t.context_header)
        (d / "secret.c").write_text(t.secret["source"])
        public = t.public()
        public.pop("object")
        public.pop("context_header")
        public["object_file"] = "target.o"
        public["context_header_file"] = "context.h"
        (d / "task.json").write_text(json.dumps(public, indent=1) + "\n")
        secret = {k: v for k, v in t.secret.items() if k != "source"}
        secret["source_file"] = "secret.c"
        (d / "secret.json").write_text(json.dumps(secret, indent=1) + "\n")
        index.append({"task_id": t.task_id, "tier": t.tier, "n_insns": t.n_insns, "symbol": t.symbol,
                      "host": t.secret["host"], "donors": t.secret["donors"]})
    (out / "index.json").write_text(json.dumps({
        "seed": DEMO_SEED.decode(),
        "note": "public demo seed; every task here has its secret source alongside on purpose",
        "hotkeys": sorted({f"demo-hotkey-{i}" for i in range(len(tasks) // 8)}),
        "tempo": 0,
        "tasks": index,
    }, indent=1) + "\n")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--hotkeys", type=int, default=4)
    ap.add_argument("--tempos", type=int, default=1)
    ap.add_argument("--report", type=Path)
    ap.add_argument("--emit", type=Path)
    args = ap.parse_args()
    gen = Generator()
    for tier in TIERS:
        gen.nn(tier)  # build corpus images first so task timings exclude the one-off corpus compile
    tasks, report = run(gen, args.hotkeys, args.tempos)
    if args.emit:
        emit(tasks, args.emit)
    if args.report:
        report["similarity"] = similarity_report(gen, tasks)
        report["corpus_baseline"] = corpus_baseline(gen)
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=1) + "\n")
    print(json.dumps(report, indent=1))


if __name__ == "__main__":
    main()
