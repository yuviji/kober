"""Measure the task generator and write the public demo sample.

    uv run python -m kober.taskgen.measure --hotkeys 4 --emit corpus/sample-tasks --progress sample.progress \
        --report sample-report.json
    uv run python -m kober.taskgen.measure --first-hotkey 4 --hotkeys 16 --emit batch128 --report batch-report.json

Each hotkey's 8 tasks are written as soon as they exist, with a per-task record
of what they cost in `--progress` (default `<emit>.progress/` next to `--emit`). A rerun of the same
command skips hotkeys already done, so a killed run resumes where it stopped;
the report is computed from those per-task records.

The seed below is public on purpose: it is for reproducible measurements and the
committed sample only, never a validator secret.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import platform
import statistics
from collections import Counter
from pathlib import Path

from kober.checker import TOOLCHAIN_ID
from kober.taskgen.gate import NN_THRESHOLD, Task
from kober.taskgen.mutate import Rng, derive_seed
from kober.taskgen.pipeline import TIER_WEIGHTS, Generator, Stats, TaskGenError
from kober.taskgen.toolchain import TIERS, available_cpus, mnemonic_similarity

DEMO_SEED = b"kober-public-demo-seed-v1"
SEED = DEMO_SEED  # main() swaps in a private seed read from --seed-file; it is never written to any output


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
    return f"demo-hotkey-{i}" if SEED == DEMO_SEED else f"slot-{i}"


def run_hotkey(gen: Generator, h: int, tempo: int) -> tuple[list[Task], list[dict]]:
    """The 8 tasks of one hotkey, and one cost record per task."""
    root = Rng(derive_seed(SEED, hotkey(h), tempo))
    used: set[str] = set()
    tasks, rows = [], []
    for i in range(8):
        trng = root.child(f"task{i}")
        tier = trng.child("tier").weighted(TIER_WEIGHTS)
        st = Stats()
        try:
            t = gen.task(trng, used, st)
        except TaskGenError:
            t = None
        if t is not None:
            used.add(t.secret["host"])
            tasks.append(t)
        rows.append({"hotkey": hotkey(h), "task": i, "tier": tier, "task_id": t.task_id if t else None,
                     "attempts": st.attempts, "evaluations": st.evaluations, "seconds": round(st.seconds, 2),
                     "rejections": dict(st.rejections), "n_insns": t.n_insns if t else None})
        print(f"{hotkey(h)} task{i} {tier} {t.task_id if t else 'FAILED'} attempts={st.attempts} "
              f"evaluations={st.evaluations} {st.seconds:.1f}s", flush=True)
    return tasks, rows


def report_from_rows(rows: list[dict]) -> dict:
    out: dict = {"tiers": {}}
    for tier in (*TIERS, None):
        sel = [r for r in rows if tier is None or r["tier"] == tier]
        if not sel:
            continue
        ok = [r for r in sel if r["task_id"]]
        attempts = sum(r["attempts"] for r in sel)
        rej = Counter()
        for r in sel:
            rej.update(r["rejections"])
        row = {
            "tasks": len(ok),
            "failed_tasks": len(sel) - len(ok),
            "attempts": attempts,
            "acceptance_rate": round(len(ok) / attempts, 4) if attempts else None,
            "rejections": dict(rej.most_common()),
            "seconds_per_task": summary([r["seconds"] for r in ok]),
            "resample_evaluations_per_task": summary([r["evaluations"] for r in ok]),
            "insns": summary([r["n_insns"] for r in ok]),
            "attempts_per_task": summary([r["attempts"] for r in ok]),
        }
        if tier:
            out["tiers"][tier] = row
        else:
            out["all"] = row
    return out


def similarity_report(gen: Generator, tasks: list[Task]) -> dict:
    """How far issued tasks are from the corpus and from the best grammar resample."""
    sim_host, nn_gate, nn_exact, mn_host, helpers, header_lines = [], [], [], [], [], []
    rs_m, rs_mn, rs_un = [], [], []
    fo_m, fo_mn, fo_un = [], [], []
    with_helpers = Counter()
    for t in tasks:
        nn = gen.nn(t.tier)
        img = gen.toolchain.image(t.object, t.symbol)
        host = gen.host_image(t.tier, t.secret["host"])
        sim_host.append(t.secret["sim_to_host"])
        nn_gate.append(t.secret["nn_sim"])
        nn_exact.append(nn.exhaustive(img)[1])
        mn_host.append(mnemonic_similarity(img, host))
        helpers.append(len(t.helpers))
        with_helpers[t.tier] += bool(t.helpers)
        header_lines.append(t.context_header.count("\n"))
        rs = t.secret.get("resample") or {}
        if rs:
            rs_m.append(rs["best_m"])
            rs_mn.append(rs["best_mnemonic"])
            rs_un.append(rs["min_unaligned"])
            if fo := rs.get("fragment_oracle"):
                fo_m.append(fo["best_m"])
                fo_mn.append(fo["best_mnemonic"])
                fo_un.append(fo["min_unaligned"])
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
        "fragoracle_best_m": summary(fo_m),
        "fragoracle_best_mnemonic": summary(fo_mn),
        "fragoracle_min_unaligned": summary(fo_un),
        "surviving_helpers_per_task": summary(helpers),
        "tasks_with_surviving_helpers_by_tier": dict(sorted(with_helpers.items())),
        "context_header_lines": summary(header_lines),
    }


def emit_task(t: Task, out: Path) -> None:
    d = out / t.task_id
    d.mkdir(parents=True, exist_ok=True)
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


def load_task(d: Path) -> Task:
    public = json.loads((d / "task.json").read_text())
    secret = json.loads((d / "secret.json").read_text())
    secret.pop("source_file")
    secret["source"] = (d / "secret.c").read_text()
    public.pop("object_file")
    public.pop("context_header_file")
    return Task(**public, object=(d / "target.o").read_bytes(), context_header=(d / "context.h").read_text(),
                secret=secret)


def write_index(tasks: list[Task], out: Path, hotkeys: list[str], tempo: int) -> None:
    index = [{"task_id": t.task_id, "tier": t.tier, "n_insns": t.n_insns, "symbol": t.symbol,
              "host": t.secret["host"], "donors": t.secret["donors"]} for t in tasks]
    public = SEED == DEMO_SEED
    (out / "index.json").write_text(json.dumps({
        **({"seed": DEMO_SEED.decode()} if public else {"private": True}),
        "note": "public demo seed; every task here has its secret source alongside on purpose" if public
        else "private pool: the seed is not recorded; a validator may issue these tasks",
        "hotkeys": hotkeys,
        "tempo": tempo,
        "tasks": index,
    }, indent=1) + "\n")


def machine() -> dict:
    """The host the cost numbers come from."""
    cpu = next((line.split(":", 1)[1].strip() for line in Path("/proc/cpuinfo").read_text().splitlines()
                if line.startswith("model name")), platform.machine())
    return {"cpus": os.cpu_count(), "usable_cpus": available_cpus(), "cpu": cpu, "arch": platform.machine(), "toolchain_id": TOOLCHAIN_ID,
            "mem_gib": round(os.sysconf("SC_PAGE_SIZE") * os.sysconf("SC_PHYS_PAGES") / 2**30, 1)}


def progress_dir(base: Path, seed: bytes) -> Path:
    """A private seed gets its own progress directory: a second seed must not resume the first seed's tasks."""
    if seed == DEMO_SEED:
        return base
    return base / ("seed-" + hashlib.sha256(b"kober/measure/progress" + seed).hexdigest()[:8])


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--first-hotkey", type=int, default=0)
    ap.add_argument("--hotkeys", type=int, default=4)
    ap.add_argument("--tempo", type=int, default=0)
    ap.add_argument("--workers", type=int)
    ap.add_argument("--report", type=Path)
    ap.add_argument("--emit", type=Path, required=True)
    ap.add_argument("--progress", type=Path, help="where per-hotkey cost records go (default: next to --emit)")
    ap.add_argument("--seed-file", type=Path, help="a private seed (raw bytes, kept outside the repo); omit for the public demo seed")
    args = ap.parse_args()
    global SEED
    if args.seed_file:
        seed = args.seed_file.read_bytes().strip()
        if len(seed) < 16 or seed == DEMO_SEED:
            raise SystemExit("--seed-file must hold a private seed of at least 16 bytes")
        SEED = seed
    progress = progress_dir(args.progress or args.emit.parent / f"{args.emit.name}.progress", SEED)
    progress.mkdir(parents=True, exist_ok=True)
    gen = Generator(workers=args.workers)
    for tier in TIERS:
        gen.nn(tier)  # build corpus images and indexes first so task timings exclude the one-off work
    _ = gen.data
    keys = range(args.first_hotkey, args.first_hotkey + args.hotkeys)
    for h in keys:
        done = progress / f"{hotkey(h)}.json"
        if done.exists():
            continue
        tasks, rows = run_hotkey(gen, h, args.tempo)
        for t in tasks:
            emit_task(t, args.emit)
        done.write_text(json.dumps(rows, indent=1) + "\n")
    gen.close()
    rows = [r for h in keys for r in json.loads((progress / f"{hotkey(h)}.json").read_text())]
    tasks = [load_task(args.emit / r["task_id"]) for r in rows if r["task_id"]]
    write_index(tasks, args.emit, [hotkey(h) for h in keys], args.tempo)
    report = {**({"seed": DEMO_SEED.decode()} if SEED == DEMO_SEED else {"private": True}), "hotkeys": [hotkey(h) for h in keys], "tempo": args.tempo,
              "machine": machine(),
              "workers": gen.evaluator.workers if gen.evaluator else 1,
              "resample_gate": {k: getattr(gen.resample, k) for k in
                                ("draws", "starts", "rounds", "batch", "max_m", "max_mnemonic", "min_unaligned",
                                 "fragment_oracle")},
              **report_from_rows(rows), "similarity": similarity_report(gen, tasks), "rows": rows}
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=1) + "\n")
    print(json.dumps({k: v for k, v in report.items() if k not in ("tiers", "rows")}, indent=1))


if __name__ == "__main__":
    main()
