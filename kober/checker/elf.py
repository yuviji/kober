"""Extract one function from an x86-64 ELF relocatable object (proposal 2, items 1-4).

A ``FunctionImage`` holds the function's bytes with relocation sites zeroed
and a normalized relocation list. Normalization makes the comparison about
meaning, not about assembler bookkeeping:

* Global symbols (defined or undefined) are compared by name and addend.
  A defined global in read-only data also carries a hash of its bytes.
* Read-only data the function points at (string literals, constant tables,
  jump tables, floating-point constants) is compared by content: the target is
  ``ro:<hash of the referenced object>`` and the addend is the offset inside
  that object. GCC's local labels (``.LC0``, ``.rodata.CSWTCH.5``) and the
  order of strings in a merged section therefore do not matter.
* TU-local writable objects and TU-local functions have no meaningful name, so
  they are numbered by first use (``rw#0``, ``fn#0``) and carry a hash of
  their contents. Consistently renaming a ``static`` variable still matches;
  merging two distinct variables does not.
* A reference back into the function itself is ``self`` plus the offset.
* Each referenced object or function is hashed once, however deep the chain
  of references. A reference into one that is still being hashed (mutual
  recursion, a table that points at itself) is spelled by its walk-order
  name, so a back edge to a different function is a different token.
* The function's alignment (its section's ``sh_addralign``) is part of the
  match: it decides where a linker may place the function.
"""

from __future__ import annotations

import hashlib
import io
from collections.abc import Generator
from dataclasses import dataclass, field
from typing import Any

import capstone
from elftools.common.exceptions import ELFError
from elftools.elf.constants import SH_FLAGS
from elftools.elf.descriptions import describe_reloc_type
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
from elftools.elf.sections import Section, SymbolTableSection

# Bytes covered by each relocation type (anything else covers 4).
_RELOC_SIZE = {
    "R_X86_64_8": 1,
    "R_X86_64_PC8": 1,
    "R_X86_64_16": 2,
    "R_X86_64_PC16": 2,
    "R_X86_64_64": 8,
    "R_X86_64_PC64": 8,
    "R_X86_64_GOTOFF64": 8,
    "R_X86_64_GOTPC64": 8,
    "R_X86_64_GOTPCREL64": 8,
    "R_X86_64_SIZE64": 8,
}
_PC_RELATIVE = frozenset(
    {
        "R_X86_64_PC8",
        "R_X86_64_PC16",
        "R_X86_64_PC32",
        "R_X86_64_PC64",
        "R_X86_64_PLT32",
        "R_X86_64_GOTPCREL",
        "R_X86_64_GOTPCRELX",
        "R_X86_64_REX_GOTPCRELX",
        "R_X86_64_GOTPC32",
        "R_X86_64_TLSGD",
        "R_X86_64_TLSLD",
        "R_X86_64_GOTTPOFF",
    }
)


class ExtractError(ValueError):
    """The object does not define the symbol as a usable function. ``code`` is stable."""

    def __init__(self, code: str, detail: str = ""):
        super().__init__(f"{code}: {detail}" if detail else code)
        self.code = code


@dataclass(frozen=True)
class Reloc:
    offset: int
    type: str
    target: str
    addend: int

    def token(self) -> str:
        return f"{self.type}:{self.target}{self.addend:+d}"


@dataclass(frozen=True)
class FunctionImage:
    symbol: str
    binding: str
    align: int
    code: bytes
    relocs: tuple[Reloc, ...]
    instructions: tuple[tuple[int, int], ...]
    data: dict[str, bytes] = field(default_factory=dict, compare=False, hash=False)

    def same_as(self, other: FunctionImage) -> bool:
        return (self.code, self.relocs, self.binding, self.align) == (
            other.code,
            other.relocs,
            other.binding,
            other.align,
        )


def _disassembler() -> capstone.Cs:
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.skipdata = True
    return md


def instruction_bounds(code: bytes) -> tuple[tuple[int, int], ...]:
    """(offset, size) of each instruction; undecodable bytes become 1-byte items."""
    return tuple((insn.address, insn.size) for insn in _disassembler().disasm(code, 0))


def _sha(*parts: bytes) -> str:
    h = hashlib.sha256()
    for part in parts:
        h.update(len(part).to_bytes(8, "little") + part)
    return h.hexdigest()[:16]


def _is_exec(sec: Section) -> bool:
    return bool(sec["sh_flags"] & SH_FLAGS.SHF_EXECINSTR)


def _is_write(sec: Section) -> bool:
    return bool(sec["sh_flags"] & SH_FLAGS.SHF_WRITE)


def _drive(walk: Generator) -> Any:
    """Run a generator-based recursive walk on an explicit stack.

    Each walk step ``yield``s the sub-walk it needs and receives its result,
    so reference chains of any depth are followed without touching Python's
    recursion limit (which would make the outcome depend on the caller's stack).
    """
    stack = [walk]
    value = None
    while True:
        try:
            sub = stack[-1].send(value)
        except StopIteration as done:
            stack.pop()
            if not stack:
                return done.value
            value = done.value
        else:
            stack.append(sub)
            value = None


