"""Source allow-list (proposal 4.2 step 1).

Three passes, each returning a stable reject code or None:

* ``check_text``: byte-level rules on the raw text (size, NUL, trigraphs).
* ``scan_raw``: libclang tokens of the unexpanded source. This is the only
  place directives are visible, so it owns ``#include``/``#pragma`` rules.
* ``scan_preprocessed``: libclang tokens of GCC's ``-E -P`` output. Token
  pasting or macros cannot hide anything here, so it owns attributes, and
  repeats the banned-identifier rules.

Reject codes look like ``banned_token:__asm__`` or ``banned_attribute:section``
and never contain host paths, so two validators produce the same string.
"""

from __future__ import annotations

import re
from collections.abc import Iterable, Sequence
from functools import lru_cache

from clang import cindex

from kober.checker.flags import CONTEXT_HEADER_NAME, SOURCE_NAME

MAX_SOURCE_BYTES = 64 * 1024
MAX_PREPROCESSED_BYTES = 2 * 1024 * 1024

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

_TRIGRAPH = re.compile(rb"\?\?[=/'()!<>\-]")
_VIRTUAL_DIR = "/kober-virtual"


@lru_cache(maxsize=1)
def _index() -> cindex.Index:
    return cindex.Index.create()


@lru_cache(maxsize=1)
def pinned_header_names() -> frozenset[str]:
    from kober.checker.toolchain import headers_dir

    root = headers_dir()
    return frozenset(p.relative_to(root).as_posix() for p in root.rglob("*.h"))


def check_text(text: str, *, what: str = "source") -> str | None:
    data = text.encode("utf-8", errors="surrogatepass")
    if len(data) > MAX_SOURCE_BYTES:
        return f"{what}_too_large"
    if b"\0" in data:
        return f"{what}_has_nul"
    if _TRIGRAPH.search(data):
        return "banned_token:trigraph"
    return None


def _tokens(name: str, text: str, extra_files: Sequence[tuple[str, str]] = ()) -> list[cindex.Token]:
    from kober.checker.toolchain import headers_dir

    path = f"{_VIRTUAL_DIR}/{name}"
    unsaved = [(path, text), *((f"{_VIRTUAL_DIR}/{n}", t) for n, t in extra_files)]
    tu = _index().parse(
        path,
        args=["-x", "c", "-std=c11", "-nostdinc", "-isystem", str(headers_dir())],
        unsaved_files=unsaved,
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
        elif tok.kind == cindex.TokenKind.PUNCTUATION:
            if s == "[" and prev == "[":
                return "banned_token:[["
        prev = s
    return None


def _include_target(tokens: Sequence[cindex.Token], i: int) -> str | None:
    """Spelling of the operand of the #include at tokens[i] (the `include`)."""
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
    files = [(SOURCE_NAME, source)]
    if context_header is not None:
        files.append((CONTEXT_HEADER_NAME, context_header))
    allowed_includes = {f"<{n}>" for n in pinned_header_names()}
    if context_header is not None:
        allowed_includes.add(f'"{CONTEXT_HEADER_NAME}"')

    for name, text in files:
        others = [f for f in files if f[0] != name]
        tokens = _tokens(name, text, others)
        reason = _common_rules(tokens)
        if reason:
            return reason
        for i, tok in enumerate(tokens[:-1]):
            if tok.spelling not in ("#", "%:"):
                continue
            nxt = tokens[i + 1]
            if nxt.spelling in BANNED_DIRECTIVES:
                return f"banned_directive:{nxt.spelling}"
            if nxt.spelling == "include":
                target = _include_target(tokens, i + 1)
                if target is None:
                    return "banned_include:computed"
                if target not in allowed_includes or name == CONTEXT_HEADER_NAME and target.startswith('"'):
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
    if len(text.encode()) > MAX_PREPROCESSED_BYTES:
        return "preprocessed_too_large"
    for line in text.splitlines():
        stripped = line.lstrip()
        if stripped.startswith("#") or stripped.startswith("%:"):
            word = stripped.lstrip("#%: \t").split(" ", 1)[0] or "unknown"
            return f"banned_directive:{word}"
    tokens = _tokens("preprocessed.i", text)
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
    from kober.checker.flags import SANDBOX_INCLUDE

    body = deps_text.replace("\\\n", " ")
    _, _, files = body.partition(":")
    allowed = {SOURCE_NAME} | {f"{SANDBOX_INCLUDE}/{n}" for n in pinned_header_names()}
    if has_context:
        allowed.add(CONTEXT_HEADER_NAME)
    for path in files.split():
        if path not in allowed:
            return "banned_include:unexpected_file"
    return None
