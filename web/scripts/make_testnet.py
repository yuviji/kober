"""Write web/data/testnet.json from the validators' own records of the NetUID 691 run.

    python3 -I web/scripts/make_testnet.py                       # round 122 (the default)
    python3 -I web/scripts/make_testnet.py --round 122 --round 140:llm --run-dir PATH

Stdlib only. Every number comes from a record the validators or the chain wrote:

  state-*/verdicts.jsonl   one record per judged answer
  state-*/weights.jsonl    the config commitment and each round's set_weights call
  snapshot-after.json      read-only chain snapshot (neurons, weights, incentive, dividends)
  tx.jsonl                 registration extrinsics of the box-owned hotkeys
  reveal-evidence.txt      the chain's own reveal events and the epoch step
  validator-v2.log         wall-clock time the round was scored

Only the one-line `about` of each neuron and the `caveats` are text written here, and
the caveats fill their numbers from the records. The script asserts every number that
STATUS.md states (48 verdicts, commit and reveal blocks, ...) against the records and
refuses to write anything if one disagrees. No mean of m is ever computed.

Rounds already in the output file and not named on the command line are kept verbatim
(append, never rewrite). The `match` field is kept from the existing file; this script
cannot derive it.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from collections import Counter
from pathlib import Path

MAIN_CHECKOUT = Path("/workspace/kober-testnet")
DEFAULT_RUN_DIR = MAIN_CHECKOUT / "logs" / "testnet-run"
DEFAULT_STATES = ("state-v2", "state-v3")
DEFAULT_LOG = "validator-v2.log"
OUT = Path(__file__).resolve().parents[1] / "data" / "testnet.json"
SOURCE_PREFIX = "logs/testnet-run"

SUBNET_NAME = "Kober"
# Public labels for the neurons. The hotkeys are checked against the snapshot.
ABOUT = {
    0: ("owner", "owner",
        "Subnet owner hotkey. The weights of every validator point here, so it is the burn UID."),
    1: ("validator", "validator",
        "Validator registered on Dec 8 from another machine. It did not run in this round."),
    2: ("validator", "validator2",
        "Validator running the sandboxed checker on private pool tasks. Runs on the same host as the three miners."),
    3: ("validator", "validator3",
        "Second validator with its own private task pool, running the same checker on the same host."),
    4: ("miner", "miner-floor",
        "Public reference miner: corpus retrieval plus a bounded permuter search. The floor."),
    5: ("miner", "miner-base",
        "Baseline miner: leaf-function patterns plus corpus retrieval."),
    6: ("miner", "miner-null",
        "Contrast miner: answers with text that is not C, so every answer is rejected as a compile error."),
}
ROLE_OF = {uid: role for uid, (role, _, _) in ABOUT.items()}


def die(msg: str) -> None:
    sys.exit(f"make_testnet: {msg}")


def check(cond: bool, msg: str) -> None:
    if not cond:
        die(msg)


def read_jsonl(path: Path) -> list[dict]:
    with path.open() as fh:
        return [json.loads(line) for line in fh if line.strip()]


def source_path(run_dir: Path, rel: str) -> str:
    return f"{SOURCE_PREFIX}/{rel}" if run_dir == DEFAULT_RUN_DIR else f"{run_dir.name}/{rel}"


def parse_round_arg(arg: str) -> tuple[int, str]:
    num, _, kind = arg.partition(":")
    kind = kind or "scripted"
    check(num.isdigit() and kind in ("scripted", "llm"), f"bad --round {arg!r} (use N or N:scripted or N:llm)")
    return int(num), kind


def read_evidence(path: Path, validator_hotkeys: dict[str, int], rnd: int) -> dict:
    """Reveal blocks, epoch step, incentive and dividends from reveal-evidence.txt."""
    text = path.read_text()
    check(f"Epoch-{rnd}" in text, f"reveal-evidence.txt is not about round {rnd}")
    reveals = {}
    for block, ss58 in re.findall(r"^(\d+) \w+ TimelockedWeightsRevealed \(691, (\w+)\)", text, re.M):
        check(ss58 in validator_hotkeys, f"reveal for an unknown hotkey {ss58}")
        reveals[validator_hotkeys[ss58]] = int(block)
    step = re.search(r"^(\d+) \w+ IncentiveAlphaEmittedToMiners", text, re.M)
    check(step is not None, "no epoch step line in reveal-evidence.txt")
    inc = re.search(r"Incentive = \[([\d,]+)\]", text)
    div = re.search(r"Dividends = \[([\d,]+)\]", text)
    check(inc is not None and div is not None, "no Incentive/Dividends in reveal-evidence.txt")
    return {
        "reveals": reveals,
        "epoch_step_block": int(step.group(1)),
        "incentive": [int(x) for x in inc.group(1).split(",")],
        "dividends": [int(x) for x in div.group(1).split(",")],
    }


def scored_at(log_path: Path, rnd: int) -> str:
    """Wall-clock time of the first B= line after the round was issued.

    The log stamps are Pacific time (STATUS.md: scored 00:31:37 PT Dec 14 2026; December is PST).
    """
    lines = log_path.read_text().splitlines()
    start = next((i for i, ln in enumerate(lines) if f"round {rnd}: epoch start" in ln), None)
    check(start is not None, f"{log_path.name} has no 'round {rnd}: epoch start' line")
    for ln in lines[start:]:
        m = re.match(r"(\d{4}-\d\d-\d\d) (\d\d:\d\d:\d\d),\d+ .* B=", ln)
        if m:
            return f"{m.group(1)}T{m.group(2)}-08:00"
    die(f"{log_path.name} has no scoring line after round {rnd} was issued")
    raise AssertionError


def issued_block(log_path: Path, rnd: int) -> int:
    for ln in log_path.read_text().splitlines():
        m = re.search(rf"round {rnd}: epoch start (\d+), issue at block (\d+)", ln)
        if m:
            return int(m.group(2))
    die(f"{log_path.name} has no issue line for round {rnd}")
    raise AssertionError


def build_neurons(snapshot: dict, txs: list[dict]) -> list[dict]:
    reg = {}
    for tx in txs:
        if tx["kind"] == "burned_register" and tx["success"]:
            reg[tx["uid"]] = tx
    neurons = []
    for n in snapshot["neurons"]:
        uid = n["uid"]
        check(uid in ABOUT, f"snapshot has UID {uid}, which this script has no label for")
        role, name, about = ABOUT[uid]
        tx = reg.get(uid)
        registered = None
        if tx is not None:
            check(tx["hotkey"] == n["hotkey"], f"tx.jsonl hotkey for UID {uid} differs from the snapshot")
            check(tx["hotkey_name"] == name, f"tx.jsonl name for UID {uid} is {tx['hotkey_name']!r}, not {name!r}")
            check(int(tx["extrinsic_id"].split("-")[0]) == n["registered_at"],
                  f"UID {uid} registration extrinsic block differs from the snapshot's registered_at")
            registered = tx["extrinsic_id"]
        neurons.append({"uid": uid, "role": role, "name": name, "hotkey": n["hotkey"], "about": about,
                        "registered": registered})
    return neurons


def build_round(rnd: int, kind: str, run_dir: Path, states: list[str], log_name: str,
                snapshot: dict, evidence: dict) -> dict:
    hot_to_uid = {n["hotkey"]: n["uid"] for n in snapshot["neurons"]}
    validator_uids = {hot_to_uid[v] for v in {r["validator"] for s in states
                      for r in read_jsonl(run_dir / s / "verdicts.jsonl") if r["round"] == rnd}}

    verdicts: list[dict] = []
    weights_by_validator: dict[int, dict] = {}
    commitments: list[dict] = []
    for s in states:
        for r in read_jsonl(run_dir / s / "verdicts.jsonl"):
            if r["round"] == rnd:
                verdicts.append(r)
        for w in read_jsonl(run_dir / s / "weights.jsonl"):
            if w["event"] == "config_commitment":
                commitments.append(w)
            elif w["event"] == "set_weights" and w["round"] == rnd and w["scored"]:
                weights_by_validator[hot_to_uid[w["validator"]]] = w
    check(verdicts, f"no verdict records for round {rnd}")
    check(set(weights_by_validator) == validator_uids,
          f"round {rnd}: scored set_weights events for {sorted(weights_by_validator)}, verdicts from {sorted(validator_uids)}")

    # One value each across everything the validators recorded.
    def single(values, what):
        vals = set(values)
        check(len(vals) == 1, f"round {rnd}: {what} differs across records: {sorted(map(str, vals))}")
        return vals.pop()

    checker_version = single((v["checker_version"] for v in verdicts), "checker_version")
    colocated = single((v["colocated"] for v in verdicts), "colocated")
    deadline_block = single((v["deadline_block"] for v in verdicts), "deadline_block")
    config_hash = single((w["config_hash"] for w in weights_by_validator.values()), "config_hash")
    epoch_start = single((w["epoch_start_block"] for w in weights_by_validator.values()), "epoch_start_block")
    burn_uid = single((w["burn_uid"] for w in weights_by_validator.values()), "burn_uid")
    utilisation = single((w["utilisation"] for w in weights_by_validator.values()), "utilisation")
    check(all(w["deadline_block"] == deadline_block for w in weights_by_validator.values()), "deadline differs")
    commit_cfgs = [c for c in commitments if c["success"]]
    cfg = single((json.dumps(c["config"], sort_keys=True) for c in commit_cfgs), "committed config")
    cfg = json.loads(cfg)
    check(all(c["payload"] == f"kober:cfg:{config_hash}" for c in commit_cfgs), "config payload != config_hash")
    check(cfg["checker_version"] == checker_version, "committed checker pin != verdict checker_version")
    threshold, cap = cfg["near_miss_threshold"], cfg["near_miss_cap"]
    check(all(v["status"] == "judged" for v in verdicts), "an unjudged verdict is in the round")

    # Results: one per (validator, miner).
    results = []
    keys = sorted({(hot_to_uid[v["validator"]], v["uid"]) for v in verdicts})
    for vuid, uid in keys:
        mine = [v for v in verdicts if hot_to_uid[v["validator"]] == vuid and v["uid"] == uid]
        check(all(hot_to_uid[v["hotkey"]] == uid for v in mine), f"UID {uid}: verdict hotkey differs from the snapshot")
        best = max(mine, key=lambda v: v["m"])  # first in file order on a tie
        batch = weights_by_validator[vuid]["batch"][str(uid)]
        check(batch is not None, f"validator {vuid} did not score UID {uid} in round {rnd}")
        results.append({
            "uid": uid,
            "validator_uid": vuid,
            "tasks": len(mine),
            "exact": sum(1 for v in mine if v["exact"]),
            "over_pay_line": sum(1 for v in mine if v["m"] >= threshold),
            "best_m": best["m"],
            "best_task": {"task_id": best["task_id"], "tier": best["tier"],
                          "instruction_count": best["instruction_count"]},
            "s_sum": round(sum(v["s"] for v in mine), 6),
            "batch_score": batch,
            "rejects": dict(sorted(Counter(v["reject_reason"] for v in mine if v["reject_reason"]).items())),
        })

    # Weight commits and reveals.
    commits = []
    for vuid in sorted(weights_by_validator):
        w = weights_by_validator[vuid]
        check(vuid in evidence["reveals"], f"no reveal event for validator UID {vuid}")
        chain_w = next(n["weights"] for n in snapshot["neurons"] if n["uid"] == vuid)
        check({str(u): x / 65535 for u, x in chain_w} == {k: v for k, v in w["weights"].items()},
              f"validator {vuid}: revealed weights differ from what it committed")
        commits.append({"validator_uid": vuid, "commit": w["extrinsic"],
                        "reveal_block": evidence["reveals"][vuid], "weights": chain_w})
    check(len(evidence["incentive"]) == len(snapshot["neurons"]), "incentive vector length != neuron count")
    check(snapshot["Incentive"] == evidence["incentive"] and snapshot["Dividends"] == evidence["dividends"],
          "reveal-evidence.txt incentive/dividends differ from the snapshot")

    sample = max(verdicts, key=lambda v: v["m"])
    check(all(len(str(x)) < 400 for x in sample.values() if not isinstance(x, list)),
          "sample verdict has a long field; it may carry source text")

    exact_count = sum(r["exact"] for r in results)
    over = sum(r["over_pay_line"] for r in results)
    best_overall = max(r["best_m"] for r in results)

    caveats = [
        "The miners ran on the validators' own host over loopback (127.0.0.2), because no public miner host "
        "was available. Every verdict record is marked colocated." if colocated else None,
        f"No miner reached the {threshold} pay line (best m {best_overall}), so each validator gave all its "
        f"weight to UID {burn_uid}, the burn UID, and no miner was paid." if over == 0 else None,
        "The committed Season config still carries a placeholder floor F.",
        "One coldkey owns every UID in this run, including both validators and all three miners."
        if len({n["owner_coldkey"] for n in snapshot["neurons"]}) == 1 else None,
    ]

    answer_block = max(v["answer_block"] for v in verdicts)
    return {
        "round": rnd,
        "kind": kind,
        "epoch_start_block": epoch_start,
        "issued_block": issued_block(run_dir / log_name, rnd),
        "answer_block": answer_block,
        "deadline_block": deadline_block,
        "scored_at": scored_at(run_dir / log_name, rnd),
        "colocated": colocated,
        "checker_version": checker_version,
        "config_hash": config_hash,
        "config_commits": sorted(c["extrinsic"] for c in commit_cfgs),
        "near_miss_threshold": threshold,
        "near_miss_cap": cap,
        "verdict_count": len(verdicts),
        "exact_count": exact_count,
        "over_pay_line_count": over,
        "results": results,
        "utilisation": utilisation,
        "burn_uid": burn_uid,
        "commits": commits,
        "epoch_step_block": evidence["epoch_step_block"],
        "incentive": evidence["incentive"],
        "dividends": evidence["dividends"],
        "sample_verdict": sample,
        "caveats": [c for c in caveats if c],
        "sources": [source_path(run_dir, p) for p in (
            *(f"{s}/verdicts.jsonl" for s in states), *(f"{s}/weights.jsonl" for s in states),
            "snapshot-after.json", "reveal-evidence.txt", "tx.jsonl", log_name)],
    }


def assert_status_md(r: dict, status_text: str | None) -> None:
    """Round 122 as STATUS.md states it. Skipped for other rounds."""
    if r["round"] != 122:
        return
    check(r["verdict_count"] == 48 and r["exact_count"] == 0, "round 122: not 48 verdicts / 0 exact")
    best = {x["validator_uid"]: x["best_m"] for x in r["results"] if x["uid"] == 4}
    check(best == {2: 0.656716, 3: 0.803571}, f"floor best m differs from STATUS.md: {best}")
    check(sorted(c["commit"] for c in r["commits"]) == ["8657784-0007", "8657784-0008"], "commit extrinsics")
    check({c["validator_uid"]: c["reveal_block"] for c in r["commits"]} == {2: 8658061, 3: 8658060}, "reveal blocks")
    check((r["epoch_step_block"], r["epoch_start_block"], r["deadline_block"], r["answer_block"])
          == (8658055, 8657695, 8657920, 8657743), "epoch / deadline / answer blocks")
    check(r["incentive"] == [65535, 0, 0, 0, 0, 0, 0] and r["dividends"] == [0, 0, 34056, 31478, 0, 0, 0],
          "incentive / dividends")
    check(r["scored_at"] == "2026-12-14T00:31:37-08:00", "scored time")
    check(all(c["weights"] == [[0, 65535]] for c in r["commits"]), "revealed weights")
    if status_text is not None:
        for needle in ("placeholder floor", "48", "8657784-0008", "8657784-0007", "8658061", "8658060", "34056 31478", "00:31:37"):
            check(needle in status_text, f"STATUS.md no longer mentions {needle!r}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--round", action="append", default=[], metavar="N[:kind]",
                    help="round to (re)build from the records; repeatable; default 122")
    ap.add_argument("--run-dir", type=Path, default=DEFAULT_RUN_DIR)
    ap.add_argument("--state", action="append", default=[], metavar="DIR",
                    help="validator state dir under --run-dir; repeatable; default state-v2 state-v3")
    ap.add_argument("--log", default=DEFAULT_LOG, help="validator log under --run-dir that stamps scoring time")
    ap.add_argument("--featured", type=int, default=122)
    ap.add_argument("--status-md", type=Path, default=Path(__file__).resolve().parents[2] / "STATUS.md")
    ap.add_argument("--out", type=Path, default=OUT)
    args = ap.parse_args()

    requested = dict(parse_round_arg(a) for a in (args.round or ["122"]))
    states = args.state or list(DEFAULT_STATES)
    run_dir: Path = args.run_dir
    snapshot = json.loads((run_dir / "snapshot-after.json").read_text())
    check(snapshot["netuid"] == 691 and snapshot["network"] == "test", "snapshot is not testnet 691")
    txs = read_jsonl(run_dir / "tx.jsonl")
    neurons = build_neurons(snapshot, txs)
    hot_to_uid = {n["hotkey"]: n["uid"] for n in snapshot["neurons"]}
    validator_hotkeys = {h: u for h, u in hot_to_uid.items() if ROLE_OF[u] == "validator"}
    status_text = args.status_md.read_text().replace(",", "") if args.status_md.exists() else None

    prior = json.loads(args.out.read_text()) if args.out.exists() else {}
    kept = {r["round"]: r for r in prior.get("rounds", []) if r["round"] not in requested}
    for rnd, kind in requested.items():
        evidence = read_evidence(run_dir / "reveal-evidence.txt", validator_hotkeys, rnd)
        built = build_round(rnd, kind, run_dir, states, args.log, snapshot, evidence)
        assert_status_md(built, status_text)
        kept[rnd] = built

    state = {
        "network": "test",
        "netuid": snapshot["netuid"],
        "subnet_name": SUBNET_NAME,
        "tempo": snapshot["Tempo"],
        "commit_reveal": snapshot["CommitRevealWeightsEnabled"],
        "snapshot_block": snapshot["block"],
        "neurons": neurons,
        "rounds": [kept[r] for r in sorted(kept)],
        "featured_round": args.featured,
        "match": prior.get("match"),
    }
    check(args.featured in kept, f"featured round {args.featured} is not among the rounds")
    args.out.write_text(json.dumps(state, indent=2, ensure_ascii=False) + "\n")
    print(f"wrote {args.out} ({len(state['rounds'])} round(s): {sorted(kept)})")


if __name__ == "__main__":
    main()
