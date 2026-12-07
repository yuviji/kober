"""Combine generation reports and attack results into docs/taskgen-measurements.json.

    uv run python -m kober.taskgen.report --results results/ --out docs/taskgen-measurements.json

`results/` holds, for each task set `sample` and `batch` (`--samples-only` reads only the `sample`
files and merges them into an existing `--out`, which keeps its `batch`):

- `<set>-report.json`: `python -m kober.taskgen.measure --report` (cost per task and gate statistics);
- `invert-<set>*.json` and `fragments-<set>*.json`: one or more `python -m kober.taskgen.attacks.invert --out` files, in the default and in `--mode fragments` (their rows are pooled);
- `header-<set>.json` and `helpers-<set>.json`: the header and helper attacks;

and the per-shard `<set>-shard-*.json` reports, which record the machines that generated the tasks
(the cost rows come from those runs).

Attacker results are reported as the Season 1 task score s (proposal 4.4), not
raw m: s = 1 for an exact match, 0.2 * ((m - 0.9) / 0.1)^2 for 0.9 <= m < 1,
else 0, and per hotkey as the batch score B = sum(w * s) / sum(w) with
w = sqrt(instructions) * opt_factor.
"""

from __future__ import annotations

import argparse
import json
import math
from pathlib import Path

from kober.taskgen.measure import summary

OPT_FACTOR = {"O0": 0.5, "O1": 1.0, "O2": 1.5, "Os": 1.5}


def task_score(exact: bool, m: float) -> float:
    if exact:
        return 1.0
    if m >= 0.9:
        return 0.2 * ((m - 0.9) / 0.1) ** 2
    return 0.0


def attack_summary(rows: list[dict], hotkey_of: dict[str, str]) -> dict:
    scores = {r["task"]: task_score(r.get("verified_exact", r["exact"]), r["best_m"]) for r in rows}
    by_hotkey: dict[str, list[dict]] = {}
    for r in rows:
        by_hotkey.setdefault(hotkey_of.get(r["task"], "?"), []).append(r)
    batch = []
    for hk, rs in sorted(by_hotkey.items()):
        w = [math.sqrt(r["n_insns"]) * OPT_FACTOR[r["tier"]] for r in rs]
        batch.append(sum(wi * scores[r["task"]] for wi, r in zip(w, rs, strict=True)) / sum(w))
    exact = [r for r in rows if r["exact"]]
    return {
        "tasks": len(rows),
        "exact_matches": len(exact),
        "exact_matches_verified_by_checker": sum(bool(r.get("verified_exact")) for r in exact),
        "exact_tasks": [r["task"] for r in exact],
        "attack_errors": sum("error" in r for r in rows),
        "task_score_s": summary(sorted(scores.values())),
        "tasks_with_s_above_0": sum(s > 0 for s in scores.values()),
        "batch_score_B_per_hotkey": summary(batch),
        "best_m": summary([r["best_m"] for r in rows]),
        "best_m_at_least_0.9": sum(r["best_m"] >= 0.9 for r in rows),
        "best_m_at_least_0.6": sum(r["best_m"] >= 0.6 for r in rows),
        "best_mnemonic": summary([r["best_mnemonic"] for r in rows]),
        "best_mnemonic_at_least_0.8": sum(r["best_mnemonic"] >= 0.8 for r in rows),
        "constant_solver_ran": sum(bool(r.get("solver_ran")) for r in rows),
        "constant_solver_hit_time_cap": sum(bool(r.get("solver_capped")) for r in rows),
        "constant_solver_sites_tried_over_total": [sum(r.get("solver_sites_tried", 0) for r in rows),
                                                  sum(r.get("solver_sites", 0) for r in rows)],
        "seconds_per_task": summary([r["seconds"] for r in rows]),
    }


def header_summary(h: dict) -> dict:
    ranks = [r["host_rank"] for r in h["rows"]]
    return {k: v for k, v in h.items() if k != "rows"} | {
        "host_rank": summary([r if r is not None else 10**6 for r in ranks]),
    }


def attack_block(results: Path, prefix: str, name: str, hotkey_of: dict[str, str]) -> dict | None:
    invert = [json.loads(f.read_text()) for f in sorted(results.glob(f"{prefix}-{name}*.json"))]
    if not invert:
        return None
    rows = [r for part in invert for r in part["rows"]]
    keys = ("mode", "draws", "climb", "solver_min_m", "solver_seconds")
    settings = {k: invert[0][k] for k in keys if k in invert[0]}
    return {"settings": settings, **attack_summary(rows, hotkey_of), "rows": rows}


def build(results: Path, names: tuple[str, ...] = ("sample", "batch")) -> dict:
    shards = sorted(results.glob("*-shard-*.json"))
    out = {"runners": {f.stem: json.loads(f.read_text())["machine"] for f in shards}}
    for name in names:
        gen = json.loads((results / f"{name}-report.json").read_text())
        hotkey_of = {r["task_id"]: r["hotkey"] for r in gen["rows"] if r["task_id"]}
        out[name] = {
            "generation": {k: v for k, v in gen.items() if k != "rows"},
            "inversion_attack": attack_block(results, "invert", name, hotkey_of),
            "header_attack": header_summary(json.loads((results / f"header-{name}.json").read_text())),
            "helper_attack": json.loads((results / f"helpers-{name}.json").read_text()),
            "generation_rows": gen["rows"],
        }
        if (frag := attack_block(results, "fragments", name, hotkey_of)) is not None:
            out[name]["fragment_oracle_attack"] = frag
    return out


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--results", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--samples-only", action="store_true",
                    help="measure only the sample set and merge it into the existing --out file, keeping its batch")
    ap.add_argument("--run-id", help="the CI run these results came from; recorded under `runs`")
    args = ap.parse_args()
    names = ("sample",) if args.samples_only else ("sample", "batch")
    report = build(args.results, names)
    if args.samples_only:
        old = json.loads(args.out.read_text())
        old["sample_previous_run"] = {k: v for k, v in old["sample"].items() if k not in ("generation_rows",)}
        old["sample_previous_run"]["inversion_attack"].pop("rows", None)
        old["sample"] = report["sample"]
        old["runners_sample"] = report["runners"]
        old["runs"] = {**old.get("runs", {"sample": "47778252838", "batch": "47778252838"}),
                       "sample": args.run_id or "?"}
        report = old
    elif args.run_id:
        report["runs"] = {"sample": args.run_id, "batch": args.run_id}
    args.out.write_text(json.dumps(report, indent=1) + "\n")
    for name in names:
        r = report[name]
        for key in ("inversion_attack", "fragment_oracle_attack"):
            if r.get(key):
                print(name, key, json.dumps({k: v for k, v in r[key].items() if k != "rows"}))
        print(name, json.dumps(r["header_attack"]))


if __name__ == "__main__":
    main()
