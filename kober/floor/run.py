"""Run the floor miner over a task directory and report the floor.

    PYTHONHASHSEED=0 uv run python -m kober.floor.run --tasks out/ungated --out out/floor-report.json --workers 6

Reads only the public files of each task (task.json, target.o, context.h); task ids come from the
directory's `groups.json` (written by `kober.floor.ungated`) or `index.json`. Batches are `groups.json`'s
hotkeys, else consecutive runs of 8 tasks in `index.json` order. Per task s (proposal 4.4), per batch B,
then the floor statistics of `kober.floor.scoring`.

What the figure is called depends on what was run. The report's `of_record` is true, and the floor is named
`F`, only for the default `Budget()` on the ungated distribution (`distribution.json` from
`kober.floor.ungated`), with no task limit, no wall-clock cap, no error row, no unjudged row and no
sandbox-limited compile. Any other run reports `floor_score` for the distribution it measured. Rows are
appended to `<out>.<tag>.rows.jsonl` as tasks finish (the tag hashes the budget, checker version, floor version and git commit), so an interrupted run of the same code and budget resumes, and the report is always
written.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import multiprocessing
import os
import platform
import subprocess
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from kober.checker import TOOLCHAIN_ID, checker_version
from kober.floor.budget import FLOOR_VERSION, Budget
from kober.floor.miner import FloorMiner
from kober.floor.scoring import batches, floor_estimate, task_row
from kober.floor.task import FloorTask
from kober.taskgen.corpus import CORPUS_DIR, Corpus
from kober.taskgen.toolchain import available_cpus

_MINER: FloorMiner | None = None
RECORD_BUDGET = Budget()


def groups_of(tasks: Path) -> tuple[dict[str, str], str]:
    """task id -> hotkey, and how the batches were formed. Reads task ids only, from groups.json or index.json."""
    gp = tasks / "groups.json"
    if gp.exists():
        return {tid: h for h, tids in json.loads(gp.read_text()).items() for tid in tids}, "groups.json"
    order = [t["task_id"] for t in json.loads((tasks / "index.json").read_text())["tasks"]]
    return {tid: f"batch-{i // 8}" for i, tid in enumerate(order)}, "index.json, consecutive runs of 8"


def distribution_of(tasks: Path) -> tuple[str, dict]:
    """("ungated", marker) for a `kober.floor.ungated` directory, ("gated", {}) for one `kober.taskgen.measure`
    wrote (an index.json and no marker), else ("unknown", {})."""
    mp = tasks / "distribution.json"
    if mp.exists():
        m = json.loads(mp.read_text())
        return m["distribution"], m
    return ("gated" if (tasks / "index.json").exists() else "unknown"), {}


MIN_BATCHES = 25  # the proposal's 200-task sample


def of_record(distribution: str, budget: Budget, limited: bool, errors: int, unjudged: int, limits: int,
              batches_: int = MIN_BATCHES) -> bool:
    """`unjudged` counts rows still unjudged after the retries; a host fault a retry recovered does not count."""
    return (distribution == "ungated" and budget == RECORD_BUDGET and not limited and batches_ >= MIN_BATCHES
            and errors == 0 and unjudged == 0 and limits == 0)


def rows_tag(budget: Budget) -> str:
    """Names the rows file: a resume reuses rows only from the same budget, checker, floor version and commit."""
    key = [budget.as_dict(), checker_version(), FLOOR_VERSION, _git("rev-parse", "HEAD")]
    return hashlib.sha256(json.dumps(key, sort_keys=True).encode()).hexdigest()[:10]


def _initialise(budget: Budget, tiers: tuple[str, ...], corpus: Path) -> None:
    """Worker start (spawn): build this process's miner. The parent has already written the corpus image cache."""
    global _MINER
    _MINER = FloorMiner(budget, Corpus(corpus))
    _MINER.warm(set(tiers))


def needs_redo(rec: dict) -> bool:
    """A resumed run keeps finished rows and redoes error, unjudged and sandbox-limited ones."""
    r = rec["row"]
    return r["error"] is not None or not r["judged"] or r["compile_limits"] > 0