class _Object:
    """One parsed object file plus the per-extraction normalization state."""

    def __init__(self, obj: bytes):
        try:
            self.elf = ELFFile(io.BytesIO(obj))
        except ELFError as exc:
            raise ExtractError("bad_elf", str(exc)) from exc
        if self.elf.elfclass != 64 or self.elf["e_machine"] != "EM_X86_64" or self.elf["e_type"] != "ET_REL":
            raise ExtractError("not_x86_64_relocatable")
        symtab = self.elf.get_section_by_name(".symtab")
        if not isinstance(symtab, SymbolTableSection):
            raise ExtractError("no_symtab")
        self.symtab = symtab
        self.symbols = list(symtab.iter_symbols())
        self.rela_for: dict[int, RelocationSection] = {}
        for sec in self.elf.iter_sections():
            if isinstance(sec, RelocationSection) and sec["sh_info"]:
                self.rela_for[sec["sh_info"]] = sec
        # Every object or function the walk reaches is a node keyed by
        # (section, start, end). Its name (fn#0, rw#1, ro#2) is given on first
        # visit in walk order; its digest is stored once it is fully hashed.
        self.names: dict[tuple[int, int, int], str] = {}
        self.digests: dict[tuple[int, int, int], str] = {}
        self.counters = {"rw": 0, "fn": 0, "ro": 0}
        self.data: dict[str, bytes] = {}

    def section_bytes(self, idx: int) -> bytes:
        sec = self.elf.get_section(idx)
        if sec["sh_type"] == "SHT_NOBITS":
            return bytes(sec["sh_size"])
        return sec.data()

    def relocs_in(self, idx: int, start: int, end: int) -> list:
        rela = self.rela_for.get(idx)
        if rela is None:
            return []
        found = [r for r in rela.iter_relocations() if start <= r["r_offset"] < end]
        return sorted(found, key=lambda r: r["r_offset"])

    def covering_symbol(self, idx: int, off: int, kinds: tuple[str, ...]):
        for sym in self.symbols:
            if (
                sym["st_shndx"] == idx
                and sym["st_info"]["type"] in kinds
                and sym["st_value"] <= off < sym["st_value"] + max(sym["st_size"], 1)
            ):
                return sym
        return None

    def object_extent(self, idx: int, off: int) -> tuple[int, int]:
        """The [start, end) of the data object containing ``off`` in section ``idx``."""
        sec = self.elf.get_section(idx)
        data = self.section_bytes(idx)
        flags = sec["sh_flags"]
        entsize = max(sec["sh_entsize"], 1)
        if flags & SH_FLAGS.SHF_MERGE and flags & SH_FLAGS.SHF_STRINGS:
            nul = bytes(entsize)
            start = off - off % entsize
            while start > 0 and data[start - entsize : start] != nul:
                start -= entsize
            end = start
            while end < len(data) and data[end : end + entsize] != nul:
                end += entsize
            return start, min(end + entsize, len(data))
        if flags & SH_FLAGS.SHF_MERGE:
            start = off - off % entsize
            return start, start + entsize
        sym = self.covering_symbol(idx, off, ("STT_OBJECT",))
        if sym is not None and sym["st_size"]:
            return sym["st_value"], sym["st_value"] + sym["st_size"]
        return 0, len(data)

    def visit(self, kind: str, idx: int, start: int, end: int, ctx: _Context) -> Generator:
        """Walk step: the node's identity, ``name:digest``, or just ``name`` inside a cycle.

        A node is hashed once (memoised), so the walk is linear in the number
        of nodes. A reference to a node that is still being hashed (a cycle)
        is spelled by its name alone; names follow walk order, so a back edge
        to a different node is a different token.
        """
        key = (idx, start, end)
        name = self.names.get(key)
        if name is None:
            name = f"{kind}#{self.counters[kind]}"
            self.counters[kind] += 1
            self.names[key] = name
            code = kind == "fn"
            self.digests[key] = yield self.digest(idx, start, end, ctx, code)
        digest = self.digests.get(key)
        return name if digest is None else f"{name}:{digest}"

    def digest(self, idx: int, start: int, end: int, ctx: _Context, code: bool) -> Generator:
        """Walk step: content hash of bytes [start, end) of a section, with its own relocations normalized."""
        buf = bytearray(self.section_bytes(idx)[start:end])
        bounds = instruction_bounds(bytes(buf)) if code else None
        relocs = yield self.normalize(idx, start, end, buf, ctx, bounds)
        if code:
            kind = b"code"
        else:
            kind = b"bss" if self.elf.get_section(idx)["sh_type"] == "SHT_NOBITS" else b"data"
        digest = _sha(kind, bytes(buf), "\n".join(r.token() + f"@{r.offset}" for r in relocs).encode())
        if not code:
            self.data.setdefault(digest, bytes(buf))
        return digest

    def normalize(
        self,
        idx: int,
        start: int,
        end: int,
        buf: bytearray,
        ctx: _Context,
        bounds: tuple[tuple[int, int], ...] | None,
    ) -> Generator:
        """Walk step: normalize relocations in [start, end) of section ``idx``; zero their sites in ``buf``."""
        out = []
        for r in self.relocs_in(idx, start, end):
            rtype = describe_reloc_type(r["r_info_type"], self.elf)
            site = r["r_offset"] - start
            size = _RELOC_SIZE.get(rtype, 4)
            buf[site : site + size] = bytes(len(buf[site : site + size]))
            pc_adjust = 0
            if bounds is not None and rtype in _PC_RELATIVE:
                insn_end = next((o + s for o, s in bounds if o <= site < o + s), site + size)
                pc_adjust = insn_end - site
            sym = self.symtab.get_symbol(r["r_info_sym"])
            target, addend = yield self.resolve(sym, r["r_addend"], pc_adjust, ctx)
            out.append(Reloc(site, rtype, target, addend))
        return out

    def resolve(self, sym, addend: int, pc_adjust: int, ctx: _Context) -> Generator:
        """Walk step: the normalized (target, addend) of one relocation."""
        shndx = sym["st_shndx"]
        bind = sym["st_info"]["bind"]
        if bind != "STB_LOCAL":
            if not isinstance(shndx, int):
                return f"sym:{sym.name}", addend
            sec = self.elf.get_section(shndx)
            if not _is_exec(sec) and not _is_write(sec) and sym["st_size"]:
                begin = sym["st_value"]
                ident = yield self.visit("ro", shndx, begin, begin + sym["st_size"], ctx)
                return f"sym:{sym.name}#{_content(ident)}", addend
            return f"sym:{sym.name}", addend
        if not isinstance(shndx, int):
            return f"abs:{sym.name}", addend

        target = sym["st_value"] + addend + pc_adjust
        sec = self.elf.get_section(shndx)
        if shndx == ctx.section and ctx.start <= target <= ctx.end:
            return "self", target - ctx.start
        if _is_exec(sec):
            fn = self.covering_symbol(shndx, target, ("STT_FUNC",))
            begin, finish = (fn["st_value"], fn["st_value"] + fn["st_size"]) if fn else (0, sec["sh_size"])
            ident = yield self.visit("fn", shndx, begin, finish, ctx)
            return ident, target - begin
        begin, finish = self.object_extent(shndx, target)
        if not _is_write(sec):
            # Read-only data is interchangeable by content, so only the
            # digest counts (the ro#n name only spells a cycle).
            ident = yield self.visit("ro", shndx, begin, finish, ctx)
            return f"ro:{_content(ident)}", target - begin
        ident = yield self.visit("rw", shndx, begin, finish, ctx)
        return ident, target - begin


