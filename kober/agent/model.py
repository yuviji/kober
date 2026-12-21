"""Chat model backends for the agent miner: the xAI API behind a hard spend cap, and a scripted model for tests.

Billing. xAI returns the real cost of a response as `usage.cost_in_usd_ticks` (1e10 ticks = $1); that is
what the ledger is charged. If a response omits it, the cost is the price table below with reasoning tokens
counted as output on top of `completion_tokens` (the API may or may not include them; counting them twice
can only over-charge the cap, never under-charge it).

Before every HTTP request, retries included, a worst-case cost is reserved in the `SpendLedger`
(prompt tokens estimated at 2.5 characters each, plus `max_tokens` of output). If the cap would be
passed, `BudgetExceeded` is raised and nothing is sent.
"""

from __future__ import annotations

import dataclasses
import http.client
import json
import logging
import os
import re
import socket
import time
import urllib.error
import urllib.request
from collections.abc import Callable, Sequence
from dataclasses import dataclass, field
from typing import Protocol

from kober.agent.budget import BudgetExceeded, SpendLedger

XAI_URL = "https://api.x.ai/v1/chat/completions"
DEFAULT_MODEL = "grok-4.7"
TICKS_PER_USD = 10_000_000_000
CHARS_PER_TOKEN = 2.5  # deliberately low (more tokens) so the prompt estimate errs high
# (input, cached input, output) in 1e-4 USD per 1M tokens, from GET /v1/language-models.
PRICES: dict[str, tuple[int, int, int]] = {
    "grok-4.7": (20000, 5000, 60000),
    "grok-4.6": (20000, 5000, 60000),
    "grok-4.5": (20000, 3000, 60000),
    "grok-4.3": (12500, 2000, 25000),
    "grok-4.20-0309-reasoning": (12500, 2000, 25000),
    "grok-4.20-0309-non-reasoning": (12500, 2000, 25000),
}
REASONING_EFFORTS = ("low", "medium", "high", "xhigh")
_UNIT = 1e-4 / 1e6  # USD per token per price unit
log = logging.getLogger("kober.agent.model")
TOKENS_PER_SECOND_BOUND = 250  # generous upper bound on generation speed, for the reservation


class CallTooLong(RuntimeError):
    """A streamed reply passed max_call_seconds; the connection is closed."""


@dataclass(frozen=True)
class ModelReply:
    text: str
    prompt_tokens: int = 0
    completion_tokens: int = 0
    usd: float = 0.0
    reasoning_tokens: int = 0


class ChatModel(Protocol):
    name: str

    def complete(self, messages: Sequence[dict]) -> ModelReply: ...


class ModelError(RuntimeError):
    pass


def redact(text: str, key: str | None) -> str:
    """The key, and anything shaped like a bearer token or an xAI key, removed from text."""
    if key:
        text = text.replace(key, "[redacted]")
    text = re.sub(r"Bearer\s+[A-Za-z0-9._\-]+", "Bearer [redacted]", text)
    return re.sub(r"xai-[A-Za-z0-9_\-]{6,}", "[redacted]", text)


def price_of(model: str) -> tuple[int, int, int]:
    try:
        return PRICES[model]
    except KeyError:
        raise ModelError(f"no price for model {model!r}; known: {', '.join(PRICES)}") from None


def table_cost(model: str, prompt: int, cached: int, completion: int, reasoning: int) -> float:
    pin, pcached, pout = price_of(model)
    cached = min(max(cached, 0), prompt)
    return ((prompt - cached) * pin + cached * pcached + (max(completion, 0) + max(reasoning, 0)) * pout) * _UNIT


def worst_case_usd(model: str, messages: Sequence[dict], max_tokens: int) -> float:
    pin, _, pout = price_of(model)
    chars = sum(len(str(m.get("content", ""))) for m in messages)
    return (chars / CHARS_PER_TOKEN * pin + max_tokens * pout) * _UNIT


def usage_cost(model: str, usage: dict) -> tuple[float, int, int, int]:
    """(usd, prompt, completion, reasoning tokens) for a response's `usage` object."""
    p, c = int(usage.get("prompt_tokens") or 0), int(usage.get("completion_tokens") or 0)
    r = int((usage.get("completion_tokens_details") or {}).get("reasoning_tokens") or 0)
    cached = int((usage.get("prompt_tokens_details") or {}).get("cached_tokens") or 0)
    ticks = usage.get("cost_in_usd_ticks")
    usd = int(ticks) / TICKS_PER_USD if ticks is not None else table_cost(model, p, cached, c, r)
    return usd, p, c, r


