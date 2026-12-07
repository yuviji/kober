"""Task generation's view of the Kober checker: compile, extract, compare.

Everything goes through `kober.checker`, so a task's object is exactly what a
validator's checker compiles and reads:

- `compile` runs the pinned GCC in the checker's sandbox with
  `kober.checker.compile_flags(tier)` (the Season 1 flags) and the checker's
  file layout (`src.c`, `context.h`). It skips the allow-list scans, because the
  generator compiles its own mutants thousands of times per task.
- `compile_checked` is `kober.checker.compile_source`, allow-list included. A
  task is issued only if its secret source passes it and gives the same bytes,
  so every issued task is solvable by a submission the checker accepts.
- `image` is `kober.checker.extract` plus the instruction tokens the checker's
  fuzzy score compares and the Capstone mnemonics.
"""

from __future__ import annotations

import io
import os
from dataclasses import dataclass
from functools import cached_property
from pathlib import Path

import capstone
from elftools.elf.elffile import ELFFile
from rapidfuzz.distance import Indel, Levenshtein

from kober.checker import (
    OPT_TIERS,
    TOOLCHAIN_ID,
    ExtractError,
    FunctionImage,
    checker_version,
    compile_flags,
    compile_source,
    extract,
)
from kober.checker.compare import instruction_tokens
from kober.checker.compile import _failure_reason
from kober.checker.flags import CONTEXT_HEADER_NAME, SOURCE_NAME
from kober.checker.sandbox import HostFault, run_gcc

TIERS = tuple(OPT_TIERS)
CONTEXT_INCLUDE = f'#include "{CONTEXT_HEADER_NAME}"\n'
_OBJECT = "out.o"
# compile_source passes exactly this after the Season 1 flags; it only shortens error output.
_DIAGNOSTIC_FLAGS = ["-fmax-errors=20"]
LIMIT_RETRIES = 3


def available_cpus() -> int:
    """CPUs this process may use: the cgroup CPU quota if one is set (containers), else the affinity mask."""
    n = len(os.sched_getaffinity(0)) if hasattr(os, "sched_getaffinity") else os.cpu_count() or 1
    try:
        quota, period = Path("/sys/fs/cgroup/cpu.max").read_text().split()
        if quota != "max":
            n = min(n, max(1, int(quota) // int(period)))
    except (OSError, ValueError):
        pass
    return n


class CompileLimit(RuntimeError):
    """A compile kept hitting a sandbox limit or a host fault, so its outcome is unknown."""


@dataclass(frozen=True)
class Image:
    """One function as the checker sees it."""

    fn: FunctionImage
    tokens: tuple[str, ...]

    @classmethod
    def of(cls, fn: FunctionImage) -> Image:
        return cls(fn, tuple(instruction_tokens(fn)))

    @property
    def n_insns(self) -> int:
        return len(self.tokens)

    @cached_property
    def mnemonics(self) -> tuple[str, ...]:
        return mnemonics_of(self.fn)

    def same_as(self, other: Image) -> bool:
        """The checker's exact-match rule: bytes, relocations, binding and alignment."""
        return self.fn.same_as(other.fn)

    @property
    def data_blobs(self) -> tuple[bytes, ...]:
        """Contents of every data object the function reaches, directly or through helpers."""
        return tuple(self.fn.data[k] for k in sorted(self.fn.data))


def _disassembler() -> capstone.Cs:
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.skipdata = True  # same configuration as the checker's instruction boundaries
    return md


def mnemonics_of(fn: FunctionImage) -> tuple[str, ...]:
    return tuple(i.mnemonic for i in _disassembler().disasm(fn.code, 0))


def edit_similarity(a: tuple[str, ...], b: tuple[str, ...]) -> float:
    """1 - levenshtein(a, b) / max(len(a), len(b))."""
    return Levenshtein.normalized_similarity(a, b)


def similarity(a: Image, b: Image) -> float:
    """m over the checker's instruction tokens, always computed exactly.

    `kober.checker.similarity` returns the same value whenever the instruction
    counts are within 10% of each other (every case where m can reach the 0.9
    pay band); beyond that it returns the length bound instead, which is an
    upper bound on this value.
    """
    return edit_similarity(a.tokens, b.tokens)


def mnemonic_similarity(a: Image, b: Image) -> float:
    return edit_similarity(a.mnemonics, b.mnemonics)


def unaligned_share(target: Image, other: Image) -> float:
    """Share of the target's instructions (by mnemonic) outside a longest common subsequence with `other`."""
    if not target.mnemonics:
        return 0.0
    return 1.0 - _lcs(target.mnemonics, other.mnemonics) / len(target.mnemonics)


def _lcs(a: tuple[str, ...], b: tuple[str, ...]) -> int:
    # Indel distance = len(a) + len(b) - 2 * LCS
    return (len(a) + len(b) - Indel.distance(a, b)) // 2


def with_context(source: str) -> str:
    return CONTEXT_INCLUDE + source


class Toolchain:
    """The pinned Season 1 toolchain, through the checker."""

    toolchain_id = TOOLCHAIN_ID

    @property
    def version(self) -> str:
        return checker_version()

    @staticmethod
    def flags(tier: str) -> list[str]:
        return compile_flags(tier)

    def compile(self, source: str, tier: str, context_header: str | None = None) -> bytes | None:
        """Object bytes, or None if the source does not compile.

        Same command and files as compile_source, minus the allow-list scans. A
        run stopped by a sandbox limit says nothing about the source, so it is
        retried, and raises CompileLimit if it keeps hitting the limit.
        """
        files = {SOURCE_NAME: source}
        if context_header is not None:
            files[CONTEXT_HEADER_NAME] = context_header
        for _ in range(LIMIT_RETRIES):
            try:
                run = run_gcc([*compile_flags(tier), *_DIAGNOSTIC_FLAGS, "-o", _OBJECT, SOURCE_NAME], files, [_OBJECT])
            except HostFault as fault:  # the host stopped the run (wall clock, OOM killer, no fork)
                reason = fault.reason
                continue
            if run.returncode == 0:
                return run.outputs.get(_OBJECT)
            reason = _failure_reason(run, "compile")
            if not reason.startswith("limit_"):
                return None
        raise CompileLimit(reason)

    def compile_checked(self, source: str, tier: str, context_header: str | None = None) -> tuple[bytes | None, str | None]:
        """(object, reject_reason) from the checker's own compile_source, allow-list included."""
        result = compile_source(source, tier, context_header)
        return result.obj, result.reject_reason

    def image(self, obj: bytes, symbol: str) -> Image | None:
        try:
            return Image.of(extract(obj, symbol))
        except ExtractError:
            return None


def defined_functions(obj: bytes) -> list[str]:
    """Names of every function the object defines, in symbol-table order."""
    elf = ELFFile(io.BytesIO(obj))
    symtab = elf.get_section_by_name(".symtab")
    return [s.name for s in symtab.iter_symbols()
            if s["st_info"]["type"] == "STT_FUNC" and isinstance(s["st_shndx"], int) and s["st_size"]]


def undefined_symbols(obj: bytes) -> list[str]:
    """Names the object refers to but does not define (calls and external data)."""
    elf = ELFFile(io.BytesIO(obj))
    symtab = elf.get_section_by_name(".symtab")
    return sorted({s.name for s in symtab.iter_symbols() if s.name and s["st_shndx"] == "SHN_UNDEF"})
