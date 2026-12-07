"""Dev-only compile-and-extract helpers around the box's GCC 13 and binutils.

This is a stand-in for kober.checker so the localnet loop produces verdicts
from real compiles. It is NOT the Season 1 checker: no libclang allow-list
(a token blacklist instead), no container or network sandbox (rlimits and a
timeout only), and .rodata contents behind a relocation are compared by
symbol name, not by bytes.
"""

from __future__ import annotations

import platform
import re
import subprocess
import tempfile
from dataclasses import dataclass
from pathlib import Path

# On a non-x86 host (the arm64 Mac localnet container) the dev path uses
# Debian's x86-64 cross compiler and binutils; the targets stay x86-64 ELF.
CROSS = platform.machine() not in ("x86_64", "AMD64")
TOOL_PREFIX = "x86_64-linux-gnu-" if CROSS else ""
GCC = f"/usr/bin/{TOOL_PREFIX}gcc-13"
BASE_FLAGS = (
    "-std=c11",
    "-nostdinc",
    "-fno-asynchronous-unwind-tables",
    "-fno-stack-protector",
    "-c",
)
TIER_FLAGS = {"O0": "-O0", "O1": "-O1", "O2": "-O2", "Os": "-Os"}
CONTEXT_HEADER = "kober_ctx.h"
COMPILE_TIMEOUT_S = 10
# rlimits set by prlimit(1) in the child's own exec chain. Never preexec_fn:
# the validator compiles from a thread pool, and a child forked from a threaded
# process that runs Python before exec can block forever on a lock another
# thread held at fork time (it hung a live round once).
LIMITS = ("/usr/bin/prlimit", f"--cpu={COMPILE_TIMEOUT_S}", f"--as={1 << 30}", f"--fsize={16 << 20}", "--")

# Bytes patched by the linker for each relocation type we expect in .text.
RELOC_WIDTH = {
    "R_X86_64_PC32": 4,
    "R_X86_64_PLT32": 4,
    "R_X86_64_32": 4,
    "R_X86_64_32S": 4,
    "R_X86_64_GOTPCREL": 4,
    "R_X86_64_GOTPCRELX": 4,
    "R_X86_64_REX_GOTPCRELX": 4,
    "R_X86_64_64": 8,
}


class CompileError(Exception):
    pass


class MissingSymbol(CompileError):
    """The object compiled but does not define the target as a .text function."""


def flags_for(tier: str) -> tuple[str, ...]:
    return BASE_FLAGS + (TIER_FLAGS[tier],)


def gcc_version() -> str:
    out = subprocess.run([GCC, "--version"], capture_output=True, text=True, check=True)
    return out.stdout.splitlines()[0]


def compile_c(source: str, tier: str, context_header: str = "") -> bytes:
    """Compile one translation unit with the tier's flags; return the .o bytes."""
    with tempfile.TemporaryDirectory(prefix="kober-cc-") as tmp:
        d = Path(tmp)
        (d / CONTEXT_HEADER).write_text(context_header)
        (d / "unit.c").write_text(source)
        proc = subprocess.run(
            [*LIMITS, GCC, *flags_for(tier), "-iquote", ".", "unit.c", "-o", "unit.o"],
            cwd=d,
            capture_output=True,
            text=True,
            timeout=COMPILE_TIMEOUT_S,
            env={"PATH": "/usr/bin:/bin", "LC_ALL": "C"},
        )
        if proc.returncode != 0:
            raise CompileError(proc.stderr.strip()[-2000:])
        return (d / "unit.o").read_bytes()


@dataclass(frozen=True)
class Reloc:
    offset: int  # relative to the function start
    type: str
    target: str  # symbol name + addend, as readelf prints it


@dataclass(frozen=True)
class FunctionImage:
    """One function's bytes with relocation sites zeroed, plus its relocations."""

    masked: bytes
    relocs: tuple[Reloc, ...]
    instructions: tuple[str, ...]

    @property
    def instruction_count(self) -> int:
        return len(self.instructions)


