"""Regression tests for the attacks in the checker review (one test per row of its findings)."""

from __future__ import annotations

import json
import time

import pytest
from helpers import build, image, raw_build

from kober.checker import (
    HostFault,
    Limits,
    ToolchainError,
    allowlist,
    check,
    checker_version,
    compare,
    compile_source,
    extract,
)
from kober.checker import toolchain as tc
from kober.checker.sandbox import run_gcc

TARGET_SRC = "int f(int x){return x*3+1;}\n"


@pytest.fixture(scope="module")
def target() -> bytes:
    return build(TARGET_SRC)


# Finding 1: a line splice must not rebuild a directive that libclang then executes.
@pytest.mark.parametrize(
    ("source", "reason"),
    [
        ("%\\\n:pragma clang __debug crash\nint f(int x){return x*3+1;}\n", "banned_directive:pragma"),
        ("%\\\n:pragma clang __debug llvm_fatal_error\nint f(int x){return x*3+1;}\n", "banned_directive:pragma"),
        ("%\\\n:pragma clang __debug overflow_stack\nint f(int x){return x*3+1;}\n", "banned_directive:pragma"),
        ('%\\\n:include "/dev/zero"\nint f(int x){return x*3+1;}\n', 'banned_include:"/dev/zero"'),
        ('%\\\n:include "/etc/hostname"\nint f(int x){return x*3+1;}\n', 'banned_include:"/etc/hostname"'),
        ("%\\ \t\r\n:pragma clang __debug crash\nint f(int x){return x*3+1;}\n", "banned_directive:pragma"),
        ("%\\\r:pragma clang __debug crash\nint f(int x){return x*3+1;}\n", "banned_directive:pragma"),
        ("#\\\npragma clang __debug crash\nint f(int x){return x*3+1;}\n", "banned_directive:pragma"),
        # One pass of joining leaves `%\` newline `:`; libclang would splice it again.
        ("%\\\\\n\n:pragma clang __debug crash\nint f(int x){return x*3+1;}\n", "banned_token:nested_line_splice"),
        # A trigraph that only exists once the splice is joined.
        ("?\\\n?=pragma clang __debug crash\nint f(int x){return x*3+1;}\n", "banned_token:trigraph"),
    ],
)
def test_spliced_directives_come_back_as_verdicts(target, source, reason):
    verdict = check(target, "f", source, "O2", hotkey="attacker")
    assert (verdict.exact, verdict.m, verdict.reject_reason) == (False, 0.0, reason)


def test_a_dying_scan_child_is_a_scan_error_not_a_crash():
    source = "int f(int x){return x*3+1;}\n"
    assert allowlist.scan_raw(source, None) is None
    # A soft CPU limit of 0 s: the child dies of SIGXCPU as soon as it sets it.
    # (A child starved of memory exits 75 instead, which is host_memory; see test_review_r3.)
    starved = Limits(cpu_seconds=0, wall_seconds=20.0, memory_bytes=1 << 30, output_bytes=1 << 20, open_files=64)
    assert allowlist.scan_raw(source, None, limits=starved) == "scan_error"
    assert allowlist.scan_preprocessed(source, limits=starved) == "scan_error"


def test_a_scan_child_out_of_wall_clock_is_a_host_fault():
    """r2 finding 3: running out of wall clock says the host is starved, not that the source is bad."""
    instant = Limits(cpu_seconds=10, wall_seconds=0.001, memory_bytes=1 << 30, output_bytes=1 << 20, open_files=64)
    start = time.monotonic()
    with pytest.raises(HostFault) as fault:
        allowlist.scan_raw("int f(int x){return x;}\n", None, limits=instant)
    assert fault.value.reason == "host_wallclock"
    assert time.monotonic() - start < 5


