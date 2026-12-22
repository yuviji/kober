"""The Claude Code CLI model with a fake runner: no process is started and nothing is sent."""

from __future__ import annotations

import json
import subprocess
import sys
import time

import pytest

from kober.agent import claude_cli
from kober.agent.claude_cli import CallTimeout, ClaudeCliModel, ModelDeclined
from kober.agent.model import ModelError

SYSTEM = {"role": "system", "content": "rules"}
ASK = {"role": "user", "content": "task"}


def answer(text="```c\nint f;\n```", **extra):
    return 0, json.dumps({"result": text, "total_cost_usd": 0.5, "usage": {
        "input_tokens": 10, "cache_read_input_tokens": 90, "output_tokens": 50,
        "output_tokens_details": {"thinking_tokens": 20}}, **extra}), ""


class Runner:
    def __init__(self, *replies):
        self.replies, self.calls = list(replies), []

    def __call__(self, argv, stdin, timeout, cwd, env):
        self.calls.append({"argv": argv, "stdin": stdin, "timeout": timeout, "env": env})
        r = self.replies.pop(0)
        if isinstance(r, BaseException):
            raise r
        return r

    def flag(self, k, name):
        argv = self.calls[k]["argv"]
        return argv[argv.index(name) + 1] if name in argv else None


@pytest.fixture
def model(tmp_path, monkeypatch):
    monkeypatch.setenv("CLAUDE_CONFIG_DIR", str(tmp_path / "config"))

    def make(*replies, **kw):
        run = Runner(*replies)
        return ClaudeCliModel(runner=run, sleep=lambda s: None, workdir=tmp_path / "cwd", **kw).for_task("t"), run

    return make


def late():
    return subprocess.TimeoutExpired("claude", 1)


def test_a_call_has_no_tools_and_no_api_key_and_costs_nothing(model, monkeypatch):
    for name in ("ANTHROPIC_API_KEY", "XAI_API_KEY", "ANTHROPIC_AUTH_TOKEN"):
        monkeypatch.setenv(name, "secret")
    m, run = model(answer())
    reply = m.complete([SYSTEM, ASK])
    assert (reply.usd, reply.prompt_tokens, reply.completion_tokens, reply.reasoning_tokens) == (0.0, 100, 30, 20)
    assert m.list_price_usd == 0.5  # reported, never charged
    assert run.flag(0, "--tools") == "" and run.flag(0, "--system-prompt") == "rules"
    assert "secret" not in run.calls[0]["env"].values()


def test_the_second_call_resumes_the_session_with_only_the_new_turn(model):
    m, run = model(answer("one"), answer("two"))
    m.complete([SYSTEM, ASK])
    m.complete([SYSTEM, ASK, {"role": "assistant", "content": "one"}, {"role": "user", "content": "diff"}])
    assert run.flag(1, "--resume") == run.flag(0, "--session-id")
    assert run.calls[1]["stdin"] == "diff"


def test_a_failed_resume_sends_the_whole_conversation_in_a_new_session(model):
    m, run = model(answer("one"), (1, "", "no such session"), answer("two"))
    m.complete([SYSTEM, ASK])
    m.complete([SYSTEM, ASK, {"role": "assistant", "content": "one"}, {"role": "user", "content": "diff"}])
    assert run.flag(2, "--resume") is None
    assert all(part in run.calls[2]["stdin"] for part in ("task", "one", "diff"))


def test_a_slow_call_is_asked_again_at_a_lower_effort_for_the_rest_of_the_task(model):
    m, run = model(late(), answer("one"), answer("two"), effort="medium")
    assert m.complete([SYSTEM, ASK]).text == "one"
    m.complete([SYSTEM, ASK, {"role": "assistant", "content": "one"}, {"role": "user", "content": "diff"}])
    assert [run.flag(k, "--effort") for k in range(3)] == ["medium", "low", "low"]
    assert run.flag(1, "--resume") is None and run.calls[1]["stdin"] == "task"


def test_the_lower_effort_stays_with_its_task(model):
    m, _ = model(late(), answer(), effort="medium")
    task = m.for_task("a")
    task.complete([SYSTEM, ASK])
    assert (task.effort, m.effort, m.for_task("b").effort) == ("low", "medium", "medium")