@dataclass
class XaiModel:
    """OpenAI-compatible chat completions on the xAI API. The key comes from the environment only."""

    ledger: SpendLedger
    name: str = DEFAULT_MODEL
    max_tokens: int = 16000
    timeout: float = 300.0
    retries: int = 3
    key_env: str = "XAI_API_KEY"
    reasoning_effort: str | None = None
    task_id: str = ""
    # Stream the reply (server-sent events). A long reasoning call with nothing on the wire for minutes was cut
    # by the network ("remote end closed connection without response"); a stream keeps bytes flowing.
    stream: bool = True
    # A streamed call that runs longer than this is cut and charged its whole reservation. One grok-4.7 call on
    # a real task (default reasoning effort) ran 22 minutes; reasoning tokens may not count against max_tokens,
    # so the reservation also covers max_call_seconds of generation at TOKENS_PER_SECOND_BOUND.
    max_call_seconds: float = 240.0
    opener: Callable | None = field(default=None, repr=False)  # urllib.request.urlopen when None

    @property
    def reserve_tokens(self) -> int:
        """Output tokens reserved per call: max_tokens plus what the call could reason within its time limit."""
        return int(self.max_tokens + self.max_call_seconds * TOKENS_PER_SECOND_BOUND)

    def __post_init__(self) -> None:
        price_of(self.name)  # an unpriced model is refused before any call
        if self.reasoning_effort and self.reasoning_effort not in REASONING_EFFORTS:
            raise ModelError(f"reasoning effort must be one of {', '.join(REASONING_EFFORTS)}")

    def for_task(self, task_id: str) -> XaiModel:
        return dataclasses.replace(self, task_id=task_id)

    def __repr__(self) -> str:
        return f"XaiModel(name={self.name!r}, reasoning_effort={self.reasoning_effort!r})"

    def complete(self, messages: Sequence[dict]) -> ModelReply:
        key = os.environ.get(self.key_env)
        if not key:
            raise ModelError(f"{self.key_env} is not set")
        payload = {"model": self.name, "messages": list(messages), "max_tokens": self.max_tokens}
        if self.reasoning_effort:
            payload["reasoning_effort"] = self.reasoning_effort
        if self.stream:
            payload["stream"] = True
            payload["stream_options"] = {"include_usage": True}
        body = json.dumps(payload).encode()
        estimate = worst_case_usd(self.name, messages, self.reserve_tokens)
        last: str = ""
        for attempt in range(self.retries):
            rid = self.ledger.reserve(estimate, self.name, self.task_id)  # raises BudgetExceeded: nothing is sent
            req = urllib.request.Request(XAI_URL, body, {"Content-Type": "application/json",
                                                        "Authorization": f"Bearer {key}"})
            opener = self.opener or urllib.request.urlopen
            try:
                with opener(req, timeout=self.timeout) as resp:
                    raw = _read_reply(resp, time.monotonic() + self.max_call_seconds)
            except urllib.error.HTTPError as exc:  # answered with a status: not billed
                self.ledger.release(rid, billed=False)
                detail = redact(_read_body(exc), key)
                last = f"HTTP {exc.code}: {detail}"
                if exc.code in (408, 429) or exc.code >= 500:
                    time.sleep(2 ** attempt)
                    continue
                raise ModelError(f"model call failed: {last}") from None
            except (TimeoutError, socket.timeout):  # sent, no answer: assume billed at the worst case
                self.ledger.release(rid, billed=True)
                raise ModelError("model call timed out; its worst-case cost was charged") from None
            except urllib.error.URLError as exc:
                timed_out = isinstance(exc.reason, (TimeoutError, socket.timeout))
                self.ledger.release(rid, billed=timed_out)
                if timed_out:
                    raise ModelError("model call timed out; its worst-case cost was charged") from None
                last = f"{type(exc.reason).__name__}"
                time.sleep(2 ** attempt)
                continue
            except (http.client.HTTPException, ConnectionError) as exc:
                # The request went out and the connection died before a full reply: it may have been billed,
                # so the worst case is charged, then the call is tried again under a fresh reservation.
                self.ledger.release(rid, billed=True)
                last = type(exc).__name__
                log.warning("model call dropped (%s) after sending; worst case $%.4f charged", last, estimate)
                time.sleep(2 ** attempt)
                continue
            except CallTooLong:
                self.ledger.release(rid, billed=True)
                raise ModelError(f"model call passed {self.max_call_seconds:.0f}s; its reservation was charged") from None
            except BaseException:
                self.ledger.release(rid, billed=True)
                raise
            return self._settle(rid, raw, key)
        raise ModelError(f"model call failed after {self.retries} tries: {last}")

    def _settle(self, rid: str, raw: bytes, key: str) -> ModelReply:
        try:
            d = json.loads(raw)
        except (json.JSONDecodeError, UnicodeDecodeError):
            self.ledger.release(rid, billed=True)
            raise ModelError("model response was not JSON; its worst-case cost was charged") from None
        try:
            if not isinstance(d.get("usage"), dict) or not d["usage"]:
                raise ValueError("no usage")
            usd, p, c, r = usage_cost(self.name, d["usage"])
        except (ModelError, ValueError, TypeError):
            usd, p, c, r = worst_case_cost_fallback(self.ledger, rid), 0, 0, 0
        self.ledger.settle(rid, usd, self.name, p, c, r, self.task_id)
        try:
            text = d["choices"][0]["message"].get("content") or ""
        except (KeyError, IndexError, TypeError, AttributeError):
            raise ModelError("model response had no message") from None
        return ModelReply(text, p, c, usd, r)


