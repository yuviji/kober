"""Pure helpers for make_pair.py: C tokens, DWARF line rows, edit operations.

Kept free of the checker's sandbox so they can be unit-tested anywhere.
"""

from __future__ import annotations

import io
import re
from dataclasses import dataclass

from rapidfuzz.distance import Levenshtein

# Longest first, so `<<=` is one token and `<<` is not two.
_PUNCT = [
    "<<=", ">>=", "...", "->", "++", "--", "<<", ">>", "<=", ">=", "==", "!=", "&&", "||",
    "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "##",
]  # fmt: skip
_TOKEN = re.compile(
    r"""
    (?P<ident>[A-Za-z_]\w*)
  | (?P<number>\.?\d(?:[eEpP][+-]|[\w.])*)
  | (?P<string>"(?:\\.|[^"\\])*")
  | (?P<char>'(?:\\.|[^'\\])*')
  | (?P<punct>""" + "|".join(re.escape(p) for p in _PUNCT) + r"""|.)
    """,
    re.VERBOSE,
)


def tokens(line: str) -> list[tuple[int, int]]:
    """(1-based column, length) of every C token on one line; whitespace is skipped."""
    out = []
    for m in _TOKEN.finditer(line):
        if m.group().isspace():
            continue
        out.append((m.start() + 1, m.end() - m.start()))
    return out


def token_len_at(source: str, line: int, col: int) -> int | None:
    """Length of the C token that starts at (line, col), or None if no token starts there."""
    lines = source.split("\n")
    if not 1 <= line <= len(lines):
        return None
    for start, length in tokens(lines[line - 1]):
        if start == col:
            return length
    return None


@dataclass(frozen=True)
class Row:
    address: int
    line: int
    col: int


def span_for(rows: list[Row], address: int) -> tuple[Row, bool] | None:
    """The row that governs `address` and whether it is inherited.

    `rows` are one sequence's rows in program order (end_sequence excluded).
    Several rows can sit at one address (GCC emits views); the last is the one
    in force. With no row at the address, the DWARF rule applies: the last row
    at the highest lower address stays in force.
    """
    exact = [r for r in rows if r.address == address]
    if exact:
        return exact[-1], False
    lower = [r for r in rows if r.address < address]
    if not lower:
        return None
    top = max(r.address for r in lower)
    return [r for r in lower if r.address == top][-1], True


def line_rows(obj: bytes) -> list[Row]:
    """Rows of the single line-number sequence in a -g relocatable object.

    Raises ValueError if there is not exactly one sequence: with several
    functions the unlinked addresses of different sections would collide.
    """
    from elftools.elf.elffile import ELFFile

    dwarf = ELFFile(io.BytesIO(obj)).get_dwarf_info()
    sequences: list[list[Row]] = [[]]
    for cu in dwarf.iter_CUs():
        for entry in dwarf.line_program_for_CU(cu).get_entries():
            st = entry.state
            if st is None:
                continue
            if st.end_sequence:
                sequences.append([])
            else:
                sequences[-1].append(Row(st.address, st.line, st.column))
    sequences = [s for s in sequences if s]
    if len(sequences) != 1:
        raise ValueError(f"expected one line sequence, found {len(sequences)}")
    return sequences[0]


_DEC = re.compile(r"(?<![\w.])(\d+)(?![\w.])")


def intel(mnemonic: str, op_str: str) -> str:
    """Capstone's Intel text in objdump's compact style: no spaces in operands, hex immediates."""
    ops = op_str.replace(", ", ",").replace(" + ", "+").replace(" - ", "-").replace(" * ", "*")
    ops = _DEC.sub(lambda m: hex(int(m.group(1))), ops)
    return f"{mnemonic} {ops}".strip()


def edit_ops(target: list[str], candidate: list[str]) -> list[tuple[str, int | None, int | None]]:
    """Levenshtein operations over two token lists: (op, target_index, candidate_index).

    op is equal, sub, ins (candidate only) or del (target only). The count of
    non-equal operations is the edit distance the checker's m uses.
    """
    out: list[tuple[str, int | None, int | None]] = []
    for tag, i1, i2, j1, j2 in Levenshtein.opcodes(target, candidate):
        if tag == "equal":
            out += [("equal", i1 + k, j1 + k) for k in range(i2 - i1)]
        elif tag == "replace":
            n = min(i2 - i1, j2 - j1)
            out += [("sub", i1 + k, j1 + k) for k in range(n)]
            out += [("del", i1 + k, None) for k in range(n, i2 - i1)]
            out += [("ins", None, j1 + k) for k in range(n, j2 - j1)]
        elif tag == "delete":
            out += [("del", i1 + k, None) for k in range(i2 - i1)]
        else:
            out += [("ins", None, j1 + k) for k in range(j2 - j1)]
    return out


def changed_lines(a: str, b: str) -> list[int]:
    """1-based line numbers of `b` that differ from `a` (line counts may differ)."""
    al, bl = a.split("\n"), b.split("\n")
    return [i + 1 for i, line in enumerate(bl) if i >= len(al) or al[i] != line]
