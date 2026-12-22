"""Sanitized, machine-readable summary of one scored NetUID 691 round (public data only).

A round of the Claude Code CLI miner (no metered API, so no ledger):

    uv run python scripts/testnet/llm_round_summary.py --round 277 --state ... --state ... --spend none \
        --uid4 "miner-floor hotkey running --strategy claude (Claude Opus 5.6)" \
        --reveal logs/testnet-run/reveal-277.json --agent-results logs/testnet-run/agent-results-277.jsonl --out ...

    uv run python scripts/testnet/llm_round_summary.py --round 140 \
        --state ~/kober-secrets/state-v2b --state ~/kober-secrets/state-v3b \
        [--reveal logs/testnet-run/reveal-140.json] [--spend /tmp/kober-llm-spend.json] \
        [--agent-results /tmp/kober-agent-results.jsonl] --out docs/testnet-llm-round.json

Reads each validator's verdicts.jsonl and weights.jsonl for the round. Writes task ids, verdicts, scores, weights,
extrinsic ids and the LLM spend totals. Never writes sources, seeds, prompts or keys.
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path

UIDS = {4: "miner-floor (xAI Grok agent strategy)", 5: "miner-base (baseline)", 6: "miner-null (contrast)"}
VERDICT_KEYS = ("task_id", "tier", "instruction_count", "exact", "m", "s", "w", "reject_reason", "status",
                "settled", "answer_block", "deadline_block", "source_sha256", "object_sha256", "response_sha256", "checker_version")


def jsonl(path: Path) -> list[dict]:
    return [json.loads(x) for x in path.read_text().splitlines() if x.strip()] if path.exists() else []


def chain_dir(state: Path) -> Path:
    dirs = [d for d in state.iterdir() if d.is_dir() and (d / "verdicts.jsonl").exists()]
    if len(dirs) != 1:
        raise SystemExit(f"{state}: expected one chain dir, found {len(dirs)}")
    return dirs[0]


def validator_block(state: Path, round_: int) -> dict:
    d = chain_dir(state)
    verdicts = [v for v in jsonl(d / "verdicts.jsonl") if v.get("round") == round_]
    weights = [w for w in jsonl(d / "weights.jsonl") if w.get("round") == round_]
    if not weights:
        raise SystemExit(f"{state}: no weights record for round {round_}")
    w = weights[-1]
    miners = {}
    for uid in sorted({v["uid"] for v in verdicts}):
        rows = [{k: v.get(k) for k in VERDICT_KEYS} for v in verdicts if v["uid"] == uid]
        ms = [r["m"] or 0.0 for r in rows]
        miners[str(uid)] = {
            "role": UIDS.get(uid, "?"),
            "hotkey": next(v["hotkey"] for v in verdicts if v["uid"] == uid),
            "tasks": len(rows),
            "exact": sum(bool(r["exact"]) for r in rows),
            "m_at_least_0_9": sum(m >= 0.9 for m in ms),
            "paid_tasks": sum((r["s"] or 0) > 0 for r in rows),
            "best_m": round(max(ms), 6) if ms else None,
            "mean_m": round(sum(ms) / len(ms), 6) if ms else None,
            "B": w.get("batch", {}).get(str(uid)),
            "S_running": w.get("running", {}).get(str(uid)),
            "q": w.get("q", {}).get(str(uid)),
            "weight": w.get("weights", {}).get(str(uid), 0.0),
            "verdicts": rows,
        }
    return {
        "validator": w["validator"],
        "epoch_start_block": w["epoch_start_block"],
        "deadline_block": w["deadline_block"],
        "config_hash": w["config_hash"],
        "weights": w["weights"],
        "utilisation": w["utilisation"],
        "scored": w["scored"],
        "set_weights": {"block": w.get("block"), "extrinsic": w.get("extrinsic"), "success": w.get("success"),
                        "message": w.get("message")},
        "pool_remaining": w.get("pool_remaining"),
        "miners": miners,
    }


def spend(path: Path | None) -> dict | None:
    if not path or not path.exists():
        return None
    d = json.loads(path.read_text())
    keep = ("cap_usd", "spent_usd", "reserved_usd", "calls", "prompt_tokens", "completion_tokens",
            "reasoning_tokens", "per_model", "last_updated")
    return {k: d.get(k) for k in keep if k in d}


def agent_rows(path: Path | None, task_ids: set[str]) -> list[dict] | None:
    if not path or not path.exists():
        return None
    keep = ("task_id", "tier", "exact", "m", "stage", "rounds", "evals", "usd", "prompt_tokens",
            "completion_tokens", "reasoning_tokens", "seconds", "fell_back_to_floor", "model", "error", "trace")
    return [{k: r.get(k) for k in keep if k in r} for r in jsonl(path) if r.get("task_id") in task_ids]


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--round", type=int, required=True)
    ap.add_argument("--state", type=Path, action="append", required=True)
    ap.add_argument("--reveal", type=Path, help="JSON from scripts/testnet/reveal_check.py")
    ap.add_argument("--spend", type=Path, default=Path("/tmp/kober-llm-spend.json"))
    ap.add_argument("--agent-results", type=Path, default=Path("/tmp/kober-agent-results.jsonl"))
    ap.add_argument("--uid4", help="what UID 4 ran in this round (default: the xAI agent)")
    ap.add_argument("--note", action="append", default=[])
    ap.add_argument("--out", type=Path, required=True)
    a = ap.parse_args()
    UIDS[4] = a.uid4 or UIDS[4]
    validators = [validator_block(s.expanduser(), a.round) for s in a.state]
    llm_ids = {r["task_id"] for v in validators for r in v["miners"].get("4", {}).get("verdicts", [])}
    rows = agent_rows(a.agent_results, llm_ids)
    out = {
        "network": "test",
        "netuid": 691,
        "round": a.round,
        "epoch_start_block": validators[0]["epoch_start_block"],
        "pay_line": {"exact": 1.0, "near_miss_above_m": 0.9, "near_miss_cap": 0.2},
        "validators": validators,
        "llm_spend": spend(a.spend),
        "llm_api_usd": round(sum(r.get("usd") or 0.0 for r in rows), 4) if rows is not None else None,
        "llm_tasks": rows,
        "reveal": json.loads(a.reveal.read_text()) if a.reveal and a.reveal.exists() else None,
        "notes": a.note,
    }
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_text(json.dumps(out, indent=1, default=str) + "\n")
    print(f"wrote {a.out}")


if __name__ == "__main__":
    main()
