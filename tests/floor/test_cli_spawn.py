"""The CLI end to end with the spawn worker pool, on one real sample task (builds one tier's corpus index)."""

import json
import subprocess
import sys
from pathlib import Path

import pytest

SAMPLES = Path(__file__).resolve().parents[2] / "corpus" / "sample-tasks"


@pytest.mark.slow
def test_run_with_spawned_workers_writes_a_labelled_report_and_resumes(tmp_path):
    task = sorted(p for p in SAMPLES.iterdir() if (p / "task.json").exists())[0]
    tasks = tmp_path / "tasks"
    tasks.mkdir()
    for f in ("task.json", "target.o", "context.h"):
        (tasks / task.name).mkdir(exist_ok=True)
        (tasks / task.name / f).write_bytes((task / f).read_bytes())
    (tasks / "index.json").write_text(json.dumps({"tasks": [{"task_id": json.loads((task / "task.json").read_text())["task_id"]}]}))
    out = tmp_path / "r.json"
    cmd = [sys.executable, "-m", "kober.floor.run", "--tasks", str(tasks), "--out", str(out), "--workers", "2",
           "--permute-evals", "5", "--stall-restart", "3", "--limit", "1"]
    subprocess.run(cmd, check=True, capture_output=True, text=True, timeout=900)
    rep = json.loads(out.read_text())
    assert rep["tasks"] == 1 and rep["of_record"] is False and rep["distribution"] == "gated"
    assert "F" not in rep["floor"] and "floor_score" in rep["floor"]
    first = rep["rows"][0]["seconds"]
    again = subprocess.run(cmd, check=True, capture_output=True, text=True, timeout=300)
    assert json.loads(out.read_text())["rows"][0]["seconds"] == first  # resumed, not recomputed
    assert len(list(tmp_path.glob("r.*.rows.jsonl"))) == 1 and again.returncode == 0
