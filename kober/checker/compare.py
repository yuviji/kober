"""Exact comparison, fuzzy score and the verdict record (proposal 4.2 steps 3-5)."""

from __future__ import annotations

import hashlib
import json
import logging
import sys
import threading
from bisect import bisect_right
from collections import OrderedDict
from dataclasses import asdict, dataclass
from functools import lru_cache
from importlib import metadata
from pathlib import Path

from rapidfuzz.distance import Levenshtein

from kober import __version__
from kober.checker.compile import compile_source
from kober.checker.elf import Budget, ExtractError, FunctionImage, extract
from kober.checker.flags import compile_flags, normalize_tier
from kober.checker.sandbox import DEFAULT_LIMITS, HostFault, Limits
from kober.checker.toolchain import ToolchainError, host_toolchain, manifest_hash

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


def python_tag() -> str:
    """``py<major>.<minor>`` of the interpreter running the checker."""
    return f"py{sys.version_info.major}.{sys.version_info.minor}"


@lru_cache(maxsize=1)
def checker_version() -> str:
    """Version, Python, toolchain, then prefixes of the manifest hash (packages, headers, flags) and the code hash.

    Two validators whose checker code, Python minor version, dependency
    versions or pins differ in any way get different strings, so their
    verdicts cannot be mistaken for each other's. Raises ``ToolchainError`` on
    a host with no pinned toolchain, including x86-64 under emulation.
    """
    toolchain_id = host_toolchain().toolchain_id
    return f"kober-checker/{__version__}+{python_tag()}+{toolchain_id}+{manifest_hash()[:12]}+{code_hash()[:12]}"


def instruction_tokens(image: FunctionImage) -> list[str]:
    """One token per instruction: its bytes (relocation sites zeroed) plus its normalized relocations.

    Branch targets stay as encoded displacements, so inserting an instruction
    only changes the branches that jump across it, as in objdiff's match percent.
    """
    starts = [off for off, _ in image.instructions]
    inside: list[list[str]] = [[] for _ in starts]
    for r in image.relocs:
        i = bisect_right(starts, r.offset) - 1
        if i >= 0 and r.offset < starts[i] + image.instructions[i][1]:
            inside[i].append(r.token())
    return [
        image.code[off : off + size].hex() + ("|" + ";".join(toks) if toks else "")
        for (off, size), toks in zip(image.instructions, inside, strict=True)
    ]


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


JUDGED = "judged"
NOT_JUDGED = "not_judged"


@dataclass(frozen=True)
class Verdict:
    """The verdict record, or a ``not_judged`` result.

    ``status == "judged"``: a property of the candidate and the checker
    version. Two honest validators produce the same record, and it is scored.
    ``status == "not_judged"``: the validator host stopped the check
    (``reject_reason`` says how). It is not a record: never score it, never
    publish it as one; see docs/checker.md for what the validator does with it.
    """

    task_id: str
    hotkey: str
    exact: bool
    m: float
    reject_reason: str | None
    checker_version: str
    status: str = JUDGED

    @property
    def judged(self) -> bool:
        return self.status == JUDGED

    def to_json(self) -> str:
        """Canonical form: sorted keys, no whitespace, m rounded to 6 places. Byte-identical across validators.

        A judged verdict is the six-field record of proposal 4.2; ``status``
        appears only on a ``not_judged`` result, so one can never pass for a record.
        """
        fields = asdict(self)
        if self.judged:
            del fields["status"]
        return json.dumps(fields, sort_keys=True, separators=(",", ":"), ensure_ascii=True)

    @classmethod
    def from_json(cls, text: str) -> Verdict:
        return cls(**json.loads(text))


def _verdict(task_id: str, hotkey: str, exact: bool, m: float, reason: str | None) -> Verdict:
    m = round(m, M_DECIMALS)
    if not exact and m >= 1.0:
        m = round(_BELOW_ONE, M_DECIMALS)  # 1.0 always means an exact match
    return Verdict(task_id, hotkey, exact, m, reason, checker_version())


