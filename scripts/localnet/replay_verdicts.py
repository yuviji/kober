"""Replay verdicts from the validator's log and stored answers, and check who sent each answer.

For every verdict line of the chosen rounds:
- no_answer: nothing was received, so no source may be logged;
- too_large: decided by size before the checker; only the hash is logged;
- late: decided by chain block; the stored source must hash to the logged digest;
- anything else: re-derive the dev task, load the stored source by hash,
  re-check it and rebuild the record, which must equal the logged one.
Every stored answer is also checked against the miner-signed response it came
in (`link.audit_response`): the signature must verify for the line's hotkey
and the response must carry exactly that source for that task.

Lines a not-judged first check settled ("settled": retried, over_cap,
fault_follows_submission) are tallied by how they were settled; a retried one
is re-checked like any other.

Localnet only. Usage (from subnet/):
  .venv/bin/python ../scripts/localnet/replay_verdicts.py [round ...]
With no rounds, replays every round whose sources are still stored. The state
is the validator's per-chain directory (<state>/<genesis>-<netuid>-<registered
block>), the most recently written one unless KOBER_CHAIN_STATE names it.
"""

import hashlib
import json
import os
import sys
from collections import Counter
from pathlib import Path

from kober_subnet.dev.checker import GccExactChecker
from kober_subnet.dev.tasks import DevTaskSource
from kober_subnet.link import audit_response
from kober_subnet.validator import SourceStore, verdict_record

LOCAL = "ws://127.0.0.1:9944"

root = Path.home() / ".kober-localnet/validator"
if os.environ.get("KOBER_CHAIN_STATE"):
    state = Path(os.environ["KOBER_CHAIN_STATE"])
else:
    state = max((p.parent for p in root.glob("*/verdicts.jsonl")), key=lambda d: (d / "verdicts.jsonl").stat().st_mtime)
print(f"state: {state}")
store = SourceStore(state / "sources", keep_rounds=0)
if sys.argv[1:]:
    rounds = {int(r) for r in sys.argv[1:]}
else:
    rounds = {int(d.name[1:]) for d in store.root.glob("r*") if d.name[1:].isdigit()}
lines = [json.loads(l) for l in (state / "verdicts.jsonl").read_text().splitlines()]
lines = [l for l in lines if l.get("round") in rounds and "object_sha256" in l]
src, chk = DevTaskSource(LOCAL), GccExactChecker(LOCAL)
batches: dict = {}
tally: Counter = Counter()


def problem(kind: str, line: dict, detail) -> None:
    tally["mismatch"] += 1
    print("MISMATCH", kind, line["round"], line["uid"], line["task_id"], detail)


def load_source(line: dict) -> str | None:
    path = store.source_path(line["round"], line["source_sha256"])
    if not path.exists():
        problem("source missing", line, path)
        return None
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != line["source_sha256"]:
        problem("source hash", line, path)
        return None
    return data.decode()


def audit(line: dict, source: str) -> None:
    digest = line.get("response_sha256")
    if digest is None:
        tally["unsigned (logged before responses were kept)"] += 1
        return
    resp = json.loads((store.root / f"r{line['round']}" / f"resp-{digest}.json").read_text())
    body = resp["body"].encode()
    signed = audit_response(resp["headers"], body, line["hotkey"], line["validator"])
    carried = json.loads(body)["answers"].get(line["task_id"]) == source
    if signed and carried and hashlib.sha256(body).hexdigest() == digest:
        tally["signature verified"] += 1
    else:
        problem("signature", line, {"signed": signed, "carries_source": carried})


for line in lines:
    reason, status, settled = line["reject_reason"], line.get("status", "judged"), line.get("settled")
    if reason == "no_answer":
        if line["source_sha256"] is None:
            tally["no_answer"] += 1
        else:
            problem("no_answer with a source", line, line["source_sha256"])
        continue
    if reason == "too_large":
        tally["too_large (hash only)"] += 1
        continue
    source = load_source(line)
    if source is None:
        continue
    audit(line, source)
    if reason == "late":
        tally["late (source kept)"] += 1
        continue
    key = (line["hotkey"], line["round"])
    if key not in batches:
        batches[key] = {t.task_id: t for t in src.batch(*key)}
    task = batches[key][line["task_id"]]
    rec = verdict_record(task, line["hotkey"], chk.check(task, source), source)
    logged = {**line, "status": status, "settled": None}
    diff = {k: (logged.get(k), rec[k]) for k in rec if logged.get(k) != rec[k]}
    if status == "not_judged":
        tally["not_judged, re-checked now as " + rec["status"]] += 1
    elif settled in ("over_cap", "fault_follows_submission"):
        tally[f"settled {settled}, re-checked now as {rec['status']} exact={rec['exact']}"] += 1
    elif diff:
        problem("verdict", line, diff)
    else:
        tally["re-checked, identical"] += 1

print(f"rounds {sorted(rounds)}: {len(lines)} lines")
for kind, n in sorted(tally.items()):
    print(f"  {kind}: {n}")
sys.exit(1 if tally["mismatch"] else 0)
