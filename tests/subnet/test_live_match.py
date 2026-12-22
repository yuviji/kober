"""The exact match published from testnet round 277 is what the validator judged, and still checks out."""

from __future__ import annotations

import hashlib
import json
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
MATCH = ROOT / "docs" / "testnet-match-277"
TASK = json.loads((MATCH / "task.json").read_text())


def test_files_are_the_ones_in_the_verdict_record():
    record = json.loads((ROOT / "docs" / "testnet-opus-round.json").read_text())
    (v,) = [v for val in record["validators"] for v in val["miners"]["4"]["verdicts"] if v["task_id"] == TASK["task_id"]]
    assert v["exact"] is True and v["m"] == 1.0
    assert hashlib.sha256((MATCH / "recovered.c").read_bytes()).hexdigest() == v["source_sha256"]
    assert hashlib.sha256((MATCH / "target.o").read_bytes()).hexdigest() == v["object_sha256"]


def test_the_checker_still_calls_it_exact():
    from kober.checker import check
    from kober.checker.toolchain import ToolchainError

    try:
        v = check((MATCH / "target.o").read_bytes(), TASK["symbol"], (MATCH / "recovered.c").read_text(), TASK["tier"],
                  context_header=(MATCH / "context.h").read_text(), task_id=TASK["task_id"])
    except ToolchainError as exc:
        pytest.skip(f"no pinned toolchain here: {exc}")
    assert v.exact and v.m == 1.0
