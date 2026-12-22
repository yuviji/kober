"""`python -m kober.agent.run`: the agent miner over a task directory, scored like the floor report.

`--backend xai` is metered and needs a spend cap. `--backend claude` runs the Claude Code CLI on the operator's own
subscription (no API key, $0.00 per call) and starts each task from a Ghidra draft when r2ghidra is installed.
"""

from __future__ import annotations

import argparse
import json
import os
import platform
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from dataclasses import replace
from pathlib import Path

from kober.agent import claude_cli
from kober.agent.budget import SpendLedger
from kober.agent.miner import AgentBudget, AgentMiner, AgentResult, claude_miner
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
    ap.add_argument("--backend", choices=("xai", "claude"), default="xai")
    ap.add_argument("--model", help=f"default {DEFAULT_MODEL} (xai) or {claude_cli.DEFAULT_MODEL} (claude)")
    ap.add_argument("--parallel", type=int, default=1, help="claude: tasks at once")
    ap.add_argument("--limit", type=int)
    ap.add_argument("--smallest", action="store_true", help="take the tasks with the fewest instructions first")
    ap.add_argument("--task", action="append", dest="ids")
    ap.add_argument("--rounds", type=int, help="default 6 (xai) or 12 (claude)")
    ap.add_argument("--climb-evals", type=int, default=AgentBudget.climb_evals, help="xai: permuter compiles after the last round")
    ap.add_argument("--polish-seconds", type=float, help="claude: local search after the last round; default 45, 0: none")
    ap.add_argument("--usd-per-task", type=float, default=AgentBudget.usd_per_task)
    ap.add_argument("--max-seconds", type=float, help="model rounds per task; default 420 (xai) or 540 (claude)")
    ap.add_argument("--max-tokens", type=int, help="per call (reasoning models may need room beyond the answer)")
    ap.add_argument("--call-seconds", type=float, help="stop a call after this long (xai: streamed calls only, the "
                    "reservation is charged; claude: it is asked again at a lower effort)")
    ap.add_argument("--seed-floor", action="store_true", help="start each task from the public floor miner's answer")
    ap.add_argument("--max-usd", type=float, help="hard cap on the persistent ledger (the lower of this and the ledger's own cap wins)")
    ap.add_argument("--spend-file", help="ledger path (default $KOBER_LLM_SPEND_FILE or /tmp/kober-llm-spend.json)")
    ap.add_argument("--reasoning-effort", choices=sorted({*REASONING_EFFORTS, *claude_cli.EFFORTS}),
                    help="claude: --effort (default medium)")
    ap.add_argument("--usd-total", type=float, default=1.5, help="also stop starting tasks once this run has spent this")
    args = ap.parse_args(argv)

    if args.backend == "claude":
        return _run_claude(args)
    args.model = args.model or DEFAULT_MODEL
    args.rounds = args.rounds or AgentBudget.rounds
    args.max_seconds = args.max_seconds or AgentBudget.max_seconds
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
        row = _row(task, res)
        rows.append(row)
        print(f"{task.task_id} {task.tier} n={task.n_insns} exact={res.exact} m={res.m:.4f} s={row['s']:.4f} "
              f"stage={res.stage} rounds={res.rounds} evals={res.evals} ${res.usd:.4f} {res.seconds:.0f}s"
              + (f" stopped={res.error}" if res.error else ""),
              flush=True)
        _write(args, budget, rows, spent, time.perf_counter() - started)
    _write(args, budget, rows, spent, time.perf_counter() - started)
    return 0


def _row(task: FloorTask, res) -> dict:
    row = res.as_dict()
    row.update(tier=task.tier, n_insns=task.n_insns, s=task_score(res.exact, res.m, res.reject_reason is not None),
               w=round(task_weight(task.n_insns, task.tier), 4))
    return row


