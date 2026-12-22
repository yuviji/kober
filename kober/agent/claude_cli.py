"""Claude through the Claude Code CLI (`claude -p`), on the operator's own subscription login. No API key, no per-call bill.

One task is one CLI session: the first call sends the whole prompt, later calls resume the session and send only the
new turns, so the model keeps its earlier attempts and its own reasoning about them. If a session cannot be resumed the
whole conversation is sent again in a new one. A call that reaches its time limit is stopped and asked again one effort
level lower, so one long think cannot use up the task's time.

The service's safety checks stop some replies (the corpus holds cryptography, which they flag). The CLI then goes on once by
itself, and what it returns is used if it holds an answer. If it does not, or time runs out first, the task counts as
declined: it is never asked again, reworded or not, and the caller answers it without a model.

The child process gets no tools (`--tools ""`), an empty working directory, no settings, no MCP servers and a
whitelisted environment. It sees the prompt and nothing else on this machine, and an API key exported in the parent
(`ANTHROPIC_API_KEY`, `XAI_API_KEY`, ...) never reaches it, so it cannot fall back to metered billing.
"""

from __future__ import annotations

import contextlib
import dataclasses
import json
import logging
import os
import signal
import subprocess
import time
import uuid
from collections.abc import Callable, Sequence
from dataclasses import dataclass, field
from pathlib import Path

from kober.agent.model import ModelError, ModelReply

DEFAULT_MODEL = "claude-opus-5-6"
EFFORTS = ("low", "medium", "high", "xhigh", "max")
ENV_KEPT = ("HOME", "PATH", "USER", "LOGNAME", "LANG", "LC_ALL", "TERM", "TMPDIR", "XDG_CONFIG_HOME", "CLAUDE_CONFIG_DIR",
            "HTTPS_PROXY", "HTTP_PROXY", "NO_PROXY", "SSL_CERT_FILE", "NODE_EXTRA_CA_CERTS")
MIN_CALL_SECONDS = 20.0  # less time than this left before the deadline: do not start a call
log = logging.getLogger("kober.agent.claude")

# (argv, stdin, timeout, cwd, env) -> (exit status, stdout, stderr); raises subprocess.TimeoutExpired
Runner = Callable[[list[str], str, float, str, dict], tuple[int, str, str]]


class ModelDeclined(ModelError):
    """The service or the model declined the request. It is not asked again: the task goes to the floor miner."""


class CallTimeout(ModelError):
    """The CLI was stopped at its time limit, and no lower effort or no time is left to ask again."""


def _run(argv: list[str], stdin: str, timeout: float, cwd: str, env: dict) -> tuple[int, str, str]:
    """`subprocess.run` in its own process group, so a timeout stops the CLI and anything it started."""
    p = subprocess.Popen(argv, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
                         cwd=cwd, env=env, start_new_session=True)
    try:
        out, err = p.communicate(stdin, timeout=timeout)
    except BaseException:
        with contextlib.suppress(ProcessLookupError):
            os.killpg(p.pid, signal.SIGKILL)
        p.communicate()
        raise
    return p.returncode, out, err


def default_workdir() -> Path:
    base = os.environ.get("XDG_CACHE_HOME") or Path.home() / ".cache"
    return Path(base) / "kober" / "claude-cwd"


