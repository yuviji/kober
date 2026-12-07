"""libclang token rules of the allow-list. Runs only in a child process.

``allowlist`` starts ``python -I tokenscan.py`` for each pass, writes one JSON
request to its stdin and reads one JSON reply. This file imports nothing from
the ``kober`` package, so the child starts in about 25 ms, and it sets its own
CPU, memory and file limits before it reads a single candidate token. A
libclang crash, hang or allocation storm therefore costs the validator one
``scan_error`` reject and nothing more.

libclang never sees a live directive either. ``check_text`` (in the parent)
has already refused nested splices and trigraphs; here line splices are
joined first, because a backslash-newline inside ``%:`` or ``#pragma`` would
otherwise rebuild a directive after the replacement, and then every ``#`` and
``%:`` becomes ``@``. Clang then defines no macros, opens no includes and
executes no pragmas, and the parse is linear in the input size. ``@`` stands
in for ``#`` in the rules below.
"""

from __future__ import annotations

import hashlib
import json
import re
import resource
import sys
from collections.abc import Iterable, Sequence

from clang import cindex

BANNED_IDENTIFIERS = frozenset(
    {
        "asm",
        "__asm",
        "__asm__",
        "_Pragma",
        "__has_include",
        "__has_include_next",
        "__has_embed",
        "__declspec",
        "__seg_fs",
        "__seg_gs",
    }
)

BANNED_DIRECTIVES = frozenset({"pragma", "include_next", "import", "embed", "ident", "sccs", "assert", "unassert"})

ALLOWED_ATTRIBUTES = frozenset({"unused", "aligned", "packed", "noinline"})

# Builtins that only express C semantics (arithmetic, hints, varargs, the
# library functions GCC already treats as builtins). Anything that reaches
# for machine state or specific instructions is out.
ALLOWED_BUILTINS = frozenset(
    {
        "__builtin_abs",
        "__builtin_add_overflow",
        "__builtin_assume_aligned",
        "__builtin_bswap16",
        "__builtin_bswap32",
        "__builtin_bswap64",
        "__builtin_clz",
        "__builtin_clzl",
        "__builtin_clzll",
        "__builtin_constant_p",
        "__builtin_ctz",
        "__builtin_ctzl",
        "__builtin_ctzll",
        "__builtin_expect",
        "__builtin_fabs",
        "__builtin_fabsf",
        "__builtin_ffs",
        "__builtin_ffsl",
        "__builtin_ffsll",
        "__builtin_huge_val",
        "__builtin_huge_valf",
        "__builtin_inf",
        "__builtin_inff",
        "__builtin_labs",
        "__builtin_memcmp",
        "__builtin_memcpy",
        "__builtin_memmove",
        "__builtin_memset",
        "__builtin_mul_overflow",
        "__builtin_nan",
        "__builtin_nanf",
        "__builtin_offsetof",
        "__builtin_parity",
        "__builtin_parityl",
        "__builtin_parityll",
        "__builtin_popcount",
        "__builtin_popcountl",
        "__builtin_popcountll",
        "__builtin_prefetch",
        "__builtin_strcmp",
        "__builtin_strlen",
        "__builtin_sub_overflow",
        "__builtin_trap",
        "__builtin_types_compatible_p",
        "__builtin_unreachable",
        "__builtin_va_arg",
        "__builtin_va_copy",
        "__builtin_va_end",
        "__builtin_va_list",
        "__builtin_va_start",
    }
)

# Candidate text echoed in a reject reason is cut to this many characters.
MAX_ECHO = 64


def clip(text: str) -> str:
    """``text`` if short, else its first 40 characters, ``~`` and 12 hex digits of its sha256."""
    if len(text) <= MAX_ECHO:
        return text
    digest = hashlib.sha256(text.encode("utf-8", errors="surrogatepass")).hexdigest()[:12]
    return f"{text[:40]}~{digest}"


# Translation phase 2, as GCC and clang read it: whitespace may sit between
# the backslash and the newline, and a newline is LF, CRLF or a lone CR.
SPLICE = re.compile(r"\\[ \t\f\v]*(?:\r\n|\r|\n)")
_DIRECTIVE_MARK = "@"
_CLANG_ARGS = ["-x", "c", "-std=c11", "-nostdinc", "-fno-trigraphs"]


def _tokens(text: str) -> list[cindex.Token]:
    """libclang tokens of ``text`` with every directive neutralized (see module doc)."""
    joined = SPLICE.sub("", text)
    if SPLICE.search(joined):
        raise ValueError("nested line splice reached the scan; check_text must reject it first")
    inert = joined.replace("%:", _DIRECTIVE_MARK).replace("#", _DIRECTIVE_MARK)
    path = "/kober-virtual/input.c"
    tu = cindex.Index.create().parse(
        path,
        args=_CLANG_ARGS,
        unsaved_files=[(path, inert)],
        options=cindex.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES,
    )
    return [t for t in tu.get_tokens(extent=tu.cursor.extent) if t.kind != cindex.TokenKind.COMMENT]