def _run(args: list[str], cwd: Path) -> str:
    return subprocess.run(
        args, cwd=cwd, capture_output=True, text=True, check=True, env={"LC_ALL": "C"}
    ).stdout


_SYMTAB_LINE = re.compile(r"^([0-9a-f]+)\s+(\S+)\s+F\s+(\S+)\s+([0-9a-f]+)\s+(\S+)$")
_RELA_HEADER = re.compile(r"^Relocation section '\.rela(\S+)'")
_RELA_LINE = re.compile(r"^([0-9a-f]+)\s+[0-9a-f]+\s+(R_\S+)\s+(?:[0-9a-f]+\s+)?(.*)$")
_INSN_LINE = re.compile(r"^\s*[0-9a-f]+:\t(.*)$")


def extract_function(obj: bytes, symbol: str) -> FunctionImage:
    """Pull `symbol`'s bytes, relocations and disassembly out of an ELF .o."""
    with tempfile.TemporaryDirectory(prefix="kober-elf-") as tmp:
        d = Path(tmp)
        (d / "in.o").write_bytes(obj)
        section = value = size = None
        for line in _run([f"{TOOL_PREFIX}objdump", "-t", "in.o"], d).splitlines():
            m = _SYMTAB_LINE.match(line.strip())
            if m and m.group(5) == symbol:
                value, section, size = int(m.group(1), 16), m.group(3), int(m.group(4), 16)
        if section is None:
            raise MissingSymbol(f"symbol {symbol} is not a function in the object")
        if not section.startswith(".text"):
            raise MissingSymbol(f"symbol {symbol} lives in {section}, not .text")

        _run([f"{TOOL_PREFIX}objcopy", f"--dump-section={section}=sec.bin", "in.o", "out.o"], d)
        raw = bytearray((d / "sec.bin").read_bytes()[value : value + size])

        relocs: list[Reloc] = []
        current = None
        for line in _run([f"{TOOL_PREFIX}readelf", "-rW", "in.o"], d).splitlines():
            h = _RELA_HEADER.match(line)
            if h:
                current = h.group(1)
                continue
            m = _RELA_LINE.match(line.strip())
            if not m or current != section:
                continue
            off = int(m.group(1), 16)
            if value <= off < value + size:
                rel = off - value
                rtype = m.group(2)
                width = RELOC_WIDTH.get(rtype, 4)
                raw[rel : rel + width] = bytes(width)
                relocs.append(Reloc(rel, rtype, " ".join(m.group(3).split())))

        insns = []
        dis = _run(
            [f"{TOOL_PREFIX}objdump", "-d", "-r", "-w", "--no-show-raw-insn", f"--disassemble={symbol}", "in.o"],
            d,
        )
        for line in dis.splitlines():
            m = _INSN_LINE.match(line)
            if not m:
                continue
            parts = m.group(1).split("\t")
            text = re.sub(r"\s*<[^>]*>", "", parts[0])
            text = re.sub(r"\s*#.*$", "", text)
            text = " ".join(text.split())
            if len(parts) >= 3:  # inline relocation: "<off>: R_TYPE<TAB>target"
                text += f" @{parts[1].split(': ')[-1]}:{parts[2]}"
            insns.append(text)
        return FunctionImage(bytes(raw), tuple(sorted(relocs, key=lambda r: r.offset)), tuple(insns))


def edit_distance(a: tuple[str, ...], b: tuple[str, ...]) -> int:
    prev = list(range(len(b) + 1))
    for i, x in enumerate(a, 1):
        cur = [i]
        for j, y in enumerate(b, 1):
            cur.append(min(prev[j] + 1, cur[j - 1] + 1, prev[j - 1] + (x != y)))
        prev = cur
    return prev[-1]


def similarity(a: FunctionImage, b: FunctionImage) -> float:
    """m = 1 - edit_distance / max(len_a, len_b) over normalised instructions."""
    longest = max(len(a.instructions), len(b.instructions))
    if longest == 0:
        return 0.0
    return 1.0 - edit_distance(a.instructions, b.instructions) / longest
