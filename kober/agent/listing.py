"""The target as text a model can read: instructions, relocations and the data they reach."""

from __future__ import annotations

import difflib

import capstone

from kober.checker import FunctionImage

MAX_DATA_BYTES = 2048


def _disassembler() -> capstone.Cs:
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.skipdata = True  # the checker's own instruction boundaries
    return md


def lines(fn: FunctionImage) -> list[str]:
    """One line per instruction: offset, mnemonic, operands, and the relocations inside it."""
    out = []
    for insn in _disassembler().disasm(fn.code, 0):
        relocs = [r.token() for r in fn.relocs if insn.address <= r.offset < insn.address + insn.size]
        note = f"  ; {', '.join(relocs)}" if relocs else ""
        out.append(f"{insn.address:4x}: {insn.mnemonic} {insn.op_str}".rstrip() + note)
    return out


def body(fn: FunctionImage) -> list[str]:
    """`lines` without offsets, for diffing two functions whose layouts differ."""
    return [ln.split(": ", 1)[1] for ln in lines(fn)]


def data(fn: FunctionImage) -> list[str]:
    """Each read-only object the function reaches, by digest, as hex (capped)."""
    out = []
    for digest, blob in sorted(fn.data.items()):
        shown = blob[:MAX_DATA_BYTES]
        more = f" (+{len(blob) - len(shown)} bytes)" if len(blob) > len(shown) else ""
        out.append(f"ro:{digest} ({len(blob)} bytes) = {shown.hex()}{more}")
    return out


def render(fn: FunctionImage) -> str:
    text = "\n".join(lines(fn))
    d = data(fn)
    if d:
        text += "\n\n; read-only data reached by the function\n" + "\n".join(d)
    return text


def diff(target: FunctionImage, candidate: FunctionImage, max_lines: int = 160) -> str:
    """Unified diff, target first, of the two instruction listings (offsets dropped)."""
    got = list(difflib.unified_diff(body(target), body(candidate), "target", "yours", n=1, lineterm=""))
    if len(got) > max_lines:
        got = got[:max_lines] + [f"... ({len(got) - max_lines} more diff lines)"]
    return "\n".join(got)
