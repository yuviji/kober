"""The agent miner strategy: ScriptedModel end to end on a real sample task, the ledger, the CLI. $0, no network."""

from __future__ import annotations

import base64
import io
import json
import logging
import shutil
import urllib.request
from pathlib import Path

import pytest
from kober_subnet.miner import main as miner_main
from kober_subnet.miners import agent as agent_mod
from kober_subnet.miners.strategy import open_strategy
from kober_subnet.protocol import TaskRequest

from kober.agent import AgentBudget, AgentMiner, ScriptedModel, SpendLedger
from kober.agent.budget import BudgetExceeded
from kober.floor.task import FloorTask

ROOT = Path(__file__).resolve().parents[2]
SAMPLES = ROOT / "corpus" / "sample-tasks"
FAKE_KEY = "xai-TESTKEY0123456789"


def pinned_gcc_ready() -> bool:
    if shutil.which("bwrap") is None:
        return False
    try:
        from kober.checker.toolchain import default_dir, host_toolchain

        host_toolchain()
    except Exception:
        return False
    return (default_dir() / "root" / ".kober-toolchain.json").is_file()


needs_gcc = pytest.mark.skipif(not pinned_gcc_ready(), reason="pinned GCC 13 toolchain is not available")


def smallest_task_dir() -> Path:
    dirs = [d for d in SAMPLES.iterdir() if (d / "task.json").is_file()]
    return min(dirs, key=lambda d: (json.loads((d / "task.json").read_text())["n_insns"], d.name))


def request_for(d: Path) -> TaskRequest:
    t = FloorTask.from_dir(d)
    return TaskRequest(task_id=t.task_id, round=0, object_b64=base64.b64encode(t.object).decode(), symbol=t.symbol,
                       tier=t.tier, flags=("-O2",), context_header=t.context_header, deadline_block=0)


def secret_reply(d: Path) -> str:
    return "Here you go.\n```c\n" + (d / "secret.c").read_text() + "```\n"


@needs_gcc
def test_scripted_model_matches_the_task_exactly():
    d = smallest_task_dir()
    res = AgentMiner(ScriptedModel([secret_reply(d)]), AgentBudget(rounds=3)).solve(FloorTask.from_dir(d))
    assert res.exact and res.m == 1.0 and res.stage == "model:0" and res.rounds == 1
    assert res.reject_reason is None


@needs_gcc
def test_wrong_answer_gets_a_diff_back_then_the_fix_matches():
    d = smallest_task_dir()
    t = FloorTask.from_dir(d)
    wrong = f'```c\n#include "context.h"\n{_prototype(d)}\n{{\n    return 0;\n}}\n```'
    model = ScriptedModel([wrong, secret_reply(d)])
    res = AgentMiner(model, AgentBudget(rounds=3, climb_evals=0)).solve(t)
    assert res.exact and res.rounds == 2
    second_prompt = model.calls[1][-1]["content"]
    assert second_prompt.startswith("Compiled. Edit similarity =") and "```diff" in second_prompt
    assert res.trace[0]["m"] is not None and res.trace[0]["m"] < 0.9


def _prototype(d: Path) -> str:
    sym = json.loads((d / "task.json").read_text())["symbol"]
    for line in (d / "context.h").read_text().splitlines():
        if f" {sym}(" in line and line.endswith(";") and not line.startswith("static"):
            return line[:-1]
    raise AssertionError("no prototype")


@needs_gcc
def test_strategy_answers_and_logs_without_prompt_or_key(tmp_path, caplog, monkeypatch):
    monkeypatch.setenv("XAI_API_KEY", FAKE_KEY)
    d = smallest_task_dir()
    ledger = SpendLedger(tmp_path / "spend.json", 1.0)
    miner = AgentMiner(ScriptedModel([secret_reply(d)]), AgentBudget(rounds=2))
    strat = agent_mod.AgentStrategy(miner, ledger, tmp_path / "results.jsonl", parallel=1)
    with caplog.at_level(logging.INFO):
        source = strat.solve(request_for(d), "hk")
    assert source == (d / "secret.c").read_text().strip() + "\n"
    row = json.loads((tmp_path / "results.jsonl").read_text().splitlines()[0])
    assert row["exact"] is True and row["fell_back_to_floor"] is False and row["rounds"] == 1
    blob = json.dumps(row) + caplog.text
    assert FAKE_KEY not in blob and "#include" not in blob and "context.h" not in blob


class DeadModel:
    name = "dead"

    def complete(self, messages):
        raise BudgetExceeded("cap")


