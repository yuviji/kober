"""The Claude Code CLI miner as a subnet strategy: wiring, the batch clock, the floor fallback. No CLI call, no network."""

from __future__ import annotations

import json
import subprocess
from pathlib import Path

import pytest
from kober_subnet.miner import build_parser
from kober_subnet.miners import claude as claude_mod
from kober_subnet.miners.strategy import open_strategy
from kober_subnet.protocol import TaskRequest

from kober.agent.claude_cli import ClaudeCliModel
from kober.agent.miner import AgentBudget, AgentResult

ROOT = Path(__file__).resolve().parents[2]
ANSWER = "int fn_x(void) { return 1; }\n"


def request_for(task_id: str = "t1", deadline: int = 225) -> TaskRequest:
    return TaskRequest(task_id=task_id, round=0, object_b64="", symbol="fn_x", tier="O2", flags=("-O2",),
                       context_header="", deadline_block=deadline)


def result(**kw) -> AgentResult:
    row = dict(task_id="t1", source=ANSWER, exact=True, m=1.0, stage="model:0", rounds=1, evals=1, usd=0.0,
               prompt_tokens=1, completion_tokens=1, trace=[{"round": 0, "m": 1.0, "source": "secret"}])
    return AgentResult(**{**row, **kw})


class FakeMiner:
    model = type("M", (), {"name": "claude-opus-5-6"})()
    budget = AgentBudget(max_seconds=480.0, polish_seconds=45.0)

    def __init__(self, res: AgentResult):
        self.res, self.limits = res, []

    def solve(self, task, max_seconds=None):
        self.limits.append(max_seconds)
        return self.res


class FakeFloor:
    def solve(self, task, hotkey):
        return "int floor;\n"


def strategy(tmp_path, res, clock=lambda: 0.0):
    miner = FakeMiner(res)
    return miner, claude_mod.ClaudeStrategy(miner, tmp_path / "r.jsonl", 1, FakeFloor(), clock=clock)


def only_row(tmp_path) -> dict:
    (row,) = [json.loads(x) for x in (tmp_path / "r.jsonl").read_text().splitlines()]
    return row


def test_open_strategy_builds_the_subscription_model_without_a_key_or_a_cap(monkeypatch):
    for k in ("XAI_API_KEY", "ANTHROPIC_API_KEY", "KOBER_LLM_MAX_USD"):
        monkeypatch.delenv(k, raising=False)
    monkeypatch.setenv("KOBER_AGENT_MAX_SECONDS", "330")
    monkeypatch.setenv("KOBER_AGENT_PARALLEL", "3")
    a = build_parser().parse_args(["--strategy", "claude", "--wallet", "w", "--netuid", "1", "--port", "9"])
    _, s = open_strategy(a.strategy, model=a.model, max_usd=a.max_usd, spend_file=a.spend_file,
                         reasoning_effort=a.reasoning_effort)
    assert isinstance(s.miner.model, ClaudeCliModel) and s.miner.model.name == "claude-opus-5-6"
    assert s.ledger is None and s.parallel == 3
    assert s.miner.budget.max_seconds == 330 and s.miner.budget.polish_seconds > 0 and s.miner.polisher is not None


def test_answer_is_the_agents_and_the_row_holds_no_source(tmp_path):
    _, s = strategy(tmp_path, result())
    assert s.solve(request_for(), "hk") == ANSWER
    row = only_row(tmp_path)
    assert row["model"] == "claude-opus-5-6" and row["usd"] == 0.0 and row["fell_back_to_floor"] is False
    assert row["trace"] == [{"round": 0, "m": 1.0}]
    assert "fn_x" not in json.dumps(row) and "secret" not in json.dumps(row)


def test_declined_task_goes_to_the_floor_miner_and_is_recorded_as_such(tmp_path):
    declined = result(source="", exact=False, m=0.0, stage="none", rounds=0, error="ModelDeclined: x")
    miner, s = strategy(tmp_path, declined)
    assert s.solve(request_for(), "hk") == "int floor;\n"
    row = only_row(tmp_path)
    assert row["fell_back_to_floor"] is True and row["error"].startswith("ModelDeclined")
    assert len(miner.limits) == 1  # never asked again


def test_the_batch_clock_shortens_then_skips_late_tasks_and_restarts_per_deadline(tmp_path):
    now = [100.0]
    miner, s = strategy(tmp_path, result(), clock=lambda: now[0])
    s.solve(request_for("a"), "hk")
    now[0] += 2000
    s.solve(request_for("b"), "hk")
    now[0] += 330
    assert s.solve(request_for("c"), "hk") == "int floor;\n"
    s.solve(request_for("d", deadline=585), "hk")
    assert miner.limits == [2355.0, 355.0, 2355.0]


@pytest.mark.parametrize("name,keeps_keys", [("claude", False), ("floor", False), ("agent", True)])
def test_start_script_drops_paid_keys_unless_the_strategy_is_metered(tmp_path, name, keeps_keys):
    """Run start-miners.sh against a fake tmux and read the command it would start for UID 4."""
    log, fake = tmp_path / "cmds", tmp_path / "tmux"
    fake.write_text(f'#!/bin/sh\n[ "$1" = has-session ] && exit 1\nprintf "%s\\n" "$5" >> {log}\n')
    fake.chmod(0o755)
    subprocess.run([str(ROOT / "scripts/testnet/start-miners.sh")], check=True, capture_output=True,
                   env={"PATH": f"{tmp_path}:/usr/bin:/bin", "HOME": str(tmp_path), "KOBER_FLOOR_STRATEGY": name})
    text = log.read_text()
    uid4 = text.split("--hotkey miner-floor")[0]
    assert f"--strategy {name}" in uid4 and ("-u XAI_API_KEY" in uid4) is not keeps_keys
    assert text.count("-u XAI_API_KEY") == (2 if keeps_keys else 3)