def test_a_slow_call_at_the_lowest_effort_ends_the_task(model):
    m, run = model(late(), effort="low")
    with pytest.raises(CallTimeout):
        m.complete([SYSTEM, ASK])
    assert len(run.calls) == 1


def test_no_call_outlives_the_deadline_or_starts_just_before_it(model):
    m, run = model(answer(), call_seconds=500.0)
    m.deadline = time.monotonic() + 60
    m.complete([SYSTEM, ASK])
    assert run.calls[0]["timeout"] <= 60
    m.deadline = time.monotonic() + claude_cli.MIN_CALL_SECONDS - 1
    with pytest.raises(CallTimeout):
        m.complete([SYSTEM, ASK])
    assert len(run.calls) == 1


def test_errors_are_retried_and_then_reported(model):
    bad = (1, json.dumps({"is_error": True, "subtype": "error", "result": "overloaded"}), "")
    m, run = model(bad, answer("ok"))
    assert m.complete([SYSTEM, ASK]).text == "ok"
    m, run = model(bad, bad, retries=2)
    with pytest.raises(ModelError, match="overloaded"):
        m.complete([SYSTEM, ASK])


def test_a_declined_task_is_not_asked_again(model):
    m, run = model(answer("no", stop_reason="refusal"))
    with pytest.raises(ModelDeclined):
        m.complete([SYSTEM, ASK])
    assert len(run.calls) == 1


def transcript(tmp_path, *events):
    """A runner step that writes the session's transcript as the CLI does, then runs out of time."""
    def write(argv):
        f = tmp_path / "config" / "projects" / "p" / f"{argv[-1]}.jsonl"
        f.parent.mkdir(parents=True, exist_ok=True)
        f.write_text("".join(json.dumps(e) + "\n" for e in events))
    return write


STOP = {"type": "system", "content": "safeguards stopped the response above"}


@pytest.mark.parametrize("events, declined", [
    ([{"type": "user"}, STOP, {"type": "user", "isMeta": True}], True),
    ([{"type": "user"}, {"type": "assistant", "message": {"stop_reason": "refusal"}}], True),
    ([{"type": "user"}, STOP, {"type": "user"}], False),  # stopped in an earlier turn, which was then answered
    ([{"type": "user", "message": {"content": "safeguards stopped"}}], False),
])
def test_a_stopped_reply_that_runs_out_of_time_is_not_asked_again(model, tmp_path, events, declined):
    m, run = model(answer(), effort="medium")
    write, real = transcript(tmp_path, *events), m.runner

    def slow_once(argv, *rest):
        if not run.calls:
            run.calls.append({"argv": argv})
            write(argv)
            raise late()
        return real(argv, *rest)

    m.runner = slow_once
    if declined:
        with pytest.raises(ModelDeclined):
            m.complete([SYSTEM, ASK])
        assert (len(run.calls), m.safety_stops) == (1, 1)
    else:
        assert m.complete([SYSTEM, ASK]).text
        assert (len(run.calls), m.safety_stops) == (2, 0)


def test_a_reply_that_follows_a_stop_is_used_and_counted(model):
    m, _ = model(answer(safety_stops=[{"category": "x"}]))
    assert "int f" in m.complete([SYSTEM, ASK]).text and m.safety_stops == 1
    m, _ = model(answer("sorry", safety_stops=[{"category": "x"}]))
    with pytest.raises(ModelDeclined):
        m.complete([SYSTEM, ASK])


def test_close_deletes_the_session_transcript(model, tmp_path):
    m, _ = model(answer())
    m.complete([SYSTEM, ASK])
    log = tmp_path / "config" / "projects" / "p" / f"{m.session}.jsonl"
    log.parent.mkdir(parents=True)
    log.write_text("{}")
    m.close()
    assert not log.exists() and m.session is None


def test_an_unknown_effort_is_refused():
    with pytest.raises(ModelError):
        ClaudeCliModel(effort="turbo")


def test_a_timeout_stops_the_whole_process_group():
    t = time.monotonic()
    with pytest.raises(subprocess.TimeoutExpired):
        claude_cli._run([sys.executable, "-c", "import subprocess; subprocess.run(['sleep', '30'])"], "", 0.5, "/tmp", {})
    assert time.monotonic() - t < 10
