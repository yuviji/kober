"""The CLI end to end with the spawn worker pool, on the four-unit corpus (seconds)."""

import json
import subprocess
import sys

import pytest
from test_real_compile import SYMBOL, TIER

from kober.floor.budget import Budget
from kober.floor.retrieve import rename_function
from kober.floor.run import rows_tag
from kober.taskgen.toolchain import Toolchain

pytestmark = pytest.mark.realcompile


def make_tasks(mini, tmp_path):
    tc, tasks = Toolchain(), tmp_path / "tasks"
    ids = []
    for i, unit in enumerate(mini.units[:2]):
        obj = tc.compile(rename_function(unit.text, unit.function, SYMBOL), TIER)
        tid = f"cli-{i}"
        d = tasks / tid
        d.mkdir(parents=True)
        (d / "target.o").write_bytes(obj)
        (d / "context.h").write_text("")
        (d / "task.json").write_text(json.dumps({
            "task_id": tid, "symbol": SYMBOL, "tier": TIER, "object_file": "target.o",
            "context_header_file": "context.h", "n_insns": tc.image(obj, SYMBOL).n_insns, "helpers": []}))
        ids.append(tid)
    (tasks / "index.json").write_text(json.dumps({"tasks": [{"task_id": t} for t in ids]}))
    return tasks


def test_run_with_spawned_workers_writes_a_labelled_report_and_resumes(mini, tmp_path):
    tasks, out = make_tasks(mini, tmp_path), tmp_path / "r.json"
    cmd = [sys.executable, "-m", "kober.floor.run", "--tasks", str(tasks), "--out", str(out), "--workers", "2",
           "--corpus", str(mini.root), "--permute-evals", "5", "--stall-restart", "3"]
    subprocess.run(cmd, check=True, capture_output=True, text=True, timeout=300)
    rep = json.loads(out.read_text())
    assert rep["tasks"] == 2 and rep["exact"] == 2 and rep["of_record"] is False and rep["distribution"] == "gated"
    assert "F" not in rep["floor"] and "floor_score" in rep["floor"]
    first = [r["seconds"] for r in rep["rows"]]
    subprocess.run(cmd, check=True, capture_output=True, text=True, timeout=300)
    assert [r["seconds"] for r in json.loads(out.read_text())["rows"]] == first  # resumed, not recomputed
    assert len(list(tmp_path.glob("r.*.rows.jsonl"))) == 1


def test_the_rows_file_tag_changes_with_the_commit_and_the_floor_version(monkeypatch):
    from kober.floor import run

    base = rows_tag(Budget())
    monkeypatch.setattr(run, "_git", lambda *a: "0" * 40)
    other_commit = rows_tag(Budget())
    monkeypatch.setattr(run, "FLOOR_VERSION", "kober-floor/2")
    assert len({base, other_commit, rows_tag(Budget())}) == 3
    assert rows_tag(Budget()) == rows_tag(Budget())
