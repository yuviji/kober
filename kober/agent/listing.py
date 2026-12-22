"""The target as text a model can read: instructions, relocations and the data they reach."""

from __future__ import annotations

import difflib
import io
from dataclasses import dataclass

import capstone
from elftools.elf.constants import SH_FLAGS
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

from kober.checker import ExtractError, FunctionImage, extract

MAX_DATA_BYTES = 2048
MAX_CALL_DEPTH = 8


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


def local_callees(obj: bytes, symbol: str) -> list[str]:
    """TU-local functions `symbol` reaches, in the checker's walk order: `fn#0` in a listing is the first, and so on."""
    elf = ELFFile(io.BytesIO(obj))
    symtab = elf.get_section_by_name(".symtab")
    if symtab is None:
        return []
    funcs = [s for s in symtab.iter_symbols() if s["st_info"]["type"] == "STT_FUNC" and isinstance(s["st_shndx"], int)]
    rela = {s["sh_info"]: s for s in elf.iter_sections() if isinstance(s, RelocationSection) and s["sh_info"]}
    order: list[str] = []

    def visit(shndx: int, start: int, end: int, depth: int) -> None:
        rows = sorted(rela[shndx].iter_relocations(), key=lambda r: r["r_offset"]) if shndx in rela else []
        for r in rows:
            if not start <= r["r_offset"] < end:
                continue
            sym = symtab.get_symbol(r["r_info_sym"])
            sec = sym["st_shndx"]
            if sym["st_info"]["bind"] != "STB_LOCAL" or not isinstance(sec, int):
                continue
            if not elf.get_section(sec)["sh_flags"] & SH_FLAGS.SHF_EXECINSTR:
                if sym["st_info"]["type"] == "STT_SECTION" and depth < MAX_CALL_DEPTH and sec in rela and sec != shndx:
                    visit(sec, 0, elf.get_section(sec)["sh_size"], depth + 1)
                continue
            at = sym["st_value"] + (r["r_addend"] + 4 if sym["st_info"]["type"] == "STT_SECTION" else 0)
            fn = next((f for f in funcs if f["st_shndx"] == sec and f["st_value"] <= at < f["st_value"] + max(f["st_size"], 1)), None)
            if fn is None or fn.name == symbol or fn.name in order:
                continue
            order.append(fn.name)
            if depth < MAX_CALL_DEPTH:
                visit(sec, fn["st_value"], fn["st_value"] + fn["st_size"], depth + 1)

    top = next((f for f in funcs if f.name == symbol), None)
    if top is not None:
        visit(top["st_shndx"], top["st_value"], top["st_value"] + top["st_size"], 0)
    return order


def helpers(obj: bytes, symbol: str) -> dict[str, FunctionImage]:
    """name -> image of each TU-local function `symbol` reaches; the checker compares these by content too."""
    out = {}
    for name in local_callees(obj, symbol):
        try:
            out[name] = extract(obj, name)
        except ExtractError:
            continue
    return out


@dataclass(frozen=True)
class _Row:
    offset: int
    text: str  # the instruction with a branch target left out
    target: int | None  # that branch target, as an offset in the function


def _rows(fn: FunctionImage) -> list[_Row]:
    out = []
    for insn in _disassembler().disasm(fn.code, 0):
        relocs = [r.token() for r in fn.relocs if insn.address <= r.offset < insn.address + insn.size]
        if relocs and insn.mnemonic == "call":
            out.append(_Row(insn.address, f"call {relocs[0]}", None))
        elif not relocs and insn.mnemonic.startswith("j") and insn.op_str[:1].isdigit():  # not `jmp rax`
            # short and near forms of a jump are different bytes, so the size is part of the text
            out.append(_Row(insn.address, f"{insn.mnemonic} ({insn.size} bytes)", int(insn.op_str, 0)))
        else:
            note = f"  ; {', '.join(relocs)}" if relocs else ""
            out.append(_Row(insn.address, f"{insn.mnemonic} {insn.op_str}".rstrip() + note, None))
    return out


def aligned_diff(target: FunctionImage, candidate: FunctionImage, max_lines: int = 220, context: int = 2) -> str:
    """Diff of two listings in which a jump that only moved with its code is not a difference.

    The listings are aligned without branch targets; a pair of aligned jumps then differs only if their targets are
    not aligned with each other. Every line carries its offset, so a reader can go back to the full listing.
    """
    a, b = _rows(target), _rows(candidate)
    ops = difflib.SequenceMatcher(None, [r.text for r in a], [r.text for r in b], autojunk=False).get_opcodes()
    at_a, at_b = {r.offset: i for i, r in enumerate(a)}, {r.offset: j for j, r in enumerate(b)}
    pair = {i1 + k: j1 + k for tag, i1, i2, j1, _ in ops if tag == "equal" for k in range(i2 - i1)}

    def show(r: _Row) -> str:
        return f"{r.offset:4x}: {r.text}" + (f" -> {r.target:x}" if r.target is not None else "")

    def same(i: int, j: int) -> bool:
        if a[i].target is None:
            return True
        ti, tj = at_a.get(a[i].target), at_b.get(b[j].target)
        # a target inside replaced code has no partner: call it equal, the replaced code is shown anyway
        return ti is None or tj is None or ti not in pair or pair[ti] == tj

    marked: list[tuple[str, str]] = []
    for tag, i1, i2, j1, j2 in ops:
        if tag != "equal":
            marked += [("-", show(a[i])) for i in range(i1, i2)] + [("+", show(b[j])) for j in range(j1, j2)]
            continue
        for k in range(i2 - i1):
            if same(i1 + k, j1 + k):
                marked.append((" ", show(a[i1 + k])))
            else:
                marked += [("-", show(a[i1 + k])), ("+", show(b[j1 + k]))]
    near = set()
    for n, (sign, _) in enumerate(marked):
        if sign != " ":
            near.update(range(n - context, n + context + 1))
    out, last = [], None
    for n, (sign, text) in enumerate(marked):
        if n in near:
            if last is not None and n != last + 1:
                out.append("@@")
            out.append(f"{sign}{text}")
            last = n
    if len(out) > max_lines:
        out = out[:max_lines] + [f"... ({len(out) - max_lines} more diff lines)"]
    return "\n".join(out)
