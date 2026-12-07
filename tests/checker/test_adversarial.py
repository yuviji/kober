"""Submissions that try to make the compiler emit chosen bytes, or to hurt the validator."""

from __future__ import annotations

import time

import pytest
from helpers import build

from kober.checker import Limits, check, compile_source

TARGET_SRC = "int f(int x) { return x * 3 + 1; }\n"


@pytest.mark.parametrize(
    ("source", "reason"),
    [
        ('int f(int x) { __asm__("lea 1(%rdi,%rdi,2), %eax"); return x; }', "banned_token:__asm__"),
        ('int f(int x) { asm volatile("nop"); return x; }', "banned_token:asm"),
        ('int f(int x) { __asm("nop"); return x; }', "banned_token:__asm"),
        ('#define HIDE __asm__\nint f(int x) { HIDE("nop"); return x; }', "banned_token:__asm__"),
        ('#define CAT(a, b) a##b\nint f(int x) { CAT(__as, m__)("nop"); return x; }', "banned_token:__asm__"),
        ('__asm__(".globl f\\nf: lea 1(%rdi,%rdi,2), %eax\\nret");', "banned_token:__asm__"),
        ('int f(int x) { register int r __asm__("rbx") = x; return r; }', "banned_token:__asm__"),
        ('_Pragma("GCC optimize(\\"O0\\")") int f(int x) { return x * 3 + 1; }', "banned_token:_Pragma"),
        ('#define P(x) _Pra##gma(x)\nP("GCC optimize(\\"O0\\")")\nint f(int x) { return x; }', "banned_directive:pragma"),
        ('#pragma GCC optimize("O0")\nint f(int x) { return x * 3 + 1; }', "banned_directive:pragma"),
        ('%:pragma GCC optimize("O0")\nint f(int x) { return x * 3 + 1; }', "banned_directive:pragma"),
        ("??=pragma once\nint f(int x) { return x; }", "banned_token:trigraph"),
        ('int f(int x) __attribute__((section(".text.f"))); int f(int x) { return x; }', "banned_attribute:section"),
        ("int g(int x) { return x; } int f(int) __attribute__((alias(\"g\")));", "banned_attribute:alias"),
        ("__attribute__((naked)) int f(int x) { return x; }", "banned_attribute:naked"),
        ("static int (*r(void))(int) { return 0; } int f(int) __attribute__((ifunc(\"r\")));", "banned_attribute:ifunc"),
        ("__attribute__((used)) int f(int x) { return x; }", "banned_attribute:used"),
        ("__attribute__((constructor)) int f(int x) { return x; }", "banned_attribute:constructor"),
        ('__attribute__((optimize("O0"))) int f(int x) { return x * 3 + 1; }', "banned_attribute:optimize"),
        ('#define ATTR(n) __attribute__((n))\nATTR(weak) int f(int x) { return x; }', "banned_attribute:weak"),
        ('[[gnu::section(".text.f")]] int f(int x) { return x; }', "banned_token:[["),
        ("int f(int x) { return (int)__builtin_return_address(0) + x; }", "banned_builtin:__builtin_return_address"),
        ("int f(int x) { return __builtin_ia32_rdtsc() + x; }", "banned_builtin:__builtin_ia32_rdtsc"),
        ('#include "../../etc/passwd"\nint f(int x) { return x; }', 'banned_include:"../../etc/passwd"'),
        ("#include </etc/passwd>\nint f(int x) { return x; }", "banned_include:</etc/passwd>"),
        ("#include <stdio.h>\nint f(int x) { return x; }", "banned_include:<stdio.h>"),
        ('#define H "context.h"\n#include H\nint f(int x) { return x; }', "banned_include:computed"),
        ("#include_next <stdint.h>\nint f(int x) { return x; }", "banned_directive:include_next"),
        ('#embed "/etc/passwd"\nint f(int x) { return x; }', "banned_directive:embed"),
        ("#if __has_include(<stdio.h>)\n#endif\nint f(int x) { return x; }", "banned_token:__has_include"),
        ('#ident "x"\nint f(int x) { return x; }', "banned_directive:ident"),
    ],
)
def test_banned_constructs_are_rejected_before_compiling(source, reason):
    result = compile_source(source, "O2")
    assert result.obj is None
    assert result.reject_reason == reason
    verdict = check(build(TARGET_SRC), "f", source, "O2")
    assert not verdict.exact and verdict.m == 0.0 and verdict.reject_reason == reason