def _read_reply(resp, deadline: float | None = None) -> bytes:
    """The reply as one chat-completion JSON document, from a plain body or an SSE stream."""
    headers = getattr(resp, "headers", None)
    ctype = (headers.get("Content-Type") or "") if headers is not None else ""
    if not hasattr(resp, "readline") or (ctype and "event-stream" not in ctype):
        return resp.read()
    content: list[str] = []
    usage: dict | None = None
    started = last = time.monotonic()
    gap = 0.0
    line = resp.readline()
    if not ctype and line and not line.lstrip().startswith((b"data:", b":")) and line.strip():
        return line + resp.read()  # a plain JSON body from a server (or fake) that sends no Content-Type
    while line:
        line = line.strip()  # blank lines separate events; ":" lines are keep-alive comments
        if deadline is not None and time.monotonic() > deadline:
            raise CallTooLong()
        if line.startswith(b"data:"):
            now = time.monotonic()
            gap, last = max(gap, now - last), now
            data = line[5:].strip()
            if data == b"[DONE]":
                break
            chunk = json.loads(data)
            if chunk.get("usage"):
                usage = chunk["usage"]
            for choice in chunk.get("choices") or []:
                piece = (choice.get("delta") or {}).get("content")
                if piece:
                    content.append(piece)
        line = resp.readline()
    log.debug("stream: %.1fs, longest gap %.1fs", time.monotonic() - started, gap)
    out = {"choices": [{"message": {"content": "".join(content)}}]}
    if usage is not None:
        out["usage"] = usage
    return json.dumps(out).encode()


def worst_case_cost_fallback(ledger: SpendLedger, rid: str) -> float:
    """When a response's usage cannot be read, bill what was reserved for it."""
    return float(ledger.snapshot()["reservations"].get(rid, {}).get("usd", 0.0))


def _read_body(exc: urllib.error.HTTPError) -> str:
    try:
        return exc.read().decode("utf-8", "replace")[:300]
    except Exception:  # noqa: BLE001
        return ""


@dataclass
class ScriptedModel:
    """Replies from a list, or from a function of the conversation; for tests and dry runs."""

    replies: Sequence[str] | Callable[[Sequence[dict]], str]
    name: str = "scripted"
    calls: list[list[dict]] = field(default_factory=list)

    def complete(self, messages: Sequence[dict]) -> ModelReply:
        self.calls.append([dict(m) for m in messages])
        if callable(self.replies):
            text = self.replies(messages)
        else:
            text = self.replies[min(len(self.calls), len(self.replies)) - 1]
        return ModelReply(text, 100, 50, 0.0)


__all__ = ["BudgetExceeded", "ChatModel", "ModelError", "ModelReply", "ScriptedModel", "XaiModel"]
