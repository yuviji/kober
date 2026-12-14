"""Iterate-and-check miner. A model proposes C; the checker scores it; the model tries again.

The model is chosen with ``KOBER_LLM_PROVIDER``:

- ``scripted`` (the default): a deterministic local provider. No network and no
  key. It reads the same prompt a remote model would and returns C.
- ``openai``: a chat-completions endpoint. Needs ``KOBER_LLM_API_KEY``.
  ``KOBER_LLM_BASE_URL`` defaults to ``https://api.openai.com/v1`` and
  ``KOBER_LLM_MODEL`` defaults to ``gpt-4o-mini``.
- ``anthropic``: the messages endpoint. Needs ``KOBER_LLM_API_KEY``.
  ``KOBER_LLM_BASE_URL`` defaults to ``https://api.anthropic.com`` and
  ``KOBER_LLM_MODEL`` defaults to ``claude-3-5-haiku-latest``.

Keys are read from the environment at process start and are never written
down. The published benchmark forces the scripted provider, so a run of it
cannot call a paid endpoint.

Each round the candidate is compiled with ``kober.checker.check`` (the same
checker the validator runs). The best verdict so far is kept. An exact match
stops the loop, and so does a model that repeats a source it already tried.
"""

from __future__ import annotations

import json
import os
import re
import urllib.error
import urllib.request

from ..protocol import TaskRequest
from .baseline import Signature, disassemble, interesting_immediates, parse_signature
from .strategy import AutoChecker, rank_verdict

_FENCE = re.compile(r"```(?:c|C)?\s*\n(.*?)```", re.S)
_RETURN_IMM = re.compile(r"return\s+(-?0x[0-9a-fA-F]+|-?\d+)\s*;")
_MAX_SOURCE = 64 * 1024


class LlmConfigError(RuntimeError):
    """The provider environment is incomplete. No request was sent."""


class ScriptedProvider:
    """A local stand-in for a model. Deterministic, no network.

    First answer: a signature-correct function that returns the first
    immediate from the disassembly (or 0). Later answers, after a clean
    compile, replace that constant with the next immediate. A compile
    failure starts over from the stub. Repeating a source tells the miner
    to stop.
    """

    name = "scripted"

    def complete(self, prompt: str) -> str:
        head = prompt.split("\nHEADER:\n", 1)[0]
        signature = _field(head, "SIGNATURE") or "int fn(int v0)"
        immediates = (_field(head, "IMMEDIATES") or "").split()
        reject = _field(head, "REJECT")
        previous = _block(prompt, "PREVIOUS", "END PREVIOUS")
        header = _block(prompt, "HEADER", "END HEADER") or ""
        include = bool(header.strip())
        if previous is None or (reject is not None and reject != "none"):
            return _stub(signature, immediates, include)
        return _nudge(previous, immediates)


class ChatProvider:
    """One HTTP completion. ``kind`` is ``openai`` or ``anthropic``."""

    def __init__(self, kind: str, base_url: str, api_key: str, model: str, timeout: float = 60.0):
        if kind not in {"openai", "anthropic"}:
            raise LlmConfigError(f"unknown chat provider {kind!r}")
        if not api_key:
            raise LlmConfigError(f"{kind} provider needs KOBER_LLM_API_KEY")
        if not model:
            raise LlmConfigError(f"{kind} provider needs KOBER_LLM_MODEL")
        self.name = kind
        self.base_url = base_url.rstrip("/")
        self.api_key = api_key
        self.model = model
        self.timeout = timeout

    def complete(self, prompt: str) -> str:
        if self.name == "openai":
            url = self.base_url + "/chat/completions"
            payload = {
                "model": self.model,
                "temperature": 0,
                "messages": [{"role": "user", "content": prompt}],
            }
            headers = {"Authorization": "Bearer " + self.api_key, "Content-Type": "application/json"}
        else:
            url = self.base_url + "/v1/messages"
            payload = {
                "model": self.model,
                "max_tokens": 4096,
                "temperature": 0,
                "messages": [{"role": "user", "content": prompt}],
            }
            headers = {
                "x-api-key": self.api_key,
                "anthropic-version": "2023-06-01",
                "Content-Type": "application/json",
            }
        request = urllib.request.Request(
            url, data=json.dumps(payload).encode(), headers=headers, method="POST"
        )
        try:
            with urllib.request.urlopen(request, timeout=self.timeout) as response:
                body = json.loads(response.read().decode())
        except urllib.error.HTTPError as exc:
            detail = exc.read().decode("utf-8", "replace")[:200]
            raise LlmConfigError(f"{self.name} returned HTTP {exc.code}: {detail}") from exc
        except (urllib.error.URLError, TimeoutError, json.JSONDecodeError) as exc:
            raise LlmConfigError(f"{self.name} request failed: {type(exc).__name__}") from exc
        return _message_text(self.name, body)