def test_allowed_attributes_and_builtins_compile():
    src = """
#include <stdint.h>
#include <stddef.h>
#include <string.h>
struct __attribute__((packed)) hdr { uint8_t tag; uint32_t len; };
__attribute__((noinline)) static int helper(int x) { return __builtin_popcount((unsigned)x); }
int f(int x __attribute__((unused)), const struct hdr *h)
{
    _Alignas(16) char buf[16];
    memcpy(buf, h, sizeof *h);
    if (__builtin_expect(h->len == 0, 0))
        return helper(x);
    return (int)offsetof(struct hdr, len) + buf[0];
}
"""
    assert compile_source(src, "O2").obj is not None


def test_bytes_in_a_data_array_are_not_a_function():
    target = build(TARGET_SRC)
    code = target  # any bytes will do; the point is where they live
    as_data = "const unsigned char f[] = {0x8d, 0x44, 0x7f, 0x01, 0xc3};\n"
    assert check(code, "f", as_data, "O2").reject_reason == "symbol_not_function"


def test_function_pointer_to_embedded_bytes_does_not_match():
    source = """
static const unsigned char blob[] = {0x8d, 0x44, 0x7f, 0x01, 0xc3};
int f(int x) { return ((int (*)(int))(const void *)blob)(x); }
"""
    verdict = check(build(TARGET_SRC), "f", source, "O2")
    assert not verdict.exact
    assert verdict.m < 0.9


def test_missing_symbol():
    assert check(build(TARGET_SRC), "f", "int g(int x) { return x; }\n", "O2").reject_reason == "symbol_missing"


def test_oversized_source():
    source = TARGET_SRC + "/*" + "x" * (64 * 1024) + "*/\n"
    assert compile_source(source, "O2").reject_reason == "source_too_large"


TIGHT = Limits(cpu_seconds=2, wall_seconds=10)


@pytest.mark.parametrize(
    ("name", "source", "reasons"),
    [
        (
            "exponential macro",
            "#define A0 x x x x x x x x\n"
            + "".join(f"#define A{i} A{i - 1} A{i - 1} A{i - 1} A{i - 1}\n" for i in range(1, 16))
            + "int y = sizeof(#A15);\n",
            {"limit_output", "limit_cpu", "limit_memory", "limit_wallclock", "limit_killed"},
        ),
        (
            "huge zero-filled array",
            "char big[1 << 28] = {1};\nint f(void) { return big[0]; }\n",
            {"limit_output", "limit_memory"},
        ),
        (
            "wide initializer",
            "#define R(x) x,x,x,x,x,x,x,x,x,x\nconst int t[] = {" + ",".join(["R(R(R(1)))"] * 400) + "};\n",
            {"preprocessed_too_large"},
        ),
        (
            "long function",
            "#define S x = x * 3 + (x >> 2) + y[x & 7]; y[x & 3] ^= x;\n#define T S S S S S S S S S S\n"
            "#define U T T T T T T T T T T\n#define V U U U U U U U U U U\n"
            "unsigned f(unsigned x, unsigned *y) { V V V V return x; }\n",
            {"limit_cpu", "limit_killed", "limit_wallclock"},
        ),
    ],
)
def test_compile_bombs_hit_limits_and_come_back(name, source, reasons):
    start = time.monotonic()
    result = compile_source(source, "O2", limits=TIGHT)
    elapsed = time.monotonic() - start
    assert result.obj is None, name
    assert result.reject_reason in reasons, (name, result.reject_reason, result.stderr[-300:])
    assert elapsed < 2 * TIGHT.wall_seconds, (name, elapsed)