def _solve(task_dir: str) -> dict:
    tid = Path(task_dir).name
    try:
        t = FloorTask.from_dir(Path(task_dir))
    except Exception as exc:  # noqa: BLE001  (an unreadable directory is one error row, not an aborted run)
        return {"task_id": tid, "error": repr(exc)}
    try:
        return {"task_id": t.task_id, "tier": t.tier, "n_insns": t.n_insns, "result": _MINER.solve(t).as_dict()}
    except Exception as exc:  # noqa: BLE001
        return {"task_id": t.task_id, "tier": t.tier, "n_insns": t.n_insns, "error": repr(exc)}


def _row(out: dict, hotkey_of: dict[str, str]) -> tuple[dict, str]:
    """(report row, submitted source). An error or unjudged task scores 0 and is flagged, never silently a miss."""
    tid, hk = out["task_id"], hotkey_of.get(out["task_id"], "unknown")
    if "error" in out:
        row = {"task_id": tid, "hotkey": hk, "tier": out.get("tier", "?"), "n_insns": out.get("n_insns", 0),
               "exact": False, "m": 0.0, "rejected": True, "s": 0.0, "w": 0.0, "stage": "error", "evals": 0,
               "seconds": 0.0, "reject_reason": None, "judged": False, "compile_limits": 0, "unjudged_checks": 0,
               "error": out["error"]}
        return row, ""
    r = out["result"]
    row = task_row(tid, hk, out["tier"], out["n_insns"], r["exact"], r["m"], r["reject_reason"] is not None)
    if not r["judged"]:
        row["s"] = 0.0
    row.update(stage=r["stage"], evals=r["evals"], seconds=r["seconds"], reject_reason=r["reject_reason"],
               judged=r["judged"], compile_limits=r["compile_limits"], unjudged_checks=r["unjudged_checks"], error=None)
    return row, r["source"]


def _git(*args: str) -> str | None:
    try:
        return subprocess.run(["git", *args], capture_output=True, text=True, check=True,
                              cwd=Path(__file__).resolve().parents[2]).stdout.strip()
    except (OSError, subprocess.SubprocessError):
        return None


def _cpu() -> str:
    try:
        lines = Path("/proc/cpuinfo").read_text().splitlines()
        return next(ln.split(":", 1)[1].strip() for ln in lines if ln.startswith("model name"))
    except (OSError, StopIteration):
        return platform.machine()


def _sha(path: Path) -> str | None:
    return hashlib.sha256(path.read_bytes()).hexdigest() if path.exists() else None


def provenance(tasks: Path, marker: dict, corpus: Path = CORPUS_DIR) -> dict:
    status = _git("status", "--porcelain")
    index = tasks / "index.json"
    return {
        "commit": _git("rev-parse", "HEAD"), "tree_dirty": bool(status) if status is not None else None,
        "corpus_index_sha256": _sha(corpus / "index.json"),
        "groups_sha256": _sha(tasks / "groups.json"), "index_sha256": _sha(index),
        "generation_seed": marker.get("seed") or (json.loads(index.read_text()).get("seed") if index.exists() else None),
        "generation_tempo": marker.get("tempo"), "gates_off": marker.get("gates_off"),
        "pythonhashseed": os.environ.get("PYTHONHASHSEED"), "cpu": _cpu(),
    }


def build_report(rows: list[dict], sources: list[dict], *, budget: Budget, distribution: str, limited: bool,
                 n_expected: int, **meta) -> dict:
    """The report for finished rows; pure, so the labelling is testable."""
    bs = batches(rows)
    errors = sum(r["error"] is not None for r in rows)
    unjudged = sum(not r["judged"] and r["error"] is None for r in rows)  # still unjudged after the retries
    recovered = sum(r["unjudged_checks"] for r in rows if r["judged"])  # host faults a retry got past
    limits = sum(r["compile_limits"] for r in rows)
    record = of_record(distribution, budget, limited, errors, unjudged, limits, len(bs)) and len(rows) == n_expected
    est = floor_estimate(bs)
    value = est.pop("recommended_F", None)
    floor = {**est, ("F" if record else "floor_score"): value if value is not None else 0.0}
    return {
        "floor_miner": FLOOR_VERSION,
        "distribution": distribution,
        "of_record": record,
        "label": "F: the recommended Season floor, the p99 of the steady-state running score" if record
        else f"floor score on {distribution} tasks: not of record, not an F",
        "budget": budget.as_dict(),
        "tasks": len(rows),
        "error_rows": errors,
        "unjudged_rows": unjudged,
        "recovered_host_faults": recovered,
        "compile_limits": limits,
        "exact": sum(r["exact"] for r in rows),
        "paid": sum(r["s"] > 0 for r in rows),
        "exact_by_stage": {s: sum(r["exact"] and r["stage"] == s for r in rows) for s in sorted({r["stage"] for r in rows})},
        **meta,
        "batches": bs,
        "floor": floor,
        "rows": rows,
        "sources": sources,
    }