def provider_from_env():
    """The provider named by ``KOBER_LLM_PROVIDER``. The default is scripted, which needs no key."""
    kind = os.environ.get("KOBER_LLM_PROVIDER", "scripted").strip().lower() or "scripted"
    if kind in {"scripted", "local"}:
        return ScriptedProvider()
    key = os.environ.get("KOBER_LLM_API_KEY", "")
    if kind == "openai":
        return ChatProvider(
            "openai",
            os.environ.get("KOBER_LLM_BASE_URL", "https://api.openai.com/v1"),
            key,
            os.environ.get("KOBER_LLM_MODEL", "gpt-4o-mini"),
        )
    if kind == "anthropic":
        return ChatProvider(
            "anthropic",
            os.environ.get("KOBER_LLM_BASE_URL", "https://api.anthropic.com"),
            key,
            os.environ.get("KOBER_LLM_MODEL", "claude-3-5-haiku-latest"),
        )
    raise LlmConfigError(
        f"unknown KOBER_LLM_PROVIDER {kind!r} (expected scripted, openai or anthropic)"
    )


def extract_source(reply: str) -> str:
    """The C in a model reply: a fenced block if there is one, otherwise the whole reply."""
    match = _FENCE.search(reply)
    text = (match.group(1) if match else reply).strip()
    if not text.endswith("\n"):
        text += "\n"
    raw = text.encode("utf-8")
    if len(raw) > _MAX_SOURCE:
        text = raw[:_MAX_SOURCE].decode("utf-8", "ignore")
        if not text.endswith("\n"):
            text += "\n"
    return text


def build_prompt(task: TaskRequest, signature: str, insns, immediates, previous, verdict) -> str:
    """The text every provider sees. Machine-readable fields come before the header."""
    lines = [
        "Write one C11 translation unit that defines the symbol.",
        "Reply with a single c code block and no other text.",
        f"SYMBOL: {task.symbol}",
        f"TIER: {task.tier}",
        f"SIGNATURE: {signature}",
        "IMMEDIATES: " + " ".join(immediates),
    ]
    if verdict is not None:
        reason = getattr(verdict, "reject_reason", None) or "none"
        lines.append(f"EXACT: {1 if getattr(verdict, 'exact', False) else 0}")
        lines.append(f"M: {float(getattr(verdict, 'm', 0.0) or 0.0):.6f}")
        lines.append(f"REJECT: {reason}")
    lines.append("HEADER:")
    lines.append(task.context_header[:4000])
    lines.append("END HEADER")
    lines.append("DISASSEMBLY:")
    lines.extend(f"{mnemonic} {op}".rstrip() for mnemonic, op in insns[:40])
    lines.append("END DISASSEMBLY")
    if previous is not None:
        lines.append("PREVIOUS:")
        lines.append(previous[:4000].rstrip("\n"))
        lines.append("END PREVIOUS")
    lines.append("The next candidate must define the symbol and compile as C11.")
    return "\n".join(lines) + "\n"