def test_budget_exhausted_falls_back_to_the_floor_miner(tmp_path):
    d = smallest_task_dir()
    sentinel = "int fn_floor(void) { return 7; }\n"

    class FakeFloor:
        calls = 0

        def solve(self, task, hotkey):
            FakeFloor.calls += 1
            return sentinel

    strat = agent_mod.AgentStrategy(AgentMiner(DeadModel(), AgentBudget(rounds=2)), SpendLedger(tmp_path / "s.json", 1.0),
                                    tmp_path / "r.jsonl", parallel=1, floor=FakeFloor())
    assert strat.solve(request_for(d), "hk") == sentinel and FakeFloor.calls == 1
    row = json.loads((tmp_path / "r.jsonl").read_text())
    assert row["fell_back_to_floor"] is True and row["error"].startswith("BudgetExceeded")


def test_real_model_over_cap_sends_no_request(tmp_path, monkeypatch):
    monkeypatch.setenv("XAI_API_KEY", FAKE_KEY)
    sent = []
    monkeypatch.setattr(urllib.request, "urlopen", lambda *a, **k: sent.append(a) or io.BytesIO(b"{}"))
    d = smallest_task_dir()
    strat = agent_mod.build_strategy(model="grok-4.7", max_usd=0.0001, spend_file=str(tmp_path / "s.json"),
                                     results_path=str(tmp_path / "r.jsonl"), parallel=1)

    class FakeFloor:
        def solve(self, task, hotkey):
            return "int x;\n"

    strat._floor = FakeFloor()
    assert strat.solve(request_for(d), "hk") == "int x;\n"
    assert sent == []


def test_open_strategy_passes_options_only_where_accepted(tmp_path):
    module, strat = open_strategy("agent", model="grok-4.6", max_usd=0.5, spend_file=str(tmp_path / "s.json"),
                                  reasoning_effort="low", results_path=None)
    assert module is agent_mod and strat.miner.model.name == "grok-4.6" and strat.miner.model.reasoning_effort == "low"
    assert strat.ledger.cap_usd == 0.5
    for name in ("null", "llm_stub", "baseline", "floor", "llm"):  # existing strategies ignore the agent's options
        _, s = open_strategy(name, model="grok-4.7", max_usd=1.0, spend_file=str(tmp_path / "x.json"))
        assert hasattr(s, "solve")


def test_agent_strategy_needs_a_cap(tmp_path, monkeypatch):
    monkeypatch.delenv("KOBER_LLM_MAX_USD", raising=False)
    with pytest.raises(ValueError):
        open_strategy("agent", spend_file=str(tmp_path / "none.json"))
    monkeypatch.setenv("KOBER_LLM_MAX_USD", "0.25")
    _, s = open_strategy("agent", spend_file=str(tmp_path / "none.json"))
    assert s.ledger.cap_usd == 0.25


def test_miner_cli_parses_agent_flags():
    from kober_subnet.miner import build_parser

    base = ["--strategy", "agent", "--wallet", "w", "--netuid", "1", "--port", "9"]
    a = build_parser().parse_args(base + ["--model", "grok-4.6", "--max-usd", "2.5", "--spend-file", "/tmp/x.json",
                                          "--reasoning-effort", "low"])
    assert (a.model, a.max_usd, a.spend_file, a.reasoning_effort) == ("grok-4.6", 2.5, "/tmp/x.json", "low")
    d = build_parser().parse_args(base)
    assert (d.model, d.max_usd, d.spend_file, d.reasoning_effort) == (None, None, None, None)  # each strategy has its own default model


def test_miner_cli_args_reach_open_strategy(monkeypatch, tmp_path):
    import argparse
    import asyncio

    captured = {}

    def fake_open(name, **options):
        captured.update(name=name, **options)
        raise SystemExit("stop")

    monkeypatch.setattr("kober_subnet.miner.open_strategy", fake_open)
    args = argparse.Namespace(strategy="agent", wallet="w", hotkey="default", model="grok-4.7", max_usd=2.5,
                              spend_file="/tmp/x.json", reasoning_effort="low")
    monkeypatch.setattr("kober_subnet.miner.bt.Wallet", lambda *a, **k: object())
    with pytest.raises(SystemExit):
        asyncio.run(__import__("kober_subnet.miner", fromlist=["run"]).run(args))
    assert captured == {"name": "agent", "model": "grok-4.7", "max_usd": 2.5, "spend_file": "/tmp/x.json",
                        "reasoning_effort": "low"}