def main() -> None:
    global _MINER
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tasks", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--corpus", type=Path, default=CORPUS_DIR, help="corpus directory (tests use a small one)")
    ap.add_argument("--workers", type=int, default=min(4, available_cpus()))
    ap.add_argument("--limit", type=int, help="only the first N tasks (smoke runs; not of record)")
    ap.add_argument("--seed", default=Budget.seed)
    ap.add_argument("--permute-evals", type=int, default=Budget.permute_evals)
    ap.add_argument("--stall-restart", type=int, default=Budget.stall_restart)
    ap.add_argument("--budget-seconds", type=float, help="wall-clock cap per task's climb (smoke runs; not of record)")
    ap.add_argument("--decompiler", action="store_true", help="also run the external decompiler pass, if installed")
    args = ap.parse_args()
    budget = Budget(seed=args.seed, permute_evals=args.permute_evals, stall_restart=args.stall_restart,
                    decompiler=args.decompiler, max_seconds=args.budget_seconds)
    dirs = sorted(str(p) for p in args.tasks.iterdir() if (p / "task.json").exists())
    limited = args.limit is not None
    dirs = dirs[: args.limit]
    ids = {Path(d).name: json.loads(Path(d, "task.json").read_text()) for d in dirs}
    hotkey_of, grouping = groups_of(args.tasks)
    distribution, marker = distribution_of(args.tasks)
    rows_path = args.out.with_name(f"{args.out.stem}.{rows_tag(budget)}.rows.jsonl")
    args.out.parent.mkdir(parents=True, exist_ok=True)
    done: dict[str, dict] = {}
    if rows_path.exists():
        for line in rows_path.read_text().splitlines():
            rec = json.loads(line)
            if needs_redo(rec):
                done.pop(rec["row"]["task_id"], None)
            else:
                done[rec["row"]["task_id"]] = rec
    todo = [d for d in dirs if ids[Path(d).name]["task_id"] not in done]
    _MINER = FloorMiner(budget, Corpus(args.corpus))
    started = time.perf_counter()
    try:
        if todo:
            tiers = tuple(sorted({ids[Path(d).name]["tier"] for d in todo}))
            _MINER.warm(set(tiers))  # writes the corpus image cache the workers load
            with ProcessPoolExecutor(args.workers, mp_context=multiprocessing.get_context("spawn"),
                                     initializer=_initialise, initargs=(budget, tiers, args.corpus)) as pool, \
                    rows_path.open("a") as sink:
                for out in pool.map(_solve, todo):
                    row, source = _row(out, hotkey_of)
                    done[row["task_id"]] = {"row": row, "source": source}
                    sink.write(json.dumps(done[row["task_id"]]) + "\n")
                    sink.flush()
                    print(json.dumps(row), flush=True)
    finally:  # a crash or a Ctrl-C still leaves a report of the rows finished so far, marked not of record
        want = sorted(ids[Path(d).name]["task_id"] for d in dirs)
        recs = [done[t] for t in want if t in done]
        report = build_report(
            [r["row"] for r in recs], [{"task_id": r["row"]["task_id"], "source": r["source"]} for r in recs],
            budget=budget, distribution=distribution, limited=limited, n_expected=len(want),
            toolchain_id=TOOLCHAIN_ID, checker_version=checker_version(), model_pass="not implemented",
            decompiler_pass="on" if budget.decompiler else "off", provenance=provenance(args.tasks, marker, args.corpus),
            machine={"arch": platform.machine(), "workers": args.workers, "usable_cpus": available_cpus()},
            tasks_dir=str(args.tasks), grouping=grouping, task_limit=args.limit,
            wall_seconds=round(time.perf_counter() - started, 1))
        args.out.write_text(json.dumps(report, indent=1) + "\n")
        print(json.dumps({k: v for k, v in report.items() if k not in ("rows", "sources", "batches")}, indent=1))


if __name__ == "__main__":
    main()