class LlmStrategy:
    """Ask a model for C, check it, keep the best, repeat. See the module docstring."""

    name = "llm"

    def __init__(self, model=None, checker="auto", rounds: int = 4, disassemble_fn=None):
        if rounds < 1:
            raise ValueError("rounds must be >= 1")
        self.model = ScriptedProvider() if model is None else model
        self.rounds = rounds
        self._disassemble = disassemble_fn
        if checker == "auto":
            self._checker = AutoChecker()
        else:
            self._checker = checker

    def solve(self, task: TaskRequest, hotkey: str) -> str:
        """Best C the model produced in ``rounds`` tries. ``hotkey`` is unused."""
        del hotkey
        insns, _reloc = self._insns(task)
        immediates = interesting_immediates(insns)
        signature = _signature_line(task)
        previous = None
        verdict = None
        best = None
        best_rank = (-1, 0, 0.0)
        seen: set[str] = set()
        for _round in range(self.rounds):
            prompt = build_prompt(task, signature, insns, immediates, previous, verdict)
            try:
                reply = self.model.complete(prompt)
            except (LlmConfigError, OSError, ValueError):
                break
            source = extract_source(reply)
            if not source.strip() or source in seen:
                break
            seen.add(source)
            current = self._check(task, source)
            rank = rank_verdict(current)
            if best is None or rank > best_rank:
                best, best_rank = source, rank
            if rank[1] == 1:
                break
            previous, verdict = source, current
        if best is not None:
            return best
        return _fallback(task, signature)

    def _insns(self, task: TaskRequest):
        try:
            if self._disassemble is not None:
                return self._disassemble(task)
            return disassemble(task.object_bytes, task.symbol)
        except (ValueError, OSError):
            return [], True

    def _check(self, task: TaskRequest, source: str):
        checker = self._checker
        if checker is None:
            return None
        return checker(task, source)


def build_strategy() -> LlmStrategy:
    return LlmStrategy()


def solve(task: TaskRequest, hotkey: str) -> str:
    return build_strategy().solve(task, hotkey)


def _signature_line(task: TaskRequest) -> str:
    sig = parse_signature(task.context_header, task.symbol) if task.context_header else None
    if sig is None:
        sig = Signature("int", (("int", "v0"),))
    return sig.declarator(task.symbol)


def _fallback(task: TaskRequest, signature: str) -> str:
    include = bool(task.context_header.strip())
    body = "return;" if signature.startswith("void ") and not signature.startswith("void *") else "return 0;"
    # ``signature`` is already a declarator. Wrap it without parsing again.
    include_line = '#include "context.h"\n' if include else ""
    return f"{include_line}{signature}\n{{\n    {body}\n}}\n"


def _stub(signature: str, immediates: list[str], include: bool) -> str:
    if _is_void(signature):
        body = "return;"
    else:
        body = f"return {immediates[0] if immediates else '0'};"
    text = render_signature(signature, body, include)
    return text


def render_signature(signature: str, body: str, include: bool) -> str:
    include_line = '#include "context.h"\n' if include else ""
    return f"{include_line}{signature}\n{{\n    {body}\n}}\n"


def _nudge(previous: str, immediates: list[str]) -> str:
    match = _RETURN_IMM.search(previous)
    if match is None:
        return previous if previous.endswith("\n") else previous + "\n"
    current = str(int(match.group(1), 0))
    nxt = _next_immediate(current, immediates)
    if nxt is None:
        return previous if previous.endswith("\n") else previous + "\n"
    updated = previous[: match.start(1)] + nxt + previous[match.end(1) :]
    return updated if updated.endswith("\n") else updated + "\n"


def _next_immediate(current: str, immediates: list[str]) -> str | None:
    if current not in immediates:
        for value in immediates:
            if value != current:
                return value
        return None
    seen = False
    for value in immediates:
        if value == current:
            seen = True
            continue
        if seen:
            return value
    return None


def _is_void(signature: str) -> bool:
    return bool(re.match(r"void\s+[A-Za-z_]", signature))


def _field(text: str, name: str) -> str | None:
    match = re.search(rf"^{re.escape(name)}: (.*)$", text, re.M)
    return match.group(1).strip() if match else None


def _block(text: str, start: str, end: str) -> str | None:
    """The text between a ``START:`` line and an ``END`` line."""
    begin = f"{start}:\n"
    stop = f"\n{end}"
    at = text.find(begin)
    if at < 0:
        return None
    rest = text[at + len(begin):]
    stop_at = rest.find(stop)
    if stop_at < 0:
        return None
    return rest[:stop_at]


def _message_text(kind: str, body: dict) -> str:
    if kind == "openai":
        return body["choices"][0]["message"]["content"]
    parts = body.get("content") or []
    return "".join(part.get("text", "") for part in parts if isinstance(part, dict))
