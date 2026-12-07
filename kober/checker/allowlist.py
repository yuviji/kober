"""Source allow-list (proposal 4.2 step 1).

Three passes, each returning a stable reject code or None:

* ``check_text``: rules on the raw text (encoding, size, NUL, trigraphs,
  nested line splices, ``_Pragma``). Runs in this process; it is plain
  string work.
* ``scan_raw``: libclang tokens of the unexpanded source. This is the only
  place directives are visible, so it owns the ``#include``/``#pragma`` rules.
* ``scan_preprocessed``: libclang tokens of GCC's ``-E -P`` output (GCC runs
  inside the sandbox). Macros and token pasting cannot hide anything there,
  so it owns the attribute rules and repeats the identifier rules.

The two libclang passes run in a child process (``tokenscan.py``) under
``SCAN_LIMITS``; any failure there is the reject ``scan_error``.

Reject codes look like ``banned_token:__asm__`` or ``banned_attribute:section``
and never contain host paths, so two validators produce the same string.
"""

from __future__ import annotations

import json
import logging
import re
import subprocess
import sys
from dataclasses import asdict
from functools import lru_cache
from pathlib import Path

from kober.checker import tokenscan
from kober.checker.flags import CONTEXT_HEADER_NAME, SANDBOX_INCLUDE, SOURCE_NAME
from kober.checker.sandbox import Limits
from kober.checker.toolchain import ToolchainError, headers_dir

log = logging.getLogger(__name__)

MAX_SOURCE_BYTES = 64 * 1024
# Legit sources expand to a few times their size at most; this bounds the
# libclang pass however clever the macros are.
MAX_PREPROCESSED_BYTES = 256 * 1024
# A legitimate parse takes milliseconds; these only bound a hostile one.
SCAN_LIMITS = Limits(cpu_seconds=10, wall_seconds=20.0, memory_bytes=1 << 30, output_bytes=1 << 20, open_files=64)

_TRIGRAPH = re.compile(r"\?\?[=/'()!<>\-]")
_PRAGMA_OPERATOR = re.compile(r"\b_Pragma\b")
_TOKENSCAN = Path(tokenscan.__file__).resolve()


@lru_cache(maxsize=1)
def pinned_header_names() -> frozenset[str]:
    root = headers_dir()
    return frozenset(p.relative_to(root).as_posix() for p in root.rglob("*.h"))


def check_text(text: str, *, what: str = "source", limit: int = MAX_SOURCE_BYTES) -> str | None:
    try:
        data = text.encode("utf-8")
    except UnicodeEncodeError:  # lone surrogates, or bytes smuggled in via surrogateescape
        return f"{what}_not_utf8"
    if len(data) > limit:
        return f"{what}_too_large"
    if "\0" in text:
        return f"{what}_has_nul"
    joined = tokenscan.SPLICE.sub("", text)
    # Only a run of backslashes before blank lines leaves a splice behind; no
    # real source needs one, and refusing it keeps the joining single-pass.
    if tokenscan.SPLICE.search(joined):
        return "banned_token:nested_line_splice"
    if _TRIGRAPH.search(text) or _TRIGRAPH.search(joined):
        return "banned_token:trigraph"
    if _PRAGMA_OPERATOR.search(joined):
        return "banned_token:_Pragma"
    return None


def _run_child(op: str, args: list, limits: Limits) -> tuple[str | None, str]:
    """Run one token pass in a fresh child. Returns (reason, "") or (None, why it failed)."""
    request = json.dumps({"op": op, "args": args, "limits": asdict(limits)})
    try:
        proc = subprocess.run(
            [sys.executable, "-I", str(_TOKENSCAN)],
            input=request.encode(),
            capture_output=True,
            timeout=limits.wall_seconds,
            env={},
        )
    except subprocess.TimeoutExpired:
        return None, f"timed out after {limits.wall_seconds} s"
    if proc.returncode != 0:
        return None, f"exit status {proc.returncode}: {proc.stderr[-2000:].decode(errors='replace')}"
    try:
        reason = json.loads(proc.stdout)["reason"]
    except (ValueError, KeyError, TypeError):
        return None, f"unreadable reply {proc.stdout[:200]!r}"
    if reason is not None and not isinstance(reason, str):
        return None, f"unreadable reason {reason!r}"
    return reason, ""


@lru_cache(maxsize=1)
def _child_works() -> None:
    """Fail loudly once if the scan child cannot run at all: a validator problem, not a candidate's."""
    reason, failure = _run_child("preprocessed", ["int x;\n"], SCAN_LIMITS)
    if failure or reason is not None:
        raise ToolchainError(f"the libclang scan child does not work: {failure or reason}")


def _isolated(op: str, args: list, limits: Limits) -> str | None:
    _child_works()
    reason, failure = _run_child(op, args, limits)
    if failure:
        log.warning("libclang %s scan failed in its child process: %s", op, failure)
        return "scan_error"
    return reason


def scan_raw(source: str, context_header: str | None, limits: Limits = SCAN_LIMITS) -> str | None:
    """Directive, include and identifier rules on the unexpanded token stream."""
    allowed = sorted(f"<{n}>" for n in pinned_header_names())
    files = [(source, allowed + ([f'"{CONTEXT_HEADER_NAME}"'] if context_header is not None else []))]
    if context_header is not None:
        files.append((context_header, allowed))
    return _isolated("raw", [files], limits)


def scan_preprocessed(text: str, limits: Limits = SCAN_LIMITS) -> str | None:
    """Attribute and identifier rules on GCC's -E -P output (all macros expanded)."""
    reason = check_text(text, what="preprocessed", limit=MAX_PREPROCESSED_BYTES)
    if reason:
        return reason
    for line in text.splitlines():
        stripped = line.lstrip()
        if stripped.startswith("#") or stripped.startswith("%:"):
            word = stripped.lstrip("#%: \t").split(" ", 1)[0] or "unknown"
            return f"banned_directive:{word}"
    return _isolated("preprocessed", [text], limits)


def check_dependencies(deps_text: str, has_context: bool) -> str | None:
    """Every file GCC opened must be the source, the context header, or a pinned header."""
    body = deps_text.replace("\\\n", " ")
    _, _, files = body.partition(":")
    allowed = {SOURCE_NAME} | {f"{SANDBOX_INCLUDE}/{n}" for n in pinned_header_names()}
    if has_context:
        allowed.add(CONTEXT_HEADER_NAME)
    for path in files.split():
        if path not in allowed:
            return "banned_include:unexpected_file"
    return None