class _Floor:
    """The public floor miner answers a task the model gave nothing for, as the subnet strategy does."""

    def __init__(self):
        self.miner, self.lock = None, threading.Lock()  # one search at a time: its caches are not shared by threads

    def answer(self, task: FloorTask, res: AgentResult) -> AgentResult:
        from kober.floor.miner import FloorMiner

        started = time.perf_counter()
        with self.lock:
            self.miner = self.miner or FloorMiner()
            f = self.miner.solve(task)
        return replace(res, source=f.source, exact=f.exact, m=f.m, stage="floor", evals=res.evals + f.evals,
                       reject_reason=f.reject_reason, seconds=round(res.seconds + time.perf_counter() - started, 2))


def _run_claude(args) -> int:
    knobs = {"rounds": args.rounds, "max_seconds": args.max_seconds, "polish_seconds": args.polish_seconds}
    model = {"name": args.model, "effort": args.reasoning_effort, "call_seconds": args.call_seconds}
    miner = claude_miner(model={k: v for k, v in model.items() if v}, budget={k: v for k, v in knobs.items() if v is not None})
    args.model, args.ledger = miner.model.name, None
    rows = json.loads(args.report.read_text())["rows"] if args.report.exists() else []  # resume: keep finished rows
    done = {r["task_id"] for r in rows}
    tasks = [FloorTask.from_dir(d) for d in select(args.tasks, args.limit, args.smallest, args.ids) if d.name not in done]
    floor = _Floor()

    def solve(task: FloorTask):
        res = miner.solve(task)
        return res if res.source else floor.answer(task, res)

    started = time.perf_counter()
    with ThreadPoolExecutor(max(1, args.parallel)) as pool:
        jobs = {pool.submit(solve, t): t for t in tasks}
        for job in as_completed(jobs):
            rows.append(_row(jobs[job], job.result()))
            print(table(rows[-1:], header=False), flush=True)
            _write(args, miner.budget, rows, 0.0, time.perf_counter() - started, draft=miner.draft is not None)
    print("\n" + table(rows))
    return 0


def table(rows: list[dict], header: bool = True) -> str:
    """The rows as a Markdown table, best first, with a summary line."""
    out = ["| Task | Tier | Insns | Draft | Rounds | Stage | m | Exact | Paid | Seconds | API USD |",
           "| --- | --- | ---: | --- | ---: | --- | ---: | :---: | :---: | ---: | ---: |"] if header else []
    for r in sorted(rows, key=lambda r: -r["m"]):
        draft = "r2ghidra" if any(t.get("round") == "draft" and t.get("chars") for t in r["trace"]) else "none"
        out.append(f"| {r['task_id'][:8]} | {r['tier']} | {r['n_insns']} | {draft} | {r['rounds']} | {r['stage']} | {r['m']:.4f} | "
                   f"{'yes' if r['exact'] else 'no'} | {'yes' if r['s'] > 0 else 'no'} | {r['seconds']:.0f} | "
                   f"{r['usd']:.2f} |" + (f" stopped: {r['error']}" if r["error"] and not header else ""))
    if header and rows:
        out.append(f"\n{len(rows)} tasks: {sum(r['exact'] for r in rows)} exact, {sum(r['s'] > 0 for r in rows)} paid "
                   f"(m >= 0.90), ${sum(r['usd'] for r in rows):.2f} API spend")
    return "\n".join(out)


def _write(args, budget: AgentBudget, rows: list[dict], spent: float, wall: float, draft: bool = False) -> None:
    sha, dirty = _commit()
    ws = sum(r["w"] for r in rows) or 1.0
    report = {
        "miner": "kober-agent/1",
        "backend": args.backend,
        "model": args.model,
        "ghidra_draft": draft,
        "budget": budget.as_dict(),
        "tasks_dir": str(args.tasks),
        "tasks": len(rows),
        "exact": sum(r["exact"] for r in rows),
        "paid": sum(r["s"] > 0 for r in rows),
        "m_at_least_0_9": sum(r["m"] >= 0.9 for r in rows),
        "B": round(sum(r["w"] * r["s"] for r in rows) / ws, 6),
        "m_median": sorted(r["m"] for r in rows)[len(rows) // 2] if rows else None,
        "usd": round(spent, 4),
        "ledger": {k: v for k, v in args.ledger.snapshot().items() if k in ("cap_usd", "spent_usd", "calls")}
        if args.ledger else None,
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
