"""Matches, misses, near misses, rodata and relocation differences.

Every "match" pair here is two genuinely different C sources; each test
compiles both with the pinned toolchain and checks the bytes itself.
"""

from __future__ import annotations

import pytest
from helpers import build, image, raw_section

from kober.checker import check, similarity

CLAMP_IF = """
int clamp(int x, int lo, int hi)
{
    if (x < lo)
        return lo;
    if (x > hi)
        return hi;
    return x;
}
"""
CLAMP_TERNARY = "int clamp(int v, int a, int b) { return v < a ? a : (v > b ? b : v); }\n"

SUM_FOR = "int sum(const int *a, int n) { int s = 0; for (int i = 0; i < n; i++) s += a[i]; return s; }\n"
SUM_WHILE = """
int sum(const int *values, int len)
{
    int acc = 0;
    int k = 0;
    while (k < len) {
        acc = acc + values[k];
        k++;
    }
    return acc;
}
"""

GREET_TERNARY = 'const char *greet(int n) { return n ? "hello" : "bye"; }\n'
GREET_IF = 'const char *greet(int n) { if (n == 0) return "bye"; return "hello"; }\n'
GREET_OTHER_STRING = 'const char *greet(int n) { return n ? "hellO" : "bye"; }\n'

SWITCH_A = """
int op(int x, int y)
{
    switch (x) {
    case 0: return y + 1;
    case 1: return y * 3;
    case 2: return y - 7;
    case 3: return y ^ 5;
    case 4: return y << 3;
    case 5: return y / 3;
    case 6: return y % 5;
    default: return 0;
    }
}
"""
SWITCH_REORDERED = """
int op(int x, int y)
{
    switch (x) {
    case 6: return y % 5;
    case 4: return y << 3;
    case 0: return y + 1;
    case 2: return y - 7;
    case 1: return y * 3;
    case 5: return y / 3;
    case 3: return y ^ 5;
    }
    return 0;
}
"""
SWITCH_SWAPPED = SWITCH_A.replace(
    "case 0: return y + 1;\n    case 1: return y * 3;",
    "case 0: return y * 3;\n    case 1: return y + 1;",
)

HASH = """
unsigned mix(const unsigned char *s, int n)
{
    unsigned x = 2166136261u;
    for (int i = 0; i < n; i++) {
        x ^= s[i];
        x *= 16777619u;
    }
    x ^= x >> 13;
    x *= 0x5bd1e995u;
    x ^= x >> 15;
    return x;
}
"""


@pytest.mark.parametrize(
    ("symbol", "a", "b", "tiers"),
    [
        ("clamp", CLAMP_IF, CLAMP_TERNARY, ["O2", "Os"]),
        ("sum", SUM_FOR, SUM_WHILE, ["O0", "O1", "O2", "Os"]),
        ("greet", GREET_TERNARY, GREET_IF, ["O1", "O2", "Os"]),
        ("op", SWITCH_A, SWITCH_REORDERED, ["O2"]),
    ],
)
def test_different_sources_same_bytes(symbol, a, b, tiers):
    assert a != b
    for tier in tiers:
        target = build(a, tier)
        verdict = check(target, symbol, b, tier, task_id=f"{symbol}-{tier}", hotkey="hk")
        assert verdict.exact, (tier, verdict)
        assert verdict.m == 1.0
        assert verdict.reject_reason is None
        # Independent of the extractor: the function sections are byte-identical.
        assert raw_section(target, f".text.{symbol}") == raw_section(build(b, tier), f".text.{symbol}")


def test_string_order_does_not_matter_but_string_content_does():
    a, b = build(GREET_TERNARY), build(GREET_IF)
    # The two objects lay out their strings in a different order...
    assert raw_section(a, ".rodata.greet.str1.1") != raw_section(b, ".rodata.greet.str1.1")
    # ...but they reference the same strings, so they match.
    assert check(a, "greet", GREET_IF, "O2").exact

    other = image(GREET_OTHER_STRING, "greet")
    target = image(GREET_TERNARY, "greet")
    assert other.code == target.code  # identical machine code
    verdict = check(a, "greet", GREET_OTHER_STRING, "O2")
    assert not verdict.exact  # one changed string literal byte is not a match
    assert 0 < verdict.m < 1


def test_jump_table_content_is_compared():
    target = build(SWITCH_A)
    assert check(target, "op", SWITCH_REORDERED, "O2").exact
    verdict = check(target, "op", SWITCH_SWAPPED, "O2")
    assert not verdict.exact
    assert verdict.m >= 0.9


def test_relocation_target_name_is_compared():
    foo = "int foo(int); int g(int x) { return foo(x) + 1; }\n"
    bar = "int bar(int); int g(int x) { return bar(x) + 1; }\n"
    assert image(foo, "g").code == image(bar, "g").code
    assert not check(build(foo), "g", bar, "O2").exact
    assert check(build(foo), "g", "int foo(int q); int g(int y) { return 1 + foo(y); }\n", "O2").exact


def test_static_variables_match_up_to_renaming_but_not_merging():
    target = build("static int a, b; int cnt(int x) { a += x; b -= x; return a + b; }\n")
    renamed = "static int q, r; int cnt(int x) { q += x; r -= x; return q + r; }\n"
    merged = "static int a; static int b; int cnt(int x) { a += x; a -= x; return a + a; }\n"
    assert check(target, "cnt", renamed, "O2").exact
    assert not check(target, "cnt", merged, "O2").exact


def test_different_function_is_not_a_match():
    verdict = check(build(SUM_FOR), "sum", "int sum(const int *a, int n) { return n ? a[0] : 0; }\n", "O2")
    assert not verdict.exact
    assert verdict.m < 0.9
    assert verdict.reject_reason is None


def test_near_miss_scores_between_point_nine_and_one():
    target = image(HASH, "mix")
    near = image(HASH.replace("x >> 15", "x >> 16"), "mix")
    assert len(target.instructions) >= 12
    m = similarity(target, near)
    assert 0.9 <= m < 1.0
    verdict = check(build(HASH), "mix", HASH.replace("x >> 15", "x >> 16"), "O2")
    assert not verdict.exact
    assert verdict.m == round(m, 6)


def test_wrong_tier_is_not_a_match():
    assert not check(build(SUM_FOR, "O2"), "sum", SUM_FOR, "O1").exact


def test_context_header_is_usable():
    header = "struct pt { int x; int y; };\n"
    src = '#include "context.h"\nint dot(const struct pt *a, const struct pt *b)\n{ return a->x * b->x + a->y * b->y; }\n'
    target = build(src, header=header)
    assert check(target, "dot", src, "O2", context_header=header).exact
    # Without the header the include is not allowed.
    assert check(target, "dot", src, "O2").reject_reason == 'banned_include:"context.h"'
