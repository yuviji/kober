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
import time
from collections import Counter, defaultdict
from pathlib import Path

from kober.taskgen.gate import NN_THRESHOLD, Task
from kober.taskgen.mutate import Rng, derive_seed
from kober.taskgen.pipeline import TIER_WEIGHTS, Generator, Stats, TaskGenError
from kober.taskgen.toolchain import TIERS, Image, edit_similarity

DEMO_SEED = b"kober-public-demo-seed-v1"
SHORTLIST = 32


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
    """How far issued tasks are from the corpus, and what the shortlist costs against an exhaustive search."""
    sim_host, nn_gate, nn_exact, mn_host = [], [], [], []
    ms_gate, ms_short, ms_exact = [], [], []
    value_misses = gate_flips = short_flips = 0
    for t in tasks:
        nn = gen.nn(t.tier)
        img = gen.toolchain.image(t.object, t.symbol)
        host = nn.images[t.secret["host"]]
        must = [t.secret["host"], *t.secret["donors"]]
        t0 = time.perf_counter()
        nn.query(img, must=must)
        t1 = time.perf_counter()
        short = nn.query(img, must=must, shortlist=SHORTLIST)[1]
        t2 = time.perf_counter()
        exact = nn.exhaustive(img)[1]
        t3 = time.perf_counter()
        ms_gate.append((t1 - t0) * 1000)
        ms_short.append((t2 - t1) * 1000)
        ms_exact.append((t3 - t2) * 1000)
        short_flips += short < NN_THRESHOLD <= exact
        sim_host.append(t.secret["sim_to_host"])
        nn_gate.append(t.secret["nn_sim"])
        nn_exact.append(exact)
        mn_host.append(edit_similarity(mnemonics(img), mnemonics(host)))
        value_misses += exact > t.secret["nn_sim"] + 1e-9
        gate_flips += exact >= NN_THRESHOLD
    return {
        "tasks_checked": len(tasks),
        "sim_to_host": summary(sim_host),
        "nn_sim_gate": summary(nn_gate),
        "nn_sim_exhaustive": summary(nn_exact),
        "mnemonic_only_sim_to_host": summary(mn_host),
        "gate_nn_below_exhaustive": value_misses,
        "gate_flips_vs_exhaustive": gate_flips,
        f"minhash_top{SHORTLIST}_flips_vs_exhaustive": short_flips,
        "ms_per_nn_query_gate": summary(ms_gate),
        f"ms_per_nn_query_minhash_top{SHORTLIST}": summary(ms_short),
        "ms_per_nn_query_exhaustive": summary(ms_exact),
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
