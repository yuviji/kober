"""Measure the task generator and write the public demo sample.

    uv run python -m kober.taskgen.measure --hotkeys 4 --emit corpus/sample-tasks --report /tmp/sample-report.json
    uv run python -m kober.taskgen.measure --first-hotkey 4 --hotkeys 16 --emit /tmp/kober-batch128 \
        --report /tmp/batch128-report.json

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
from kober.taskgen.toolchain import TIERS, mnemonic_similarity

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


def hotkey(i: int) -> str:
    return f"demo-hotkey-{i}"


def run(gen: Generator, first: int, hotkeys: int, tempo: int) -> tuple[list[Task], dict]:
    per_tier: dict[str, dict] = defaultdict(lambda: {"tasks": 0, "attempts": 0, "rejections": Counter(),
                                                     "seconds": [], "insns": [], "attempts_per_task": [],
                                                     "evaluations": []})
    tasks: list[Task] = []
    failures = 0
    for h in range(first, first + hotkeys):
        root = Rng(derive_seed(DEMO_SEED, hotkey(h), tempo))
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
            row["evaluations"].append(st.evaluations)
            if t is not None:
                used.add(t.secret["host"])
                tasks.append(t)
                row["tasks"] += 1
                row["seconds"].append(st.seconds)
                row["insns"].append(t.n_insns)
                row["attempts_per_task"].append(t.secret["attempts"])
            print(f"{hotkey(h)} task{i} {tier} {'FAILED' if t is None else t.task_id} "
                  f"attempts={st.attempts} evaluations={st.evaluations} {st.seconds:.1f}s", flush=True)
    report = {"seed": DEMO_SEED.decode(), "hotkeys": [hotkey(h) for h in range(first, first + hotkeys)],
              "tempo": tempo, "failed_tasks": failures, "tiers": {}}
    totals = Counter()
    for tier in TIERS:
        row = per_tier.get(tier)
        if not row:
            continue
        totals["tasks"] += row["tasks"]
        totals["attempts"] += row["attempts"]
        totals.update(row["rejections"])
        report["tiers"][tier] = {
            "tasks": row["tasks"],
            "attempts": row["attempts"],
            "acceptance_rate": round(row["tasks"] / row["attempts"], 4) if row["attempts"] else None,
            "rejections": dict(row["rejections"].most_common()),
            "seconds_per_task": summary(row["seconds"]),
            "resample_evaluations_per_task": summary(row["evaluations"]),
            "insns": summary(row["insns"]),
            "attempts_per_task": summary(row["attempts_per_task"]),
        }
    report["all"] = {
        "tasks": totals.pop("tasks", 0),
        "attempts": totals.pop("attempts", 0),
        "rejections": dict(totals.most_common()),
        "seconds_per_task": summary([s for r in per_tier.values() for s in r["seconds"]]),
        "resample_evaluations_per_task": summary([e for r in per_tier.values() for e in r["evaluations"]]),
    }
    report["all"]["acceptance_rate"] = round(report["all"]["tasks"] / max(1, report["all"]["attempts"]), 4)
    return tasks, report


def similarity_report(gen: Generator, tasks: list[Task]) -> dict:
    """How far issued tasks are from the corpus and from the best grammar resample."""
    sim_host, nn_gate, nn_exact, mn_host, helpers, header_lines = [], [], [], [], [], []
    rs_m, rs_mn, rs_un = [], [], []
    for t in tasks:
        nn = gen.nn(t.tier)
        img = gen.toolchain.image(t.object, t.symbol)
        host = gen.host_image(t.tier, t.secret["host"])
        sim_host.append(t.secret["sim_to_host"])
        nn_gate.append(t.secret["nn_sim"])
        nn_exact.append(nn.exhaustive(img)[1])
        mn_host.append(mnemonic_similarity(img, host))
        helpers.append(len(t.helpers))
        header_lines.append(t.context_header.count("\n"))
        rs = t.secret.get("resample") or {}
        if rs:
            rs_m.append(rs["best_m"])
            rs_mn.append(rs["best_mnemonic"])
            rs_un.append(rs["min_unaligned"])
    return {
        "tasks_checked": len(tasks),
        "sim_to_host": summary(sim_host),
        "nn_sim_gate": summary(nn_gate),
        "nn_sim_exhaustive": summary(nn_exact),
        "gate_flips_vs_exhaustive": sum(x >= NN_THRESHOLD for x in nn_exact),
        "mnemonic_only_sim_to_host": summary(mn_host),
        "resample_best_m": summary(rs_m),
        "resample_best_mnemonic": summary(rs_mn),
        "resample_min_unaligned": summary(rs_un),
        "surviving_helpers": summary(helpers),
        "context_header_lines": summary(header_lines),
    }


def emit(tasks: list[Task], out: Path, hotkeys: list[str], tempo: int) -> None:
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
        "hotkeys": hotkeys,
        "tempo": tempo,
        "tasks": index,
    }, indent=1) + "\n")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--first-hotkey", type=int, default=0)
    ap.add_argument("--hotkeys", type=int, default=4)
    ap.add_argument("--tempo", type=int, default=0)
    ap.add_argument("--workers", type=int)
    ap.add_argument("--report", type=Path)
    ap.add_argument("--emit", type=Path)
    args = ap.parse_args()
    gen = Generator(workers=args.workers)
    for tier in TIERS:
        gen.nn(tier)  # build corpus images and indexes first so task timings exclude the one-off work
    _ = gen.data
    started = time.perf_counter()
    tasks, report = run(gen, args.first_hotkey, args.hotkeys, args.tempo)
    report["wall_seconds"] = round(time.perf_counter() - started, 1)
    report["workers"] = gen.evaluator.workers if gen.evaluator else 1
    report["resample_gate"] = {k: getattr(gen.resample, k) for k in
                               ("draws", "starts", "rounds", "batch", "max_m", "max_mnemonic", "min_unaligned")}
    gen.close()
    if args.emit:
        emit(tasks, args.emit, report["hotkeys"], args.tempo)
    report["similarity"] = similarity_report(gen, tasks)
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=1) + "\n")
    print(json.dumps({k: v for k, v in report.items() if k != "tiers"}, indent=1))


if __name__ == "__main__":
    main()
