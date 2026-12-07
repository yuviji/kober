"""Wait for N scored rounds on the running localnet, then capture what they did.

Writes to OUT (default $KOBER_LOCALNET_HOME/evidence):
  summary.json   per-round batch scores, weights, verdict tallies, deadline and
                 duplicate checks, watchdog exits, supervisor restarts
  chain.json     the validator's weights as stored on chain vs its last logged
                 set, and the metagraph's incentive per uid
  rounds.log     the validator's round lines
  replay.txt     scripts/localnet/replay_verdicts.py over every stored round
  relay.txt      scripts/localnet/relay_probe.py

Localnet only. Usage (from subnet/): python ../scripts/localnet/evidence.py ROUNDS [TIMEOUT_S] [AFTER_ROUND]
Only rounds after AFTER_ROUND count and are summarised (a resumed chain keeps its earlier rounds).
"""

import asyncio
import json
import os
import re
import subprocess
import sys
import time
from collections import Counter
from pathlib import Path

import bittensor as bt

HOME = Path(os.environ.get("KOBER_LOCALNET_HOME", Path.home() / ".kober-localnet"))
OUT = Path(os.environ.get("KOBER_EVIDENCE_DIR", HOME / "evidence"))
ENDPOINT = os.environ.get("KOBER_LOCALNET_ENDPOINT", "ws://127.0.0.1:9944")
SCRIPTS = Path(__file__).resolve().parent
NETUID = int((HOME / "netuid").read_text())


def jsonl(path: Path) -> list[dict]:
    return [json.loads(line) for line in path.read_text().splitlines() if line.strip()] if path.exists() else []


def chain_dir() -> Path | None:
    dirs = [p.parent for p in (HOME / "validator").glob("*/weights.jsonl")]
    return max(dirs, key=lambda d: (d / "weights.jsonl").stat().st_mtime) if dirs else None


AFTER = int(sys.argv[3]) if len(sys.argv) > 3 else -1


def sets_of(d: Path) -> list[dict]:
    return [r for r in jsonl(d / "weights.jsonl") if r.get("event") == "set_weights" and r["round"] > AFTER]


def scored_sets(d: Path | None) -> list[dict]:
    return [] if d is None else [r for r in sets_of(d) if r.get("scored") and r.get("success")]


def wait(rounds: int, timeout_s: float) -> Path:
    deadline = time.monotonic() + timeout_s
    while time.monotonic() < deadline:
        d = chain_dir()
        done = scored_sets(d)
        print(f"{time.strftime('%H:%M:%S')} scored rounds: {len(done)}/{rounds}", flush=True)
        if len(done) >= rounds:
            return d
        time.sleep(10)
    raise SystemExit(f"timed out after {timeout_s:.0f}s waiting for {rounds} scored rounds")


def run(*args: str) -> str:
    env = {**os.environ, "BT_NETWORK": ENDPOINT, "BT_FALLBACK_ENDPOINTS": "none", "BT_ARCHIVE_ENDPOINTS": "none"}
    proc = subprocess.run(args, capture_output=True, text=True, env=env)
    return proc.stdout + (f"\n[exit {proc.returncode}]\n{proc.stderr[-2000:]}" if proc.returncode else "")


async def chain_view(validator_uid_of: str) -> dict:
    async with bt.Client(ENDPOINT, fallback_endpoints=[], archive_endpoints=[]) as client:
        block = await client.block()
        mg = await client.subnets.metagraph(NETUID, commitments=False)
        cutoff = await client.query(("SubtensorModule", "ActivityCutoff"), [NETUID])
    me = mg.by_hotkey(validator_uid_of)
    return {
        "block": block,
        "validator_uid": None if me is None else me.uid,
        "activity_cutoff": int(cutoff),
        "incentive": {str(n.uid): round(n.incentive, 6) for n in mg.neurons},
        "dividends": {str(n.uid): round(n.dividends, 6) for n in mg.neurons},
        "permit": {str(n.uid): n.validator_permit for n in mg.neurons},
        "alpha_stake": {str(n.uid): round(n.alpha_stake.alpha, 2) for n in mg.neurons},
        "last_update": {str(n.uid): n.last_update for n in mg.neurons},
    }


def main(rounds: int, timeout_s: float) -> None:
    d = wait(rounds, timeout_s)
    OUT.mkdir(parents=True, exist_ok=True)
    last = scored_sets(d)[-1]
    onchain = run(str(Path(sys.executable).parent / "btcli"), "query", "weights", "--netuid", str(NETUID), "--json")
    view = asyncio.run(chain_view(last["validator"]))
    (OUT / "chain.json").write_text(json.dumps(
        {"logged_round": last["round"], "logged_weights": last["weights"], "btcli_query_weights": onchain, **view},
        indent=1,
    ))

    verdicts = [v for v in jsonl(d / "verdicts.jsonl") if v["round"] > AFTER]
    keys = Counter((v["round"], v["hotkey"], v["task_id"]) for v in verdicts)
    per_round: dict[int, Counter] = {}
    for v in verdicts:
        tag = v["status"] if v["reject_reason"] is None else f"{v['status']}:{v['reject_reason']}"
        if v.get("settled"):
            tag += f" ({v['settled']})"
        per_round.setdefault(v["round"], Counter())[tag] += 1
    sets = sets_of(d)
    log_text = (HOME / "logs" / "validator.log").read_text()
    summary = {
        "chain": d.name,
        "rounds": [
            {k: r.get(k) for k in ("round", "scored", "reason", "epoch_start_block", "block", "deadline_block",
                                   "verdict_lines", "batch", "running", "weights", "success", "extrinsic")}
            for r in sets
        ],
        "after_round": AFTER,
        "deadline_is_epoch_start_plus_225": all(
            r["deadline_block"] == r["epoch_start_block"] + 225 for r in sets
        ),
        "verdict_lines": len(verdicts),
        "duplicate_round_hotkey_task": sum(c > 1 for c in keys.values()),
        "verdicts_by_round": {str(r): dict(c) for r, c in sorted(per_round.items())},
        "verdict_lines_naming_another_chain": sum(v.get("chain") != d.name for v in verdicts),
        "watchdog_exits": log_text.count("exiting for a restart"),
        "supervisor_restarts": log_text.count("[supervisor] exited"),
    }
    (OUT / "summary.json").write_text(json.dumps(summary, indent=1))
    pattern = re.compile(r"round \d+[: ]|not an active validator|exiting for a restart|validator-side fault|past the per-miner cap")
    (OUT / "rounds.log").write_text("".join(line + "\n" for line in log_text.splitlines() if pattern.search(line)))
    (OUT / "replay.txt").write_text(run(sys.executable, str(SCRIPTS / "replay_verdicts.py")))
    (OUT / "relay.txt").write_text(run(sys.executable, str(SCRIPTS / "relay_probe.py"), ENDPOINT, str(NETUID)))
    print(json.dumps({k: summary[k] for k in summary if k not in ("rounds", "verdicts_by_round")}, indent=1))
    print(open(OUT / "chain.json").read())
    print(open(OUT / "replay.txt").read())


if __name__ == "__main__":
    main(int(sys.argv[1]), float(sys.argv[2]) if len(sys.argv) > 2 else 3600)
