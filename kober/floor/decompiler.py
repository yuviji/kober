"""Stage c: an external decompiler pass, and the interface for a decompilation model.

`ExternalDecompiler` runs an open decompiler found on PATH (RetDec's `retdec-decompiler`, or whatever
`KOBER_DECOMPILER` names) over the task object, takes the named function from its C output, renames it to
the task symbol and gives it a minimal typedef prelude so it can compile under `-nostdinc`. It is off by
default (`Budget.decompiler`): no decompiler is installed in the pinned CI image and nothing here downloads
one. Its output is a source like any other: it is compiled and scored by the checker, never trusted.

`R2GhidraDecompiler` is Ghidra's own decompiler engine, run natively by radare2's r2ghidra plugin (no JVM: about 0.3 s
and under 100 MB per object). Its raw text is what `kober.agent` shows a model as a draft (`draft`).

`ModelDecompiler` is the documented stub for an LLM4Decompile-class model. It is a known gap: nothing
implements it, and the floor miner reports `model_pass: "not implemented"`.
"""

from __future__ import annotations

import os
import re
import shutil
import subprocess
import tempfile
from pathlib import Path
from typing import Protocol

from kober.floor.task import FloorTask

TIMEOUT_S = 120
PRELUDE = """\
typedef unsigned char uint8_t; typedef signed char int8_t;
typedef unsigned short uint16_t; typedef short int16_t;
typedef unsigned int uint32_t; typedef int int32_t;
typedef unsigned long uint64_t; typedef long int64_t;
typedef unsigned long size_t;
"""


class Decompiler(Protocol):
    name: str

    def decompile(self, task: FloorTask) -> str | None:
        """C source defining `task.symbol`, or None."""


class ExternalDecompiler:
    name = "external"

    def __init__(self, binary: str | None = None):
        self.binary = binary or os.environ.get("KOBER_DECOMPILER") or shutil.which("retdec-decompiler")

    @property
    def available(self) -> bool:
        return bool(self.binary) and shutil.which(self.binary) is not None

    def decompile(self, task: FloorTask) -> str | None:
        if not self.available:
            return None
        with tempfile.TemporaryDirectory() as d:
            obj, out = Path(d, "target.o"), Path(d, "out.c")
            obj.write_bytes(task.object)
            try:
                subprocess.run([self.binary, str(obj), "-o", str(out), "--select-functions", task.symbol],
                               check=True, capture_output=True, timeout=TIMEOUT_S, cwd=d)
            except (subprocess.SubprocessError, OSError):
                return None
            text = out.read_text(errors="replace") if out.exists() else ""
        return adopt(text, task.symbol)


class R2GhidraDecompiler:
    """The Ghidra decompiler through radare2 (`r2` plus the `r2ghidra` plugin)."""

    name = "r2ghidra"

    def __init__(self, binary: str | None = None, timeout: float = 60.0):
        self.binary = binary or os.environ.get("KOBER_R2") or "r2"
        self.timeout = timeout

    @property
    def available(self) -> bool:
        """r2 is installed and has the Ghidra engine (`pdg`)."""
        if shutil.which(self.binary) is None:
            return False
        try:
            p = subprocess.run([self.binary, "-N", "-q", "-c", "Lc~ghidra", "--"], capture_output=True, text=True,
                               timeout=self.timeout)
        except (subprocess.SubprocessError, OSError):
            return False
        return "ghidra" in p.stdout

    def raw(self, task: FloorTask, symbols: tuple[str, ...] = ()) -> str | None:
        """Ghidra's C for `task.symbol`, then for each of `symbols`, as printed (it rarely compiles as it is)."""
        out = []
        with tempfile.TemporaryDirectory() as d:
            obj = Path(d, "target.o")
            obj.write_bytes(task.object)
            for sym in (task.symbol, *symbols):
                if not re.fullmatch(r"[A-Za-z0-9_.$]+", sym):  # it goes into an r2 command line
                    continue
                try:
                    p = subprocess.run(
                        [self.binary, "-N", "-q", "-e", "scr.color=0", "-e", "bin.relocs.apply=true", "-e",
                         "bin.cache=true", "-c", f"aa; s sym.{sym}; pdg", str(obj)],
                        capture_output=True, text=True, errors="replace", timeout=self.timeout, cwd=d)
                except (subprocess.SubprocessError, OSError):
                    continue
                text = "\n".join(ln for ln in p.stdout.splitlines() if not re.match(r"\s*(INFO|WARN|ERROR):", ln)
                                 and "section size" not in ln).strip()
                if p.returncode == 0 and "{" in text:
                    out.append(text.replace(f"sym.{sym}", sym).replace("reloc.", ""))
        return "\n\n".join(out) or None

    def draft(self, task: FloorTask) -> str | None:
        """The raw C for the target and for every TU-local function it reaches."""
        from kober.agent.listing import local_callees

        return self.raw(task, tuple(local_callees(task.object, task.symbol)))

    def decompile(self, task: FloorTask) -> str | None:
        text = self.raw(task)
        return adopt(text, task.symbol) if text else None


def adopt(text: str, symbol: str) -> str | None:
    """Keep the function the decompiler named `symbol` (or its only function) under the task's name."""
    m = re.search(rf"^[^\n;{{}}]*\b{re.escape(symbol)}\s*\([^)]*\)\s*\{{", text, re.M)
    if not m:
        return None
    depth, i = 0, m.end() - 1
    for j in range(i, len(text)):
        depth += text[j] == "{"
        depth -= text[j] == "}"
        if depth == 0:
            return PRELUDE + text[m.start() : j + 1] + "\n"
    return None


class ModelDecompiler:
    """Interface stub for an open decompilation model. Not implemented: always declines."""

    name = "model"

    def decompile(self, task: FloorTask) -> str | None:
        return None