def _identifier_rule(spelling: str) -> str | None:
    if spelling in BANNED_IDENTIFIERS:
        return f"banned_token:{spelling}"
    if spelling.startswith("__builtin_") and spelling not in ALLOWED_BUILTINS:
        return f"banned_builtin:{clip(spelling)}"
    return None


def _common_rules(tokens: Sequence[cindex.Token]) -> str | None:
    """Rules that apply to both the raw and the preprocessed token stream."""
    prev = ""
    for tok in tokens:
        s = tok.spelling
        if tok.kind in (cindex.TokenKind.IDENTIFIER, cindex.TokenKind.KEYWORD):
            reason = _identifier_rule(s)
            if reason:
                return reason
        elif s in ("[", "<:") and prev in ("[", "<:"):
            return "banned_token:[["
        prev = s
    return None


def _include_target(tokens: Sequence[cindex.Token], i: int) -> str | None:
    """Spelling of the operand of the #include whose ``include`` token is tokens[i]."""
    line = tokens[i].location.line
    rest = [t for t in tokens[i + 1 : i + 64] if t.location.line == line]
    if not rest:
        return None
    first = rest[0]
    if first.kind == cindex.TokenKind.LITERAL and first.spelling.startswith('"'):
        return first.spelling
    if first.spelling == "<":
        parts = []
        for t in rest[1:]:
            if t.spelling == ">":
                return "<" + "".join(parts) + ">"
            parts.append(t.spelling)
    return None


def raw_rules(files: Sequence[tuple[str, Sequence[str]]]) -> str | None:
    """Directive, include and identifier rules on unexpanded sources.

    ``files`` is a list of (text, the include spellings that file may use).
    """
    for text, allowed_includes in files:
        tokens = _tokens(text)
        reason = _common_rules(tokens)
        if reason:
            return reason
        for i, tok in enumerate(tokens[:-1]):
            if tok.spelling != _DIRECTIVE_MARK:
                continue
            nxt = tokens[i + 1]
            word = nxt.spelling
            if word in BANNED_DIRECTIVES:
                return f"banned_directive:{word}"
            if i == 0 or tokens[i - 1].location.line != tok.location.line:
                # A GCC linemarker (`# 1 "f.h" 3`) can mark the rest of the file
                # as a system header, which silences -Werror=date-time and every
                # other diagnostic; `#line` renames the file. Neither has a use
                # in a single-function submission.
                if nxt.kind == cindex.TokenKind.LITERAL and word[:1].isdigit():
                    return "banned_directive:linemarker"
                if word == "line":
                    return "banned_directive:line"
            if word == "include":
                target = _include_target(tokens, i + 1)
                if target is None:
                    return "banned_include:computed"
                if target not in allowed_includes:
                    return f"banned_include:{clip(target)}"
    return None


def _attribute_names(tokens: Sequence[cindex.Token], i: int) -> Iterable[str] | None:
    """Names inside ``__attribute__((a, b(x), c))`` starting at tokens[i]."""
    if i + 2 >= len(tokens) or tokens[i + 1].spelling != "(" or tokens[i + 2].spelling != "(":
        return None
    names = []
    depth = 2
    expect_name = True
    for tok in tokens[i + 3 :]:
        s = tok.spelling
        if s == "(":
            depth += 1
        elif s == ")":
            depth -= 1
            if depth == 0:
                return names
        elif depth == 2 and s == ",":
            expect_name = True
            continue
        elif depth == 2 and expect_name:
            names.append(s)
        expect_name = False
    return None


def preprocessed_rules(text: str) -> str | None:
    """Attribute and identifier rules on GCC's ``-E -P`` output (all macros expanded)."""
    tokens = _tokens(text)
    reason = _common_rules(tokens)
    if reason:
        return reason
    for i, tok in enumerate(tokens):
        if tok.spelling not in ("__attribute__", "__attribute"):
            continue
        names = _attribute_names(tokens, i)
        if names is None:
            return "banned_attribute:malformed"
        for name in names:
            bare = name[2:-2] if name.startswith("__") and name.endswith("__") else name
            if bare not in ALLOWED_ATTRIBUTES:
                return f"banned_attribute:{clip(bare)}"
    return None


def _main() -> None:
    request = json.load(sys.stdin)
    limits = request["limits"]
    resource.setrlimit(resource.RLIMIT_CPU, (limits["cpu_seconds"], limits["cpu_seconds"] + 1))
    resource.setrlimit(resource.RLIMIT_AS, (limits["memory_bytes"], limits["memory_bytes"]))
    resource.setrlimit(resource.RLIMIT_FSIZE, (limits["output_bytes"], limits["output_bytes"]))
    resource.setrlimit(resource.RLIMIT_NOFILE, (limits["open_files"], limits["open_files"]))
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    resource.setrlimit(resource.RLIMIT_STACK, (limits["stack_bytes"], limits["stack_bytes"]))
    rules = {"raw": raw_rules, "preprocessed": preprocessed_rules}[request["op"]]
    json.dump({"reason": rules(*request["args"])}, sys.stdout)


if __name__ == "__main__":
    _main()
