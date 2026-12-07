from __future__ import annotations

import io

from elftools.elf.elffile import ELFFile

from kober.checker import FunctionImage, compile_source, extract


def build(source: str, tier: str = "O2", header: str | None = None) -> bytes:
    result = compile_source(source, tier, header)
    assert result.obj is not None, f"{result.reject_reason}\n{result.stderr}"
    return result.obj


def image(source: str, symbol: str, tier: str = "O2", header: str | None = None) -> FunctionImage:
    return extract(build(source, tier, header), symbol)


def raw_section(obj: bytes, name: str) -> bytes:
    """Bytes of a section read straight from the ELF, bypassing the checker's extractor."""
    return ELFFile(io.BytesIO(obj)).get_section_by_name(name).data()
