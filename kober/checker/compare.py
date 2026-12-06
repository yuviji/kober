"""Exact comparison, fuzzy score and the verdict record (proposal 4.2 steps 3-5)."""

from __future__ import annotations

import json
from dataclasses import asdict, dataclass

from rapidfuzz.distance import Levenshtein

from kober import __version__
from kober.checker.compile import compile_source
from kober.checker.elf import ExtractError, FunctionImage, extract
from kober.checker.sandbox import DEFAULT_LIMITS, Limits
from kober.checker.toolchain import TOOLCHAIN_ID, manifest_hash

M_DECIMALS = 6
_BELOW_ONE = 1 - 10**-M_DECIMALS


def checker_version() -> str:
    """Code version, toolchain and a prefix of the manifest hash (packages, headers, flags)."""
    return f"kober-checker/{__version__}+{TOOLCHAIN_ID}+{manifest_hash()[:12]}"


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
    """m = 1 - edit_distance / max(len_a, len_b) over normalized instruction sequences."""
    ta, tb = instruction_tokens(a), instruction_tokens(b)
    longest = max(len(ta), len(tb))
    if longest == 0:
        return 1.0
    return 1.0 - Levenshtein.distance(ta, tb) / longest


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
    fault, not the miner's). Every problem with the candidate is a verdict.
    """
    target = extract(target_obj, symbol)
    result = compile_source(source, flags_tier, context_header, limits)
    if result.obj is None:
        return _verdict(task_id, hotkey, False, 0.0, result.reject_reason)
    try:
        candidate = extract(result.obj, symbol)
    except ExtractError as exc:
        return _verdict(task_id, hotkey, False, 0.0, exc.code)
    exact = target.same_as(candidate)
    return _verdict(task_id, hotkey, exact, 1.0 if exact else similarity(target, candidate), None)