# Finding 2: the verdict must not depend on the validator's clock.
@pytest.mark.parametrize(
    "source",
    [
        "int f(void){ return __TIME__[7]; }\n",
        "int f(void){ return __DATE__[10]; }\n",
        "int f(void){ return __TIMESTAMP__[18]; }\n",
        "#define C(a,b) a##b\nint f(void){ return C(__TI,ME__)[7]; }\n",
        "#define C(a,b) a##b\nint f(void){ return C(__DA,TE__)[10]; }\n",
        "#define C(a,b) a##b\nint f(void){ return C(__TIME,STAMP__)[18]; }\n",
    ],
)
def test_clock_macros_are_rejected(source):
    target = build("int f(void){ return '3'; }\n")
    verdicts = {check(target, "f", source, "O2", task_id="t", hotkey="hk").to_json() for _ in range(2)}
    assert len(verdicts) == 1
    assert json.loads(verdicts.pop())["reject_reason"] == "banned_macro:date_time"


def test_sandbox_clock_is_pinned_to_the_epoch():
    """Behind -Werror=date-time: SOURCE_DATE_EPOCH=0 and work files dated 0."""
    run = run_gcc(
        ["-E", "-P", "-nostdinc", "-Wno-date-time", "-o", "pp.i", "src.c"],
        {"src.c": "__DATE__ __TIME__ __TIMESTAMP__\n"},
        ["pp.i"],
    )
    assert run.outputs["pp.i"].decode().split() == [
        '"Jan',
        "1",
        '1970"',
        '"00:00:00"',
        '"Thu',
        "Jan",
        "1",
        "00:00:00",
        '1970"',
    ]


# Finding 3: candidate input never escapes check() as an exception.
def test_lone_surrogate_is_a_verdict(target):
    assert check(target, "f", "/* \ud800 */ int f(int x){return x*3+1;}\n", "O2").reject_reason == "source_not_utf8"
    header_verdict = check(target, "f", '#include "context.h"\n' + TARGET_SRC, "O2", context_header="/* \udcff */\n")
    assert header_verdict.reject_reason == "context_header_not_utf8"


def test_unexpected_candidate_error_is_a_checker_error_verdict(target, monkeypatch):
    def broken(*args, **kwargs):
        raise RuntimeError("boom")

    monkeypatch.setattr(compare, "compile_source", broken)
    verdict = check(target, "f", TARGET_SRC, "O2")
    assert (verdict.exact, verdict.m, verdict.reject_reason) == (False, 0.0, "checker_error:RuntimeError")


def test_validator_problems_still_raise(target, monkeypatch):
    def no_toolchain(*args, **kwargs):
        raise ToolchainError("no bwrap")

    with pytest.raises(ValueError):
        check(target, "f", TARGET_SRC, "O9")
    monkeypatch.setattr(compare, "compile_source", no_toolchain)
    with pytest.raises(ToolchainError):
        check(target, "f", TARGET_SRC, "O2")


# Finding 4: TU-local callees are compared by content at any depth.
def _chain(depth: int) -> str:
    helpers = [f"__attribute__((noinline)) static int g{depth}(int x){{return x+5;}}"]
    for i in range(depth - 1, 0, -1):
        helpers.append(f"__attribute__((noinline)) static int g{i}(int x){{return g{i + 1}(x)*7+{i};}}")
    return "\n".join(helpers) + "\nint f(int x){return g1(x)+1;}\n"


@pytest.mark.parametrize("depth", [1, 5, 40])
def test_a_change_at_the_end_of_a_static_chain_is_seen(depth):
    target_src = _chain(depth)
    target = build(target_src)
    assert check(target, "f", target_src, "O2").exact
    verdict = check(target, "f", target_src.replace("x+5;", "x+99;"), "O2")
    assert not verdict.exact and verdict.m < 1.0


def test_a_back_edge_to_a_different_function_is_not_a_match():
    mutual = """
__attribute__((noinline)) static int a(int x);
__attribute__((noinline)) static int b(int x){return x>0?a(x-1)*3+2:0;}
__attribute__((noinline)) static int a(int x){return x>0?b(x-1)*5+1:1;}
int f(int x){return a(x);}
"""
    self_loop = mutual.replace("a(x-1)*3+2", "b(x-1)*3+2")
    target = build(mutual, "O1")
    assert check(target, "f", mutual, "O1").exact
    assert not check(target, "f", self_loop, "O1").exact