def _content(ident: str) -> str:
    """The digest part of a ``name:digest`` identity, or the name inside a cycle."""
    return ident.partition(":")[2] or ident


@dataclass(frozen=True)
class _Context:
    section: int
    start: int
    end: int


def extract(obj_bytes: bytes, symbol: str, max_code_bytes: int | None = None) -> FunctionImage:
    """Extract ``symbol`` from an ELF relocatable object. Raises ``ExtractError``.

    With ``max_code_bytes``, a longer function raises ``function_too_large``
    before any disassembly or walking.
    """
    obj = _Object(obj_bytes)
    matches = [s for s in obj.symbols if s.name == symbol and isinstance(s["st_shndx"], int)]
    if not matches:
        raise ExtractError("symbol_missing", symbol)
    if len(matches) > 1:
        raise ExtractError("symbol_ambiguous", symbol)
    sym = matches[0]
    if sym["st_info"]["type"] != "STT_FUNC" or sym["st_size"] == 0:
        raise ExtractError("symbol_not_function", symbol)
    shndx = sym["st_shndx"]
    sec = obj.elf.get_section(shndx)
    if not _is_exec(sec) or not sec.name.startswith(".text") or sec["sh_type"] != "SHT_PROGBITS":
        raise ExtractError("symbol_not_in_text", f"{symbol} is in {sec.name}")

    start, size = sym["st_value"], sym["st_size"]
    if max_code_bytes is not None and size > max_code_bytes:
        raise ExtractError("function_too_large", f"{symbol} is {size} bytes")
    ctx = _Context(shndx, start, start + size)
    buf = bytearray(obj.section_bytes(shndx)[start : start + size])
    bounds = instruction_bounds(bytes(buf))
    relocs = _drive(obj.normalize(shndx, start, start + size, buf, ctx, bounds))
    return FunctionImage(
        symbol=symbol,
        binding=sym["st_info"]["bind"],
        # With one section per function this is the function's own alignment,
        # which decides where the linker may place it.
        align=sec["sh_addralign"],
        code=bytes(buf),
        relocs=tuple(relocs),
        instructions=bounds,
        data=dict(obj.data),
    )
