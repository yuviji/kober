"""`python -m kober.agent.run`: the agent miner over a task directory, scored like the floor report."""

from __future__ import annotations

import argparse
import json
import os
import platform
import subprocess
import sys
import time
from pathlib import Path

from kober.agent.budget import SpendLedger
from kober.agent.miner import AgentBudget, AgentMiner
from kober.agent.model import DEFAULT_MODEL, REASONING_EFFORTS, ModelError, XaiModel
from kober.floor.scoring import task_score, task_weight  # the subnet's own scoring, imported
from kober.floor.task import FloorTask

def _commit() -> tuple[str, bool]:
    try:
        sha = subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True, check=True).stdout.strip()
        dirty = bool(subprocess.run(["git", "status", "--porcelain", "--", "kober"], capture_output=True,
                                    text=True).stdout.strip())
        return sha, dirty
    except (OSError, subprocess.CalledProcessError):
        return "unknown", True


def select(tasks_dir: Path, limit: int | None, smallest: bool, ids: list[str] | None) -> list[Path]:
    dirs = sorted(p for p in tasks_dir.iterdir() if (p / "task.json").is_file())
    if ids:
        dirs = [d for d in dirs if d.name in set(ids)]
    if smallest:
        dirs.sort(key=lambda d: (json.loads((d / "task.json").read_text())["n_insns"], d.name))
    return dirs[:limit] if limit else dirs


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--tasks", type=Path, default=Path("corpus/sample-tasks"))
    ap.add_argument("--report", type=Path, required=True)
    ap.add_argument("--model", default=DEFAULT_MODEL)
    ap.add_argument("--limit", type=int)
    ap.add_argument("--smallest", action="store_true", help="take the tasks with the fewest instructions first")
    ap.add_argument("--task", action="append", dest="ids")
    ap.add_argument("--rounds", type=int, default=AgentBudget.rounds)
    ap.add_argument("--climb-evals", type=int, default=AgentBudget.climb_evals)
    ap.add_argument("--usd-per-task", type=float, default=AgentBudget.usd_per_task)
    ap.add_argument("--max-seconds", type=float, default=AgentBudget.max_seconds)
    ap.add_argument("--max-tokens", type=int, help="per call (reasoning models may need room beyond the answer)")
    ap.add_argument("--call-seconds", type=float, help="cut a streamed call after this long (its reservation is charged)")
    ap.add_argument("--seed-floor", action="store_true", help="start each task from the public floor miner's answer")
    ap.add_argument("--max-usd", type=float, help="hard cap on the persistent ledger (the lower of this and the ledger's own cap wins)")
    ap.add_argument("--spend-file", help="ledger path (default $KOBER_LLM_SPEND_FILE or /tmp/kober-llm-spend.json)")
    ap.add_argument("--reasoning-effort", choices=REASONING_EFFORTS)
    ap.add_argument("--usd-total", type=float, default=1.5, help="also stop starting tasks once this run has spent this")
    args = ap.parse_args(argv)

    budget = AgentBudget(rounds=args.rounds, climb_evals=args.climb_evals, usd_per_task=args.usd_per_task,
                         max_seconds=args.max_seconds)
    try:
        ledger = args.ledger = SpendLedger(args.spend_file, args.max_usd)
        seed = None
        if args.seed_floor:
            from kober.floor.miner import FloorMiner

            floor = FloorMiner()
            seed = lambda t: floor.solve(t).source or None  # noqa: E731
        xai = XaiModel(ledger, args.model, reasoning_effort=args.reasoning_effort)
        if args.max_tokens:
            xai.max_tokens = args.max_tokens
        if args.call_seconds:
            xai.max_call_seconds = args.call_seconds
        miner = AgentMiner(xai, budget, seed)
    except (ValueError, ModelError) as exc:
        ap.error(str(exc))
    rows, spent = [], 0.0
    if args.report.exists():  # resume: keep finished rows
        rows = json.loads(args.report.read_text()).get("rows", [])
        spent = sum(r["usd"] for r in rows)
    done = {r["task_id"] for r in rows}
    started = time.perf_counter()
    for d in select(args.tasks, args.limit, args.smallest, args.ids):
        task = FloorTask.from_dir(d)
        if task.task_id in done:
            continue
        if spent >= args.usd_total or ledger.remaining() <= 0:
            print(f"budget: this run ${spent:.3f} (limit ${args.usd_total:.2f}); ledger remaining "
                  f"${ledger.remaining():.3f} of ${ledger.cap_usd:.2f}; stopping", file=sys.stderr)
            break
        res = miner.solve(task)
        spent += res.usd
        row = res.as_dict()
        row.update(tier=task.tier, n_insns=task.n_insns,
                   s=task_score(res.exact, res.m, res.reject_reason is not None),
                   w=round(task_weight(task.n_insns, task.tier), 4))
        rows.append(row)
        print(f"{task.task_id} {task.tier} n={task.n_insns} exact={res.exact} m={res.m:.4f} s={row['s']:.4f} "
              f"stage={res.stage} rounds={res.rounds} evals={res.evals} ${res.usd:.4f} {res.seconds:.0f}s"
              + (f" stopped={res.error}" if res.error else ""),
              flush=True)
        _write(args, budget, rows, spent, time.perf_counter() - started)
    _write(args, budget, rows, spent, time.perf_counter() - started)
    return 0


def _write(args, budget: AgentBudget, rows: list[dict], spent: float, wall: float) -> None:
    sha, dirty = _commit()
    ws = sum(r["w"] for r in rows) or 1.0
    report = {
        "miner": "kober-agent/1",
        "model": args.model,
        "budget": budget.as_dict(),
        "tasks_dir": str(args.tasks),
        "tasks": len(rows),
        "exact": sum(r["exact"] for r in rows),
        "paid": sum(r["s"] > 0 for r in rows),
        "m_at_least_0_9": sum(r["m"] >= 0.9 for r in rows),
        "B": round(sum(r["w"] * r["s"] for r in rows) / ws, 6),
        "m_median": sorted(r["m"] for r in rows)[len(rows) // 2] if rows else None,
        "usd": round(spent, 4),
        "ledger": {k: v for k, v in args.ledger.snapshot().items() if k in ("cap_usd", "spent_usd", "calls")},
        "prompt_tokens": sum(r["prompt_tokens"] for r in rows),
        "completion_tokens": sum(r["completion_tokens"] for r in rows),
        "wall_seconds": round(wall, 1),
        "provenance": {"commit": sha, "tree_dirty": dirty, "machine": platform.machine(),
                       "pythonhashseed": os.environ.get("PYTHONHASHSEED")},
        "rows": rows,
    }
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(json.dumps(report, indent=1) + "\n")


if __name__ == "__main__":
    raise SystemExit(main())
