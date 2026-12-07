"""GccExactChecker: dev stand-in for kober.checker (see dev/gcc.py for its limits).

Known bypasses of its token blacklist live in tests/subnet/adversarial_sources/;
it fails them, which is why it refuses to run anywhere but a local chain.
"""

from __future__ import annotations

import base64
import re
import subprocess
from functools import lru_cache

from ..interfaces import Task, Verdict
from ..protocol import MAX_SOURCE_BYTES
from . import require_local
from .gcc import (
    CONTEXT_HEADER,
    CompileError,
    MissingSymbol,
    compile_c,
    extract_function,
    gcc_version,
    similarity,
)

# Token blacklist standing in for the libclang allow-list of proposal 4.2.
_FORBIDDEN = (
    ("inline_asm", re.compile(r"\b(?:__asm__|__asm|asm)\b")),
    ("pragma", re.compile(r"#\s*pragma\b|\b_Pragma\b")),
    ("attribute", re.compile(r"\b__attribute__\b|\[\[")),
    ("builtin", re.compile(r"\b__builtin_\w+")),
    ("embed", re.compile(r"#\s*embed\b")),
)
_INCLUDE = re.compile(r'#\s*include\s*([<"][^>"]*[>"])')


def screen(source: str) -> str | None:
    """Return a reject reason, or None if the source may be compiled."""
    if len(source.encode()) > MAX_SOURCE_BYTES:
        return "too_large"
    for reason, pattern in _FORBIDDEN:
        if pattern.search(source):
            return reason
    for target in _INCLUDE.findall(source):
        if target != f'"{CONTEXT_HEADER}"':
            return "include"
    return None


@lru_cache(maxsize=4096)
def _target_image(object_b64: str, symbol: str):
    return extract_function(base64.b64decode(object_b64), symbol)


class GccExactChecker:
    dev_only = True

    def __init__(self, network: str) -> None:
        require_local(network, "GccExactChecker")
        self.version = f"dev-gcc-exact/0.1 ({gcc_version()})"

    def check(self, task: Task, source: str) -> Verdict:
        reason = screen(source)
        if reason:
            return Verdict(False, 0.0, reason, self.version)
        req = task.request
        try:
            obj = compile_c(source, req.tier, req.context_header)
            candidate = extract_function(obj, req.symbol)
        except subprocess.TimeoutExpired:
            return Verdict(False, 0.0, "compile_timeout", self.version)
        except MissingSymbol:
            return Verdict(False, 0.0, "missing_symbol", self.version)
        except CompileError:
            return Verdict(False, 0.0, "compile_error", self.version)
        target = _target_image(req.object_b64, req.symbol)
        exact = candidate.masked == target.masked and candidate.relocs == target.relocs
        m = 1.0 if exact else round(similarity(candidate, target), 6)
        return Verdict(exact, m, None, self.version)