# Finding 5: checker_version covers the checker's code, its dependencies and its toolchain root.
def test_checker_version_carries_the_code_hash(monkeypatch):
    version = checker_version()
    assert version.split("+")[-1] == compare.code_hash()[:12]
    assert version.split("+")[-2] == tc.manifest_hash()[:12]
    before = compare.code_hash()
    real = compare.metadata.version
    monkeypatch.setattr(compare.metadata, "version", lambda d: "0.0" if d == "capstone" else real(d))
    assert compare.code_hash() != before


def test_a_tampered_toolchain_root_is_refused(tmp_path):
    root = tmp_path / "root"
    root.mkdir()
    (root / tc._READY_MARKER).write_text("{}")
    for rel in tc.PINNED_BINARIES:
        (root / rel).parent.mkdir(parents=True, exist_ok=True)
        (root / rel).write_bytes(b"not the pinned binary")
    with pytest.raises(ToolchainError, match="does not match pinned"):
        tc.root_dir(tmp_path)


# Finding 6: what a match does and does not cover (docs/checker.md).
@pytest.mark.parametrize(
    ("name", "target_src", "candidate_src", "exact"),
    [
        (
            "global writable data is compared by name, not contents",
            "int t[4]={1,2,3,4}; int f(int i){return t[i&3];}",
            "int t[4]={9,9,9,9}; int f(int i){return t[i&3];}",
            True,
        ),
        (
            "a defined global matches an extern of the same name",
            "int t[4]={1,2,3,4}; int f(int i){return t[i&3];}",
            "extern int t[4]; int f(int i){return t[i&3];}",
            True,
        ),
        (
            "TU-local writable data is compared by contents",
            "static int t[4]={1,2,3,4}; int f(int i){return t[i&3]++;}",
            "static int t[4]={9,9,9,9}; int f(int i){return t[i&3]++;}",
            False,
        ),
        (
            "function alignment is part of the match",
            TARGET_SRC,
            "__attribute__((aligned(64))) int f(int x){return x*3+1;}",
            False,
        ),
        (
            "aligned stays allowed on data",
            "int f(int x){ _Alignas(32) volatile int a[8]; a[0]=x; return a[0]; }",
            "int f(int x){ volatile int a[8] __attribute__((aligned(32))); a[0]=x; return a[0]; }",
            True,
        ),
    ],
)
def test_match_policy(name, target_src, candidate_src, exact):
    verdict = check(build(target_src), "f", candidate_src, "O2")
    assert verdict.reject_reason is None, name
    assert verdict.exact is exact, name


def test_alignment_is_read_from_the_function_section():
    assert image(TARGET_SRC, "f", "O2").align == 16
    assert image(TARGET_SRC, "f", "Os").align == 1
    assert image("__attribute__((aligned(64))) int f(int x){return x;}", "f").align == 64


