"""Benchmark a floor-family miner over a task directory: exact, paid, m and B, with the subnet's own scoring.

    PYTHONHASHSEED=0 uv run python -m kober.floor.bench --miner floor --tasks corpus/sample-tasks --out out/bench-floor.json
    PYTHONHASHSEED=0 uv run python -m kober.floor.bench --miner local --tasks corpus/sample-tasks --out out/bench-local.json

`--miner floor` is the published reference miner with its published `Budget()` (the miner that sets F) and
`--miner local` is `kober.floor.local.LocalMiner`. Both read only the public task files. Unlike
`kober.floor.run` this is a comparison tool: it never labels a figure F and has no resume. The report holds
per-task rows and a summary, not the submitted sources.
"""

from __future__ import annotations

import argparse
import json
import multiprocessing
import statistics
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from kober.floor import run
from kober.floor.task import FloorTask
from kober.floor.budget import Budget
from kober.floor.local import LOCAL_BUDGET, LocalMiner
from kober.floor.miner import FloorMiner
from kober.floor.scoring import batches
from kober.taskgen.corpus import CORPUS_DIR, Corpus
from kober.taskgen.toolchain import available_cpus, similarity

MINERS = {"floor": (FloorMiner, Budget()), "local": (LocalMiner, LOCAL_BUDGET)}


def _initialise(name: str, tiers: tuple[str, ...], corpus: Path) -> None:
    cls, budget = MINERS[name]
    run._MINER = cls(budget, Corpus(corpus))
    run._MINER.warm(set(tiers))


def _solve(task_dir: str) -> dict:
    """`run._solve` plus `true_m`: the exact edit similarity of the submitted source to the target.

    The checker's m is an upper bound (the length bound) when instruction counts differ by more than 10%, and
    below 0.9 it earns nothing, so it says little about how close a source is; `true_m` does. Both agree
    wherever m can pay.
    """
    out = run._solve(task_dir)
    if "result" in out:
        miner = run._MINER
        t = FloorTask.from_dir(Path(task_dir))
        obj = miner.tc.compile(out["result"]["source"], t.tier) if out["result"]["source"] else None
        img, target = (miner.tc.image(obj, t.symbol) if obj else None), miner.tc.image(t.object, t.symbol)
        out["result"]["true_m"] = round(similarity(img, target), 6) if img is not None and target is not None else 0.0
    return out


def summarise(rows: list[dict], wall: float) -> dict:
    ms = [r["m"] for r in rows]
    tm = [r["true_m"] for r in rows]
    bs = batches(rows)
    return {
        "tasks": len(rows), "exact": sum(r["exact"] for r in rows), "paid": sum(r["s"] > 0 for r in rows),
        "m_ge_0.9": sum(m >= 0.9 for m in ms), "m_ge_0.6": sum(m >= 0.6 for m in ms),
        "m_mean": round(statistics.fmean(ms), 4), "m_median": round(statistics.median(ms), 4),
        "m_max": round(max(ms), 4),
        "true_m_mean": round(statistics.fmean(tm), 4), "true_m_median": round(statistics.median(tm), 4),
        "true_m_max": round(max(tm), 4), "true_m_ge_0.6": sum(m >= 0.6 for m in tm), "B_per_batch": [round(b["B"], 6) for b in bs],
        "B_mean": round(statistics.fmean(b["B"] for b in bs), 6), "wall_seconds": round(wall, 1),
        "task_seconds_mean": round(statistics.fmean(r["seconds"] for r in rows), 1),
        "errors": sum(r["error"] is not None for r in rows),
    }


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--miner", choices=sorted(MINERS), required=True)
    ap.add_argument("--tasks", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--corpus", type=Path, default=CORPUS_DIR)
    ap.add_argument("--workers", type=int, default=min(4, available_cpus()))
    ap.add_argument("--limit", type=int)
    args = ap.parse_args()
    dirs = sorted(str(p) for p in args.tasks.iterdir() if (p / "task.json").exists())[: args.limit]
    hotkey_of, grouping = run.groups_of(args.tasks)
    cls, budget = MINERS[args.miner]
    tiers = tuple(sorted({json.loads(Path(d, "task.json").read_text())["tier"] for d in dirs}))
    cls(budget, Corpus(args.corpus)).warm(set(tiers))  # writes the corpus image cache the workers load
    started = time.perf_counter()
    rows = []
    with ProcessPoolExecutor(args.workers, mp_context=multiprocessing.get_context("spawn"),
                             initializer=_initialise, initargs=(args.miner, tiers, args.corpus)) as pool:
        for out in pool.map(_solve, dirs):
            row, _source = run._row(out, hotkey_of)
            row["true_m"] = out.get("result", {}).get("true_m", 0.0)
            rows.append(row)
            print(json.dumps({k: row[k] for k in ("task_id", "tier", "n_insns", "m", "true_m", "exact", "stage", "seconds")}),
                  flush=True)
    summary = summarise(rows, time.perf_counter() - started)
    report = {"miner": args.miner, "budget": budget.as_dict(), "tasks_dir": str(args.tasks), "grouping": grouping,
              "summary": summary, "rows": rows}
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=1) + "\n")
    print(json.dumps({"miner": args.miner, **summary}, indent=1))


if __name__ == "__main__":
    main()
