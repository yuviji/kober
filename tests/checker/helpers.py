from __future__ import annotations

import io

from elftools.elf.elffile import ELFFile

from kober.checker import FunctionImage, compile_flags, compile_source, extract
from kober.checker.sandbox import Limits, run_gcc


def build(source: str, tier: str = "O2", header: str | None = None) -> bytes:
    result = compile_source(source, tier, header)
    assert result.obj is not None, f"{result.reject_reason}\n{result.stderr}"
    return result.obj


def image(source: str, symbol: str, tier: str = "O2", header: str | None = None) -> FunctionImage:
    return extract(build(source, tier, header), symbol)


def raw_build(source: str, tier: str = "O2") -> bytes:
    """Compile with the Season 1 flags but without the allow-list or the size caps.

    For testing the judging step on objects a capped source could not produce.
    """
    run = run_gcc([*compile_flags(tier), "-o", "out.o", "src.c"], {"src.c": source}, ["out.o"], Limits(cpu_seconds=60))
    assert "out.o" in run.outputs, run.stderr
    return run.outputs["out.o"]


def raw_section(obj: bytes, name: str) -> bytes:
    """Bytes of a section read straight from the ELF, bypassing the checker's extractor."""
    return ELFFile(io.BytesIO(obj)).get_section_by_name(name).data()