# Finding 9: the review's allow-list probes.
@pytest.mark.parametrize(
    ("source", "reason"),
    [
        (
            'int f(int x) __attri\\\nbute__((section(".text.zz")));\nint f(int x){return x;}\n',
            "banned_attribute:section",
        ),
        ('int f(int x) __attribute((section(".text.zz")));\nint f(int x){return x;}\n', "banned_attribute:section"),
        ('int f(int x) __attribute__((,section(".text.zz")));\nint f(int x){return x;}\n', "banned_attribute:section"),
        (
            'int f(int x) __attribute__((__section__(".text.zz")));\nint f(int x){return x;}\n',
            "banned_attribute:section",
        ),
        (
            'int f(int x) __attribute__((aligned(sizeof(struct{int a __attribute__((section("x")));}))));\n'
            "int f(int x){return x;}\n",
            "banned_attribute:section",
        ),
        (
            '#define S(x) #x\n#define P(x) _Pr##agma(S(x))\nP(GCC optimize("O0"))\nint f(int x){return x;}\n',
            "banned_directive:pragma",
        ),
        (
            '#define C(a,b) a##b\nC(_,Pragma)("GCC optimize(\\"O0\\")")\nint f(int x){return x;}\n',
            "banned_directive:pragma",
        ),
        ('int f(int x){ __as\\\nm__("nop"); return x;}\n', "banned_token:__asm__"),
        ('#define R(r) __asm__(r)\nint f(int x){ register int y R("rbx") = x; return y; }\n', "banned_token:__asm__"),
        ('<:<:gnu::section(".text.zz")]] int f(int x){return x;}\n', "banned_token:[["),
        ('[ [gnu::section(".text.zz")] ] int f(int x){return x;}\n', "banned_token:[["),
        ('#define L [\nL L gnu::section(".text.zz")]] int f(int x){return x;}\n', "banned_token:[["),
        (
            "#define C(a,b) a##b\nint f(int x){ return (long)C(__builtin_,frame_address)(0)+x;}\n",
            "banned_builtin:__builtin_",
        ),
        ("int f(int x){ return __builtin_choose_expr(1,x,0);}\n", "banned_builtin:__builtin_choose_expr"),
        ('#include "context.h"\nint f(int x){return x;}\n', 'banned_include:"context.h"'),
        ('%:include "../../../etc/hostname"\nint f(int x){return x;}\n', 'banned_include:"../../../etc/hostname"'),
        ("#include <./stdint.h>\nint f(int x){return x;}\n", "banned_include:<./stdint.h>"),
        ("__attribute__((cold)) int f(int x){return x;}\n", "banned_attribute:cold"),
        (
            'int f(int x) __attribute__((unused, section(".text.zz")));\nint f(int x){return x;}\n',
            "banned_attribute:section",
        ),
        ("int f(void){ return *(__seg_fs int*)0; }\n", "banned_token:__seg_fs"),
        ('#if 0\n#pragma GCC optimize("O0")\n#endif\nint f(int x){return x;}\n', "banned_directive:pragma"),
        (
            "int f(int x){ typeof(int __attribute__((vector_size(16)))) v = {x}; return v[0]; }\n",
            "banned_attribute:vector_size",
        ),
        ("typedef int ti __attribute__((mode(TI))); ti f(ti x){return x;}\n", "banned_attribute:mode"),
        ("#assert machine(x86)\nint f(int x){return x;}\n", "banned_directive:assert"),
        # A universal character name cannot spell a basic character, so not __asm__ either.
        ('int f(int x){ __\\u0061sm__("nop"); return x;}\n', "preprocess_error"),
    ],
)
def test_review_allowlist_probes_are_rejected(source, reason):
    assert compile_source(source, "O2").reject_reason == reason


@pytest.mark.parametrize(
    "source",
    [
        '#include <stdint.h> "/etc/passwd"\nint f(int x){return x;}\n',
        "_Thread_local int t; int f(void){return t;}\n",
        "unsigned __int128 f(unsigned long a, unsigned long b){return (unsigned __int128)a*b;}\n",
        "int f(x) int x; { return x*3+1; }\n",
        "int f(int x){ return __extension__ ({ int y = x; y*3+1; }); }\n",
        "#warning hi\nint f(int x){return x;}\n",
    ],
)
def test_review_probes_that_are_plain_c_compile(source):
    assert compile_source(source, "O2").obj is not None


