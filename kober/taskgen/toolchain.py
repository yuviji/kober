"""The compile / extract / similarity interface task generation depends on.

`Toolchain` is the seam to `kober.checker`. Until the checker lands, the
`TemporaryGcc13` adapter below shells out to gcc-13 and objdump. It is
TEMPORARY: the checker's pinned ELF reader and Capstone-based fuzzy score
replace it, and nothing here is part of the verdict path.
"""

from __future__ import annotations

import hashlib
import re
import subprocess
import tempfile
from dataclasses import dataclass, field
from pathlib import Path
from typing import Protocol

from rapidfuzz.distance import Levenshtein

TIERS = ("O0", "O1", "O2", "Os")
BASE_FLAGS = (
    "-c",
    "-std=c11",
    "-ffunction-sections",
    "-fno-asynchronous-unwind-tables",
    "-fcf-protection=none",
    "-fno-stack-protector",
    "-g0",
)


def tier_flags(tier: str) -> list[str]:
    if tier not in TIERS:
        raise ValueError(f"unknown flags tier {tier!r}")
    return [*BASE_FLAGS, f"-{tier}"]


@dataclass(frozen=True)
class Image:
    """One function's machine code as seen by task generation.

    `code` is the function's bytes with relocation sites zeroed (exact comparison);
    `insns` is the normalized instruction sequence (similarity and MinHash).
    """

    code: bytes
    insns: tuple[str, ...]
    relocs: tuple[tuple[int, str, str], ...] = field(default=())

    @property
    def n_insns(self) -> int:
        return len(self.insns)


class Toolchain(Protocol):
    def compile(self, source: str, tier: str, context_header: str | None = None) -> bytes | None:
        """Object file bytes, or None if the source does not compile."""

    def image(self, obj: bytes, symbol: str) -> Image | None:
        """The symbol's code, or None if the object does not define it."""

    def similarity(self, a: Image, b: Image) -> float:
        """Fuzzy match score m in [0, 1], 1 meaning the same instruction sequence."""


def edit_similarity(a: tuple[str, ...], b: tuple[str, ...]) -> float:
    """m = 1 - levenshtein(a, b) / max(len(a), len(b)) over instruction tokens (proposal 4.2 step 4)."""
    return Levenshtein.normalized_similarity(a, b)


_INSN = re.compile(r"^\s*([0-9a-f]+):\t((?:[0-9a-f]{2} )+)\s*\t?(.*)$")
_RELOC = re.compile(r"^\s*([0-9a-f]+): (R_X86_64_\w+)\s+(\S+)")
_RELOC_SIZE = {"R_X86_64_64": 8, "R_X86_64_PC64": 8, "R_X86_64_GOTPC64": 8}
_COMMENT = re.compile(r"\s*(#.*|<[^>]*>)$")
_TARGET = re.compile(r"^[0-9a-f]+$")


class TemporaryGcc13:
    """TEMPORARY gcc-13 + objdump adapter. Replace with kober.checker before release."""

    def __init__(self, gcc: str = "/usr/bin/gcc-13", objdump: str = "/usr/bin/objdump", timeout: float = 30.0):
        self.gcc = gcc
        self.objdump = objdump
        self.timeout = timeout

    def compile(self, source: str, tier: str, context_header: str | None = None) -> bytes | None:
        text = source if context_header is None else context_header + "\n" + source
        with tempfile.TemporaryDirectory(prefix="kober-tg-") as tmp:
            src = Path(tmp, "unit.c")
            obj = Path(tmp, "unit.o")
            src.write_text(text)
            try:
                proc = subprocess.run(
                    [self.gcc, *tier_flags(tier), "-w", "-o", str(obj), str(src)],
                    capture_output=True,
                    timeout=self.timeout,
                    cwd=tmp,
                )
            except subprocess.TimeoutExpired:
                return None
            if proc.returncode != 0 or not obj.exists():
                return None
            return obj.read_bytes()

    def image(self, obj: bytes, symbol: str) -> Image | None:
        with tempfile.TemporaryDirectory(prefix="kober-tg-") as tmp:
            path = Path(tmp, "unit.o")
            path.write_bytes(obj)
            proc = subprocess.run(
                [self.objdump, "-d", "-r", "-j", f".text.{symbol}", str(path)],
                capture_output=True,
                text=True,
                timeout=self.timeout,
            )
        if proc.returncode != 0 or f"<{symbol}>:" not in proc.stdout:
            return None
        code = bytearray()
        insns: list[str] = []
        relocs: list[tuple[int, str, str]] = []
        for line in proc.stdout.splitlines():
            if m := _RELOC.match(line):
                relocs.append((int(m.group(1), 16), m.group(2), m.group(3)))
                continue
            if m := _INSN.match(line):
                raw = bytes.fromhex(m.group(2).replace(" ", ""))
                code += raw
                if m.group(3):  # empty on objdump's continuation lines of long instructions
                    insns.append(_normalize(m.group(3)))
        for off, kind, _ in relocs:
            size = _RELOC_SIZE.get(kind, 4)
            code[off : off + size] = bytes(size)
        return Image(bytes(code), tuple(insns), tuple(relocs))

    def similarity(self, a: Image, b: Image) -> float:
        return edit_similarity(a.insns, b.insns)


def _normalize(text: str) -> str:
    """Mnemonic plus operands, with branch targets and symbol comments dropped."""
    text = _COMMENT.sub("", text.strip())
    parts = text.split(None, 1)
    if not parts:
        return ""
    mnem = parts[0]
    ops = parts[1].strip() if len(parts) > 1 else ""
    if (mnem.startswith("j") or mnem.startswith("call") or mnem.startswith("loop")) and _TARGET.match(ops):
        ops = "L"
    return f"{mnem} {ops}".strip()


def code_hash(image: Image) -> str:
    return hashlib.sha256(image.code).hexdigest()
