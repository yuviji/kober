"""Source allow-list (proposal 4.2 step 1).

Three passes, each returning a stable reject code or None:

* ``check_text``: rules on the raw text (size, NUL, trigraphs, ``_Pragma``).
* ``scan_raw``: libclang tokens of the unexpanded source. This is the only
  place directives are visible, so it owns the ``#include``/``#pragma`` rules.
* ``scan_preprocessed``: libclang tokens of GCC's ``-E -P`` output (GCC runs
  inside the sandbox). Macros and token pasting cannot hide anything there,
  so it owns the attribute rules and repeats the identifier rules.

libclang runs in this process, so it never sees a live directive: every
``#`` and ``%:`` is replaced by ``@`` before parsing. Clang then defines no
macros, opens no includes and executes no pragmas (``#pragma clang __debug
crash`` would otherwise take the validator down), and the parse is linear in
the input size. ``@`` stands in for ``#`` in the token rules below.

Reject codes look like ``banned_token:__asm__`` or ``banned_attribute:section``
and never contain host paths, so two validators produce the same string.
"""

from __future__ import annotations

import re
from collections.abc import Iterable, Sequence
from functools import lru_cache

from clang import cindex

from kober.checker.flags import CONTEXT_HEADER_NAME, SANDBOX_INCLUDE, SOURCE_NAME

MAX_SOURCE_BYTES = 64 * 1024
# Legit sources expand to a few times their size at most; this bounds the
# in-process libclang pass however clever the macros are.
MAX_PREPROCESSED_BYTES = 256 * 1024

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

BANNED_DIRECTIVES = frozenset(
    {"pragma", "include_next", "import", "embed", "ident", "sccs", "assert", "unassert"}
)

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

_TRIGRAPH = re.compile(r"\?\?[=/'()!<>\-]")
_PRAGMA_OPERATOR = re.compile(r"\b_Pragma\b")
_SPLICE = re.compile(r"\\[ \t]*\r?\n")
_DIRECTIVE_MARK = "@"


@lru_cache(maxsize=1)
def _index() -> cindex.Index:
    return cindex.Index.create()


@lru_cache(maxsize=1)
def pinned_header_names() -> frozenset[str]:
    from kober.checker.toolchain import headers_dir

    root = headers_dir()
    return frozenset(p.relative_to(root).as_posix() for p in root.rglob("*.h"))


def check_text(text: str, *, what: str = "source", limit: int = MAX_SOURCE_BYTES) -> str | None:
    data = text.encode("utf-8", errors="surrogatepass")
    if len(data) > limit:
        return f"{what}_too_large"
    if "\0" in text:
        return f"{what}_has_nul"
    if _TRIGRAPH.search(text):
        return "banned_token:trigraph"
    if _PRAGMA_OPERATOR.search(_SPLICE.sub("", text)):
        return "banned_token:_Pragma"
    return None


def _tokens(text: str) -> list[cindex.Token]:
    """libclang tokens of ``text`` with every directive neutralized (see module doc)."""
    inert = text.replace("%:", _DIRECTIVE_MARK).replace("#", _DIRECTIVE_MARK)
    path = "/kober-virtual/input.c"
    tu = _index().parse(
        path,
        args=["-x", "c", "-std=c11", "-nostdinc"],
        unsaved_files=[(path, inert)],
        options=cindex.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES,
    )
    return [t for t in tu.get_tokens(extent=tu.cursor.extent) if t.kind != cindex.TokenKind.COMMENT]


def _identifier_rule(spelling: str) -> str | None:
    if "\\" in spelling:
        return "banned_token:line_splice_in_identifier"
    if spelling in BANNED_IDENTIFIERS:
        return f"banned_token:{spelling}"
    if spelling.startswith("__builtin_") and spelling not in ALLOWED_BUILTINS:
        return f"banned_builtin:{spelling}"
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


def scan_raw(source: str, context_header: str | None) -> str | None:
    """Directive, include and identifier rules on the unexpanded token stream."""
    allowed = {f"<{n}>" for n in pinned_header_names()}
    files = [(SOURCE_NAME, source, allowed | ({f'"{CONTEXT_HEADER_NAME}"'} if context_header is not None else set()))]
    if context_header is not None:
        files.append((CONTEXT_HEADER_NAME, context_header, allowed))

    for _, text, allowed_includes in files:
        tokens = _tokens(text)
        reason = _common_rules(tokens)
        if reason:
            return reason
        for i, tok in enumerate(tokens[:-1]):
            if tok.spelling != _DIRECTIVE_MARK:
                continue
            word = tokens[i + 1].spelling
            if word in BANNED_DIRECTIVES:
                return f"banned_directive:{word}"
            if word == "include":
                target = _include_target(tokens, i + 1)
                if target is None:
                    return "banned_include:computed"
                if target not in allowed_includes:
                    return f"banned_include:{target}"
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


def scan_preprocessed(text: str) -> str | None:
    """Attribute and identifier rules on GCC's -E -P output (all macros expanded)."""
    reason = check_text(text, what="preprocessed", limit=MAX_PREPROCESSED_BYTES)
    if reason:
        return reason
    for line in text.splitlines():
        stripped = line.lstrip()
        if stripped.startswith("#") or stripped.startswith("%:"):
            word = stripped.lstrip("#%: \t").split(" ", 1)[0] or "unknown"
            return f"banned_directive:{word}"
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
                return f"banned_attribute:{bare}"
    return None


def check_dependencies(deps_text: str, has_context: bool) -> str | None:
    """Every file GCC opened must be the source, the context header, or a pinned header."""
    body = deps_text.replace("\\\n", " ")
    _, _, files = body.partition(":")
    allowed = {SOURCE_NAME} | {f"{SANDBOX_INCLUDE}/{n}" for n in pinned_header_names()}
    if has_context:
        allowed.add(CONTEXT_HEADER_NAME)
    for path in files.split():
        if path not in allowed:
            return "banned_include:unexpected_file"
    return None