# The review's false-match pairs, beyond the ones in test_compare.py.
@pytest.mark.parametrize(
    ("target_src", "candidate_src", "exact"),
    [
        ("extern int g[4]; int f(void){return g[1];}", "extern int g[4]; int f(void){return g[2];}", False),
        (
            "const int t[4]={1,2,3,4}; int f(int i){return t[i&3];}",
            "const int t[4]={1,2,3,5}; int f(int i){return t[i&3];}",
            False,
        ),
        (
            "static int t[4]={1,2,3,4}; int f(int i){return t[i&3]++;}",
            "static int zz[4]={1,2,3,4}; int f(int i){return zz[i&3]++;}",
            True,
        ),
        (TARGET_SRC, "int f(int x){return x*3+1;} int g(int x){return x;}", True),
        (
            "__attribute__((noinline)) static int h(int x){return x+1;} int f(int x){return h(x)*2;}",
            "__attribute__((noinline)) static int k(int x){return x+1;} int f(int x){return k(x)*2;}",
            True,
        ),
        (
            "static int p(int x){return x+1;} static int q(int x){return x*2;}\n"
            "static int (*const tab[2])(int) = {p, q};\nint f(int i, int x){return tab[i&1](x);}",
            "static int p(int x){return x*2;} static int q(int x){return x+1;}\n"
            "static int (*const tab[2])(int) = {p, q};\nint f(int i, int x){return tab[i&1](x);}",
            False,
        ),
        (TARGET_SRC, "static int f(int x){return x*3+1;} int (*keep)(int)=f;", False),
        ("int g(int); int f(int x){return g(x)+1;}", "int h(int); int f(int x){return h(x)+1;}", False),
        ("int t; int f(void){return t;}", "_Thread_local int t; int f(void){return t;}", False),
        ("double f(double x){return x*1.5;}", "double f(double x){return x*1.25;}", False),
        ("double f(double x){return x*1.5;}", "double f(double y){return y*(3.0/2);}", True),
        ("int t; int f(void){return t;}", "int t=0; int f(void){return t;}", True),
        ("static int t; int f(void){return t++;}", "static int t=5; int f(void){return t++;}", False),
        ('const char*f(void){return "xbc"+1;}', 'const char*f(void){return "bc";}', False),
    ],
)
def test_review_false_match_pairs(target_src, candidate_src, exact):
    verdict = check(build(target_src), "f", candidate_src, "O2")
    assert verdict.reject_reason is None
    assert verdict.exact is exact
    assert (verdict.m == 1.0) is exact


# Localnet review: a short macro source that expands to ~90,000 instructions.
BOMB = (
    "#define A *p+=1;\n#define B A A A A A A A A A A\n#define C B B B B B B B B B B\n"
    "#define D C C C C C C C C C C\n#define E D D D D D D D D D D\n"
    "int f(volatile int *p){E E E return 0;}\n"
)
BOMB_TARGET = "int f(volatile int *p){*p+=1; *p+=1; return *p;}\n"


@pytest.fixture(scope="module")
def bomb_obj() -> bytes:
    return raw_build(BOMB)  # 210 KB preprocessed: past the cap, so built without it


def test_an_oversized_candidate_is_judged_in_milliseconds(bomb_obj):
    target = extract(build(BOMB_TARGET), "f")
    start = time.perf_counter()
    exact, m, reason = compare.judge(target, bomb_obj, "f")
    elapsed = time.perf_counter() - start
    assert (exact, m, reason) == (False, 0.0, "candidate_too_large")
    assert elapsed < 0.1, elapsed


def test_too_many_instructions_is_too_large():
    target_src = "int f(int x){return x*3+1;}\n"  # 4 instructions at -O2
    nine_x = "int f(volatile int *p){" + "*p+=1;" * 12 + "return 0;}\n"
    verdict = check(build(target_src), "f", nine_x, "O2")
    assert verdict.reject_reason == "candidate_too_large"


def test_m_far_from_the_target_length_is_the_length_bound():
    target = image("int f(int a,int b,int c){return a*b+c;}\n", "f")
    longer = image("int f(int a,int b,int c){return (a*b+c)/(b|1)+(c%(a|1))*b;}\n", "f")
    lt, lc = len(target.instructions), len(longer.instructions)
    assert 10 * abs(lt - lc) > max(lt, lc)
    assert compare.similarity(target, longer) == 1 - abs(lt - lc) / max(lt, lc) < 0.9