def _not_judged(task_id: str, hotkey: str, reason: str) -> Verdict:
    return Verdict(task_id, hotkey, False, 0.0, reason, checker_version(), NOT_JUDGED)


_TARGETS: OrderedDict[tuple[str, str], FunctionImage] = OrderedDict()
_TARGETS_LOCK = threading.Lock()
_TARGETS_MAX = 256


def target_image(target_obj: bytes, symbol: str) -> FunctionImage:
    """``extract(target_obj, symbol)``, cached per (sha256 of the object, symbol). Raises ``ExtractError``."""
    key = (hashlib.sha256(target_obj).hexdigest(), symbol)
    with _TARGETS_LOCK:
        image = _TARGETS.get(key)
        if image is not None:
            _TARGETS.move_to_end(key)
            return image
    image = extract(target_obj, symbol)
    with _TARGETS_LOCK:
        _TARGETS[key] = image
        while len(_TARGETS) > _TARGETS_MAX:
            _TARGETS.popitem(last=False)
    return image


# Failures of the validator process itself. They depend on the host (free
# memory, file descriptors, disk, the caller's recursion limit), so a check
# that hits one is not judged.
_HOST_EXCEPTIONS = (MemoryError, OSError, RecursionError)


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
    compile at all. Everything else comes back as a ``Verdict``:

    * judged: an exact match, a near-miss score or a reject. Includes
      ``checker_error:<Name>`` for any other exception raised while judging
      the candidate: such an exception is a deterministic property of the
      candidate and the checker code, so every validator reproduces it, and
      scoring it as a reject keeps a miner from dodging a task by tripping it.
    * not_judged: a ``HostFault`` (wall clock, outside SIGKILL, failed fork
      or sandbox setup, scan child allocator failure) or a ``MemoryError``,
      ``OSError`` or ``RecursionError`` in this process. Logged and never
      published as a record; the validator retries it, then checks the task's
      reference source (docs/checker.md, "Judged and not judged").
    """
    target = target_image(target_obj, symbol)
    compile_flags(normalize_tier(flags_tier))  # an unknown tier is the caller's ValueError
    try:
        result = compile_source(source, flags_tier, context_header, limits)
        if result.obj is None:
            return _verdict(task_id, hotkey, False, 0.0, result.reject_reason)
        return _verdict(task_id, hotkey, *judge(target, result.obj, symbol))
    except ToolchainError:
        raise
    except HostFault as exc:
        log.warning("not judged (task %r, hotkey %r): %s", task_id, hotkey, exc)
        return _not_judged(task_id, hotkey, exc.reason)
    except _HOST_EXCEPTIONS as exc:
        log.exception("not judged (task %r, hotkey %r)", task_id, hotkey)
        return _not_judged(task_id, hotkey, f"checker_error:{type(exc).__name__}")
    except Exception as exc:
        log.exception("checker error on a candidate (task %r, hotkey %r)", task_id, hotkey)
        return _verdict(task_id, hotkey, False, 0.0, f"checker_error:{type(exc).__name__}")


def judge(target: FunctionImage, candidate_obj: bytes, symbol: str) -> tuple[bool, float, str | None]:
    """(exact, m, reject_reason) for a compiled candidate object against the target function."""
    target_insns = len(target.instructions)
    # Bytes alone already prove "more than 8x the instructions" past this size.
    # Never below the target's own size, so the target itself always fits.
    byte_cap = max(
        len(target.code),
        min(MAX_CANDIDATE_CODE_BYTES, _MAX_INSN_BYTES * MAX_INSTRUCTION_RATIO * target_insns),
    )
    try:
        candidate = extract(candidate_obj, symbol, max_code_bytes=byte_cap, budget=Budget.relative_to(target.walk))
    except ExtractError as exc:
        too_large = exc.code in ("function_too_large", "walk_too_large")
        return False, 0.0, "candidate_too_large" if too_large else exc.code
    if len(candidate.instructions) > MAX_INSTRUCTION_RATIO * target_insns:
        return False, 0.0, "candidate_too_large"
    if target.same_as(candidate):
        return True, 1.0, None
    return False, similarity(target, candidate), None
