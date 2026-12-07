"""Replay verdicts: re-derive each dev task, load the stored source by hash, re-check, compare with the logged line.

Localnet only. Usage (from subnet/): .venv/bin/python ../scripts/localnet/replay_verdicts.py <round> [round ...]
"""
import json
import sys
from pathlib import Path
from kober_subnet.dev.checker import GccExactChecker
from kober_subnet.dev.tasks import DevTaskSource
from kober_subnet.validator import verdict_record
LOCAL = "ws://127.0.0.1:9944"
state = Path.home() / ".kober-localnet/validator"
rounds = {int(r) for r in sys.argv[1:]}
lines = [json.loads(l) for l in (state / "verdicts.jsonl").read_text().splitlines()]
lines = [l for l in lines if l.get("round") in rounds and "object_sha256" in l]
src, chk = DevTaskSource(LOCAL), GccExactChecker(LOCAL)
batches, ok, bad = {}, 0, 0
for l in lines:
    key = (l["hotkey"], l["round"])
    if key not in batches:
        batches[key] = {t.task_id: t for t in src.batch(*key)}
    task = batches[key][l["task_id"]]
    source = None
    if l["source_sha256"]:
        source = (state / "sources" / f"{l['source_sha256']}.c").read_text()
    verdict = chk.check(task, source) if source is not None else None
    rec = verdict_record(task, l["hotkey"], verdict, source) if verdict else None
    same = rec is not None and all(rec[k] == l[k] for k in rec)
    if verdict is None and l["reject_reason"] == "no_answer":
        same = True
    ok += same; bad += not same
    if not same: print("MISMATCH", l, rec)
print(f"rounds {sorted(rounds)}: {ok} verdicts reproduced, {bad} mismatches, from {len(lines)} lines")
