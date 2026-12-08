"""Run the floor miner over a task directory and measure the floor F.

    uv run python -m kober.floor.run --tasks out/ungated --out out/floor-report.json --workers 4

Reads only the public files of each task (task.json, target.o, context.h). Batches are the task directory's
`groups.json` (written by `kober.floor.ungated`), else consecutive runs of 8 tasks in `index.json` order
(the gated samples carry no hotkey in their index). Then per task s (proposal 4.4), per batch B, and F as
defined in `kober.floor.scoring`.
"""

from __future__ import annotations

import argparse
import json
import multiprocessing
import platform
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from kober.checker import TOOLCHAIN_ID, checker_version
from kober.floor.budget import FLOOR_VERSION, Budget
from kober.floor.miner import FloorMiner
from kober.floor.scoring import batches, floor_estimate, task_row
from kober.floor.task import FloorTask
from kober.taskgen.toolchain import available_cpus

_MINER: FloorMiner | None = None


def groups_of(tasks: Path) -> tuple[dict[str, str], str]:
    """task id -> hotkey, and how the batches were formed."""
    gp = tasks / "groups.json"
    if gp.exists():
        return {tid: h for h, tids in json.loads(gp.read_text()).items() for tid in tids}, "groups.json"
    order = [t["task_id"] for t in json.loads((tasks / "index.json").read_text())["tasks"]]
    return {tid: f"batch-{i // 8}" for i, tid in enumerate(order)}, "index.json, consecutive runs of 8"


def _solve(task_dir: str) -> dict:
    t = FloorTask.from_dir(Path(task_dir))
    r = _MINER.solve(t)
    return {"task": t, "result": r}


def main() -> None:
    global _MINER
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tasks", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--workers", type=int, default=min(4, available_cpus()))
    ap.add_argument("--limit", type=int, help="only the first N tasks (smoke runs)")
    ap.add_argument("--seed", default=Budget.seed)
    ap.add_argument("--permute-evals", type=int, default=Budget.permute_evals)
    ap.add_argument("--stall-restart", type=int, default=Budget.stall_restart)
    ap.add_argument("--budget-seconds", type=float, help="optional wall-clock cap per task's climb (smoke runs; "
                    "not for a measurement of record, which is bounded by evaluations)")
    ap.add_argument("--decompiler", action="store_true", help="also run the external decompiler pass, if installed")
    args = ap.parse_args()
    budget = Budget(seed=args.seed, permute_evals=args.permute_evals, stall_restart=args.stall_restart,
                    decompiler=args.decompiler, max_seconds=args.budget_seconds)
    dirs = sorted(str(p) for p in args.tasks.iterdir() if (p / "task.json").exists())[: args.limit]
    hotkey_of, grouping = groups_of(args.tasks)
    _MINER = FloorMiner(budget)
    _MINER.warm({json.loads(Path(d, "task.json").read_text())["tier"] for d in dirs})  # before forking
    started = time.perf_counter()
    rows, results = [], []
    with ProcessPoolExecutor(args.workers, mp_context=multiprocessing.get_context("fork")) as pool:
        for out in pool.map(_solve, dirs):
            t, r = out["task"], out["result"]
            row = task_row(t.task_id, hotkey_of.get(t.task_id, "unknown"), t.tier, t.n_insns, r.exact, r.m,
                           r.reject_reason is not None)
            rows.append({**row, "stage": r.stage, "evals": r.evals, "seconds": r.seconds,
                         "reject_reason": r.reject_reason})
            results.append({"task_id": t.task_id, "source": r.source})
            print(json.dumps(rows[-1]), flush=True)
    bs = batches(rows)
    report = {
        "floor_miner": FLOOR_VERSION,
        "budget": budget.as_dict(),
        "model_pass": "not implemented",
        "decompiler_pass": "on" if budget.decompiler else "off",
        "toolchain_id": TOOLCHAIN_ID,
        "checker_version": checker_version(),
        "machine": {"arch": platform.machine(), "workers": args.workers, "usable_cpus": available_cpus()},
        "tasks_dir": str(args.tasks),
        "grouping": grouping,
        "tasks": len(rows),
        "exact": sum(r["exact"] for r in rows),
        "paid": sum(r["s"] > 0 for r in rows),
        "exact_by_stage": {s: sum(r["exact"] and r["stage"] == s for r in rows) for s in sorted({r["stage"] for r in rows})},
        "wall_seconds": round(time.perf_counter() - started, 1),
        "batches": bs,
        "floor": floor_estimate(bs),
        "rows": rows,
        "sources": results,
    }
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=1) + "\n")
    print(json.dumps({k: v for k, v in report.items() if k not in ("rows", "sources", "batches")}, indent=1))


if __name__ == "__main__":
    main()