@dataclass
class ClaudeCliModel:
    """`ChatModel` over `claude -p`. Use one instance per task (`for_task`); an instance holds one session."""

    name: str = DEFAULT_MODEL
    effort: str = "medium"  # high spent whole tasks on one reply; low is no faster per round and less exact
    call_seconds: float = 240.0  # one CLI call, retries not included
    retries: int = 4  # tries per call when the CLI or the service fails
    binary: str = "claude"
    workdir: Path | None = None
    deadline: float | None = None  # time.monotonic() after which no call may still be running
    task_id: str = ""
    runner: Runner = field(default=_run, repr=False)
    sleep: Callable[[float], None] = field(default=time.sleep, repr=False)
    session: str | None = field(default=None, repr=False)
    sent: list[dict] = field(default_factory=list, repr=False)  # the conversation the session already holds
    safety_stops: int = 0  # replies the service stopped in this task
    list_price_usd: float = 0.0  # what the CLI says these tokens would cost on the metered API; not charged

    def __post_init__(self) -> None:
        if self.effort not in EFFORTS:
            raise ModelError(f"effort must be one of {', '.join(EFFORTS)}")

    def for_task(self, task_id: str) -> ClaudeCliModel:
        return dataclasses.replace(self, task_id=task_id, session=None, sent=[], safety_stops=0, list_price_usd=0.0)

    def _env(self) -> dict:
        return {k: os.environ[k] for k in ENV_KEPT if k in os.environ}

    def _cwd(self) -> str:
        d = Path(self.workdir) if self.workdir else default_workdir()
        d.mkdir(parents=True, exist_ok=True)
        return str(d)

    def _argv(self, system: str, session: str, resume: bool) -> list[str]:
        argv = [self.binary, "-p", "--model", self.name, "--effort", self.effort, "--tools", "", "--output-format", "json",
                "--setting-sources", "", "--strict-mcp-config", "--disable-slash-commands"]
        if system:
            argv += ["--system-prompt", system]
        return argv + (["--resume", session] if resume else ["--session-id", session])

    def _time_left(self) -> float:
        return self.call_seconds if self.deadline is None else min(self.call_seconds, self.deadline - time.monotonic())

    def complete(self, messages: Sequence[dict]) -> ModelReply:
        msgs = [dict(m) for m in messages]
        system = "\n\n".join(m["content"] for m in msgs if m["role"] == "system")
        turns = [m for m in msgs if m["role"] != "system"]
        resume = bool(self.session and self.sent and len(turns) > len(self.sent) and turns[: len(self.sent)] == self.sent)
        last = ""
        for attempt in range(self.retries):
            limit = self._time_left()
            if limit < MIN_CALL_SECONDS:
                raise CallTimeout(f"no time left for a model call{': ' + last if last else ''}")
            # the reply the session already holds need not be sent back to it
            tail = [m for m in turns[len(self.sent):] if m["role"] == "user"] if resume else turns
            if not resume:
                self.close()
                self.session = str(uuid.uuid4())
            try:
                status, out, err = self.runner(self._argv(system, self.session, resume), flatten(tail), limit, self._cwd(),
                                               self._env())
            except subprocess.TimeoutExpired:
                stopped = self._stopped()
                self.close()  # the session may hold half a turn
                if stopped:
                    self.safety_stops += 1
                    raise ModelDeclined(f"a safety check stopped the reply, and none followed in {limit:.0f}s") from None
                last, resume = f"claude call stopped after {limit:.0f}s at effort {self.effort}", False
                if self.effort == EFFORTS[0]:
                    raise CallTimeout(last) from None
                self.effort = EFFORTS[EFFORTS.index(self.effort) - 1]  # for the rest of this task
                log.warning("task %s: %s; asking again at effort %s", self.task_id, last, self.effort)
                continue
            except OSError as exc:
                raise ModelError(f"cannot run {self.binary}: {type(exc).__name__}") from None
            try:
                reply, last = parse_reply(status, out, err)
            except ModelDeclined:
                self.safety_stops += 1
                self.close()
                raise
            if reply is not None:
                self.sent = turns
                self.list_price_usd += reply.pop("list_price_usd")
                self.safety_stops += reply.pop("safety_stops")
                return ModelReply(**reply)
            log.warning("task %s: claude call failed (try %d of %d): %s", self.task_id, attempt + 1, self.retries, last)
            resume = False  # whatever went wrong, the next try stands alone
            if attempt + 1 < self.retries:
                self.sleep(min(5.0 * 2**attempt, max(0.0, self._time_left() - MIN_CALL_SECONDS)))
        raise ModelError(f"claude call failed after {self.retries} tries: {last}")

    def _transcripts(self) -> list[Path]:
        root = Path(os.environ.get("CLAUDE_CONFIG_DIR") or Path.home() / ".claude") / "projects"
        return list(root.glob(f"*/{self.session}.jsonl")) if self.session else []

    def _stopped(self) -> bool:
        """Did a safety check stop a reply in the turn under way? Read from the CLI's transcript of the session."""
        stopped = False
        with contextlib.suppress(OSError):
            for f in self._transcripts():
                for line in f.read_text(errors="replace").splitlines():
                    with contextlib.suppress(json.JSONDecodeError, AttributeError):
                        e = json.loads(line)
                        if e.get("type") == "user" and not e.get("isMeta"):
                            stopped = False  # a new turn
                        elif (e.get("message") or {}).get("stop_reason") == "refusal" or (
                                e.get("type") == "system" and "safeguards stopped" in str(e.get("content"))):
                            stopped = True
        return stopped

    def close(self) -> None:
        """Forget the session and delete the transcript the CLI wrote for it."""
        with contextlib.suppress(OSError):
            for f in self._transcripts():
                f.unlink()
        self.session, self.sent = None, []


def flatten(turns: Sequence[dict]) -> str:
    """The turns as one prompt: a single user turn as it is, a longer conversation with labelled turns."""
    if len(turns) == 1:
        return turns[0]["content"]
    label = {"user": "USER", "assistant": "YOUR EARLIER ANSWER"}
    return "\n\n".join(f"[{label.get(m['role'], m['role'])}]\n{m['content']}" for m in turns)


def parse_reply(status: int, out: str, err: str) -> tuple[dict | None, str]:
    """(ModelReply fields plus safety_stops and list_price_usd, "") or (None, what went wrong)."""
    try:
        d = json.loads(out)
    except json.JSONDecodeError:
        return None, f"exit status {status}, stdout is not JSON: {(err or out).strip()[-200:]}"
    if not isinstance(d, dict):
        return None, "unexpected JSON"
    text = d.get("result")
    if d.get("stop_reason") == "refusal" or (d.get("safety_stops") and "```" not in str(text)):
        raise ModelDeclined("the model declined this task")
    if d.get("is_error") or not isinstance(text, str) or not text.strip():
        return None, f"{d.get('subtype')} (api status {d.get('api_error_status')}): {str(text)[:200]}"
    u = d.get("usage") or {}
    prompt = sum(int(u.get(k) or 0) for k in ("input_tokens", "cache_creation_input_tokens", "cache_read_input_tokens"))
    output = int(u.get("output_tokens") or 0)
    thinking = int((u.get("output_tokens_details") or {}).get("thinking_tokens") or 0)
    return {"text": text, "prompt_tokens": prompt, "completion_tokens": max(output - thinking, 0), "usd": 0.0,
            "reasoning_tokens": thinking, "safety_stops": 1 if d.get("safety_stops") else 0, "list_price_usd": float(d.get("total_cost_usd") or 0.0)}, ""
