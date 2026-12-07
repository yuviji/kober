"""Exact comparison, fuzzy score and the verdict record (proposal 4.2 steps 3-5)."""

from __future__ import annotations

import hashlib
import json
import logging
from dataclasses import asdict, dataclass
from functools import lru_cache
from importlib import metadata
from pathlib import Path

from rapidfuzz.distance import Levenshtein

from kober import __version__
from kober.checker.compile import compile_source
from kober.checker.elf import ExtractError, FunctionImage, extract
from kober.checker.flags import compile_flags, normalize_tier
from kober.checker.sandbox import DEFAULT_LIMITS, Limits
from kober.checker.toolchain import TOOLCHAIN_ID, ToolchainError, manifest_hash

log = logging.getLogger(__name__)

M_DECIMALS = 6
_BELOW_ONE = 1 - 10**-M_DECIMALS
# A candidate function longer than either bound is the reject
# ``candidate_too_large``, decided before it is normalized or scored.
MAX_CANDIDATE_CODE_BYTES = 64 * 1024
MAX_INSTRUCTION_RATIO = 8
# The longest x86-64 instruction; n bytes hold at least n / 15 instructions.
_MAX_INSN_BYTES = 15
# The Python packages whose behaviour reaches a verdict.
DEPENDENCIES = ("libclang", "pyelftools", "capstone", "rapidfuzz")


def code_hash() -> str:
    """sha256 over the checker's own source files and the installed versions of its dependencies."""
    h = hashlib.sha256()
    for path in sorted(Path(__file__).resolve().parent.glob("*.py")):
        h.update(path.name.encode() + b"\0" + hashlib.sha256(path.read_bytes()).digest())
    for dist in DEPENDENCIES:
        h.update(f"{dist}=={metadata.version(dist)}\0".encode())
    return h.hexdigest()


@lru_cache(maxsize=1)
def checker_version() -> str:
    """Version, toolchain, then prefixes of the manifest hash (packages, headers, flags) and the code hash.

    Two validators whose checker code, dependency versions or pins differ in
    any way get different strings, so their verdicts cannot be mistaken for
    each other's.
    """
    return f"kober-checker/{__version__}+{TOOLCHAIN_ID}+{manifest_hash()[:12]}+{code_hash()[:12]}"


def instruction_tokens(image: FunctionImage) -> list[str]:
    """One token per instruction: its bytes (relocation sites zeroed) plus its normalized relocations.

    Branch targets stay as encoded displacements, so inserting an instruction
    only changes the branches that jump across it, as in objdiff's match percent.
    """
    tokens = []
    relocs = list(image.relocs)
    for off, size in image.instructions:
        inside = [r.token() for r in relocs if off <= r.offset < off + size]
        tokens.append(image.code[off : off + size].hex() + ("|" + ";".join(inside) if inside else ""))
    return tokens


def similarity(a: FunctionImage, b: FunctionImage) -> float:
    """m = 1 - edit_distance / max(len_a, len_b) over normalized instruction sequences.

    The edit distance is at least the length gap, so when the lengths differ
    by more than 10% of the longer one, m is below 0.9 and earns nothing
    (near misses pay only from 0.9). That case skips the edit distance and
    returns the bound itself, 1 - gap / longest: an upper bound on the true
    m, always below 0.9, and the same on every validator.
    """
    longest = max(len(a.instructions), len(b.instructions))
    if longest == 0:
        return 1.0
    gap = abs(len(a.instructions) - len(b.instructions))
    if 10 * gap > longest:
        return 1.0 - gap / longest
    return 1.0 - Levenshtein.distance(instruction_tokens(a), instruction_tokens(b)) / longest


@dataclass(frozen=True)
class Verdict:
    task_id: str
    hotkey: str
    exact: bool
    m: float
    reject_reason: str | None
    checker_version: str

    def to_json(self) -> str:
        """Canonical form: sorted keys, no whitespace, m rounded to 6 places. Byte-identical across validators."""
        return json.dumps(asdict(self), sort_keys=True, separators=(",", ":"), ensure_ascii=True)

    @classmethod
    def from_json(cls, text: str) -> Verdict:
        return cls(**json.loads(text))


def _verdict(task_id: str, hotkey: str, exact: bool, m: float, reason: str | None) -> Verdict:
    m = round(m, M_DECIMALS)
    if not exact and m >= 1.0:
        m = round(_BELOW_ONE, M_DECIMALS)  # 1.0 always means an exact match
    return Verdict(task_id, hotkey, exact, m, reason, checker_version())


def check(
    target_obj: bytes,
    symbol: str,
    source: str,
    flags_tier: str,
    context_header: str | None = None,
    task_id: str = "",
    hotkey: str = "",
    limits: Limits = DEFAULT_LIMITS,
) -> Verdict:
    """Compile ``source`` and compare ``symbol`` against the target object.

    Raises ``ExtractError`` if the *target* is unusable (that is the lot's
    fault, not the miner's) and ``ToolchainError`` if this validator cannot
    compile at all. Every problem with the candidate is a verdict; an
    unexpected exception on the candidate side becomes the reject
    ``checker_error:<ExceptionName>`` and is logged with its traceback.
    """
    target = extract(target_obj, symbol)
    compile_flags(normalize_tier(flags_tier))  # an unknown tier is the caller's ValueError
    try:
        result = compile_source(source, flags_tier, context_header, limits)
        if result.obj is None:
            return _verdict(task_id, hotkey, False, 0.0, result.reject_reason)
        return _verdict(task_id, hotkey, *judge(target, result.obj, symbol))
    except ToolchainError:
        raise
    except Exception as exc:
        log.exception("checker error on a candidate (task %r, hotkey %r)", task_id, hotkey)
        return _verdict(task_id, hotkey, False, 0.0, f"checker_error:{type(exc).__name__}")


def judge(target: FunctionImage, candidate_obj: bytes, symbol: str) -> tuple[bool, float, str | None]:
    """(exact, m, reject_reason) for a compiled candidate object against the target function."""
    target_insns = len(target.instructions)
    # Bytes alone already prove "more than 8x the instructions" past this size.
    byte_cap = min(MAX_CANDIDATE_CODE_BYTES, _MAX_INSN_BYTES * MAX_INSTRUCTION_RATIO * target_insns)
    try:
        candidate = extract(candidate_obj, symbol, max_code_bytes=byte_cap)
    except ExtractError as exc:
        return False, 0.0, "candidate_too_large" if exc.code == "function_too_large" else exc.code
    if len(candidate.instructions) > MAX_INSTRUCTION_RATIO * target_insns:
        return False, 0.0, "candidate_too_large"
    if target.same_as(candidate):
        return True, 1.0, None
    return False, similarity(target, candidate), None
