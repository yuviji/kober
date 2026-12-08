"""Stage c: an external decompiler pass, and the interface for a decompilation model.

`ExternalDecompiler` runs an open decompiler found on PATH (RetDec's `retdec-decompiler`, or whatever
`KOBER_DECOMPILER` names) over the task object, takes the named function from its C output, renames it to
the task symbol and gives it a minimal typedef prelude so it can compile under `-nostdinc`. It is off by
default (`Budget.decompiler`): no decompiler is installed in the pinned CI image and nothing here downloads
one. Its output is a source like any other: it is compiled and scored by the checker, never trusted.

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
