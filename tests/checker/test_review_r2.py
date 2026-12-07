"""Regression tests for the second checker review (attack scripts w1 to w8)."""

from __future__ import annotations

import json
import time
import tracemalloc

import pytest
from helpers import build, raw_build

from kober import cli
from kober.checker import (
    MAX_TARGET_PREPROCESSED_BYTES,
    HostFault,
    Limits,
    ToolchainError,
    allowlist,
    check,
    compare,
    compile_source,
    compile_target,
    extract,
)
from kober.checker.elf import Budget, WalkSize

TARGET_SRC = "int f(int x){return x*3+1;}\n"


@pytest.fixture(scope="module")
def target() -> bytes:
    return build(TARGET_SRC)


def _judge_timed(target_obj: bytes, candidate_obj: bytes, symbol: str = "f"):
    image = extract(target_obj, symbol)
    start = time.perf_counter()
    result = compare.judge(image, candidate_obj, symbol)
    return result, time.perf_counter() - start


# Finding 1: the walk over the candidate's helpers and data is budgeted.
def _helper_bomb(statements: str) -> str:
    return (
        "extern volatile int v;\n#define A v+=1;\n#define B A A A A A A A A A A\n#define C B B B B B B B B B B\n"
        "#define D C C C C C C C C C C\n#define E D D D D D D D D D D\n"
        f"__attribute__((noinline)) static void g(void){{{statements}}}\nint f(int x){{g(); return x*3+1;}}\n"
    )


def _rodata_bomb(entries: str) -> str:
    return (
        "static const char big[1<<23] = {1};\n#define A big,big,big,big,big,big,big,big,big,big,\n"
        "#define B A A A A A A A A A A\n#define C B B B B B B B B B B\n#define D C C C C C C C C C C\n"
        f"static const char *const T[] = {{{entries}}};\nint f(int x){{return T[x][0];}}\n"
    )


W1_HELPER = _helper_bomb("E E E")  # the review's 245-byte source: 30,000 statements in a static helper
W1_RODATA = _rodata_bomb("D D D D")  # the review's 249-byte source: 8 MiB of rodata, 40,000 pointers into it


@pytest.mark.parametrize("source", [W1_HELPER, W1_RODATA], ids=["helper", "rodata"])
def test_review_walk_bombs_are_judged_in_under_a_second(target, source):
    """The objects the review built, compiled without the size caps, judged directly."""
    (exact, m, reason), elapsed = _judge_timed(target, raw_build(source))
    assert (exact, m, reason) == (False, 0.0, "candidate_too_large")
    assert elapsed < 1.0, elapsed


@pytest.mark.parametrize("source", [W1_HELPER, W1_RODATA], ids=["helper", "rodata"])
def test_review_walk_bombs_stop_at_the_preprocessed_cap(target, source):
    start = time.perf_counter()
    verdict = check(target, "f", source, "O2", hotkey="attacker")
    assert (verdict.judged, verdict.reject_reason) == (True, "preprocessed_too_large")
    assert time.perf_counter() - start < 5.0


@pytest.mark.parametrize(
    "source",
    [_helper_bomb("D D D D D D D D"), _rodata_bomb("D")],
    ids=["helper-8000", "rodata-1000"],
)
def test_walk_bombs_under_the_cap_are_too_large(target, source):
    """Variants that fit in 64 KiB preprocessed reach the judge, which stops them at the budget."""
    obj = compile_source(source, "O2").obj
    assert obj is not None
    (exact, m, reason), elapsed = _judge_timed(target, obj)
    assert (exact, m, reason) == (False, 0.0, "candidate_too_large")
    assert elapsed < 1.0, elapsed


def test_budget_is_relative_to_the_target_walk():
    assert Budget.relative_to(WalkSize(100, 2, 1)) == Budget(4096, 80, 24)
    assert Budget.relative_to(WalkSize(10_000, 30, 5)) == Budget(80_000, 304, 56)


def test_target_walk_is_measured():
    image = extract(build("static const int t[64]={1}; int f(int x){return t[x&63];}\n"), "f")
    assert image.walk.nodes == 2
    assert image.walk.relocs >= 1
    assert image.walk.bytes >= 256 + len(image.code)


def test_a_target_with_large_data_still_matches_itself():
    src = "static const char big[1<<16] = {1, 2, 3}; int f(int x){return big[x];}\n"
    verdict = check(build(src), "f", src, "O2")
    assert verdict.exact


# Finding 2: .bss is never allocated, so verdicts do not depend on host memory.
def test_huge_bss_is_judged_without_allocating(target):
    """w7 at 1 << 40: a normal reject, in well under a second, with flat memory."""
    obj = compile_source("static char big[1UL<<40]; int f(int x){return big[x]++;}\n", "O2").obj
    assert obj is not None
    image = extract(target, "f")
    tracemalloc.start()
    start = time.perf_counter()
    exact, m, reason = compare.judge(image, obj, "f")
    elapsed = time.perf_counter() - start
    _, peak = tracemalloc.get_traced_memory()
    tracemalloc.stop()
    assert (exact, m, reason) == (False, 0.0, "candidate_too_large")
    assert elapsed < 1.0, elapsed
    assert peak < 16 << 20, peak


def test_huge_bss_target_matches_itself_and_size_and_alignment_count():
    src = "static char big[1UL<<40]; int f(int x){return big[x]++;}\n"
    tgt = build(src)
    tracemalloc.start()
    assert check(tgt, "f", src, "O2").exact
    _, peak = tracemalloc.get_traced_memory()
    tracemalloc.stop()
    assert peak < 16 << 20, peak
    smaller = check(tgt, "f", src.replace("1UL<<40", "(1UL<<40) - 64"), "O2")
    assert not smaller.exact and smaller.reject_reason is None
    aligned = "static char big[1UL<<40] __attribute__((aligned(4096))); int f(int x){return big[x]++;}\n"
    assert not check(tgt, "f", aligned, "O2").exact


# Finding 3: host failures are not verdicts.
def test_judged_json_is_the_six_field_record(target):
    verdict = check(target, "f", TARGET_SRC, "O2")
    assert verdict.judged and verdict.status == "judged"
    assert sorted(json.loads(verdict.to_json())) == sorted(
        ["task_id", "hotkey", "exact", "m", "reject_reason", "checker_version"]
    )


def test_a_starved_compile_is_not_judged(target):
    verdict = check(target, "f", TARGET_SRC, "O2", limits=Limits(wall_seconds=0.001))
    assert (verdict.judged, verdict.status, verdict.reject_reason) == (False, "not_judged", "host_wallclock")
    assert json.loads(verdict.to_json())["status"] == "not_judged"
    assert compare.Verdict.from_json(verdict.to_json()) == verdict


@pytest.mark.parametrize("error", [MemoryError, OSError, RecursionError])
def test_host_exceptions_are_not_judged(target, monkeypatch, error):
    def broken(*args, **kwargs):
        raise error("host")

    monkeypatch.setattr(compare, "compile_source", broken)
    verdict = check(target, "f", TARGET_SRC, "O2")
    assert (verdict.judged, verdict.reject_reason) == (False, f"checker_error:{error.__name__}")


def test_host_fault_from_the_scan_is_not_judged(target, monkeypatch):
    def starved(*args, **kwargs):
        raise HostFault("host_killed", "oom killer")

    monkeypatch.setattr(allowlist, "_run_child", starved)
    verdict = check(target, "f", TARGET_SRC, "O2")
    assert (verdict.judged, verdict.reject_reason) == (False, "host_killed")


def test_cli_exits_3_when_not_judged(tmp_path, monkeypatch, capsys):
    (tmp_path / "t.o").write_bytes(build(TARGET_SRC))
    (tmp_path / "c.c").write_text(TARGET_SRC)

    def starved(*args, **kwargs):
        raise HostFault("host_wallclock")

    monkeypatch.setattr(compare, "compile_source", starved)
    assert cli.main(["verify", str(tmp_path / "t.o"), str(tmp_path / "c.c"), "--symbol", "f", "--opt", "O2"]) == 3
    assert "NOT JUDGED" in capsys.readouterr().err


# Finding 4: compile cost.
def test_cpp_bombs_stop_within_the_preprocess_budget(target):
    """w2, w4: exponential #if and macro-heavy enums burn cpp time; the preprocess stage has 2 s of CPU."""
    defs13 = "#define A0 1\n" + "".join(f"#define A{i} (A{i - 1}+A{i - 1})\n" for i in range(1, 14))
    defs25 = "#define A0 1\n" + "".join(f"#define A{i} (A{i - 1}+A{i - 1})\n" for i in range(1, 26))
    for source in (
        defs25 + "#if A25\n#endif\n" + TARGET_SRC,
        defs13 + "#if A13\n#endif\n" * 4000 + TARGET_SRC,
        defs13 + "".join(f"enum {{ e{i} = A13 }};\n" for i in range(3000)) + TARGET_SRC,
    ):
        start = time.perf_counter()
        verdict = check(target, "f", source, "O2")
        elapsed = time.perf_counter() - start
        assert verdict.judged
        assert verdict.reject_reason in {"preprocessed_too_large", "limit_cpu", "limit_memory", "source_too_large"}
        # On a 2-vCPU x86-64 CI runner these took up to 7.0 s at one worker, cpp sleeping
        # off-CPU for about as long as it ran (toolchain/limitprobe.py). 10 s is the
        # preprocess wall clock: past it the check would not be judged at all.
        if elapsed >= 10.0:
            scan_start = time.perf_counter()
            allowlist.scan_raw(source, None)
            scan = time.perf_counter() - scan_start
            pytest.fail(f"{verdict.reject_reason} took {elapsed:.2f} s (raw scan alone {scan:.2f} s), source {len(source)} B")


def test_preprocessed_cap_is_64_kib(target):
    """w3: 70 KB of expansion used to compile; it is now over the cap."""
    bomb = (
        "#define A *p+=1;\n#define B A A A A A A A A A A\n#define C B B B B B B B B B B\n"
        "#define D C C C C C C C C C C\n#define E D D D D D D D D D D\n"
        "int f(volatile int *p){E return 0;}\n"
    )
    assert allowlist.MAX_PREPROCESSED_BYTES == 64 * 1024
    assert check(target, "f", bomb, "O2").reject_reason == "preprocessed_too_large"


def test_compile_target_refuses_targets_over_32_kib():
    small = compile_target(TARGET_SRC, "O2")
    assert small.ok and 0 < small.preprocessed_bytes <= MAX_TARGET_PREPROCESSED_BYTES
    statements = "".join(f"*p+={i};" for i in range(4000))  # about 40 KB
    big = compile_target(f"int f(volatile int *p){{{statements} return 0;}}\n", "O2")
    assert (big.obj, big.reject_reason) == (None, "target_too_large")
    assert big.preprocessed_bytes > MAX_TARGET_PREPROCESSED_BYTES


# Finding 5: GCC linemarkers and #line are banned (w5, w6).
@pytest.mark.parametrize(
    ("source", "reason"),
    [
        ('# 1 "sys.h" 3\nint f(void){ return __TIME__[7]; }\n', "banned_directive:linemarker"),
        ('# 1 "sys.h" 3\nint f(void){ return __TIMESTAMP__[18]; }\n', "banned_directive:linemarker"),
        ('# 1 "sys.h" 3\nint f(void){ return __DATE__[10]; }\n', "banned_directive:linemarker"),
        (
            '#define C(a,b) a##b\n# 1 "sys.h" 3\nint f(void){ return C(__DA,TE__)[10]; }\n',
            "banned_directive:linemarker",
        ),
        ('%: 7 "x.c"\nint f(void){ return 1; }\n', "banned_directive:linemarker"),
        ('/* c */ # 1 "sys.h" 3\nint f(void){ return 1; }\n', "banned_directive:linemarker"),
        ('#line 1 "sys.h"\nint f(void){ return __TIME__[7]; }\n', "banned_directive:line"),
        ('#line 1 "/etc/passwd"\nint f(int x){return x;}\n', "banned_directive:line"),
    ],
)
def test_linemarkers_are_banned(source, reason):
    assert compile_source(source, "O2").reject_reason == reason


def test_linemarker_in_the_context_header_is_banned():
    header = '# 1 "sys.h" 3\nstatic const char *now = __TIME__;\n'
    result = compile_source('#include "context.h"\nint f(void){ return now[7]; }\n', "O2", header)
    assert result.reject_reason == "banned_directive:linemarker"


def test_token_paste_with_a_number_is_not_a_linemarker():
    assert compile_source("#define CAT(a) a##1\nint CAT(x);\nint f(void){ return x1; }\n", "O2").ok


# Finding 6: reject reasons echo at most a short, hashed prefix of candidate text.
@pytest.mark.parametrize(
    "source",
    [
        '#include "' + "A" * 60000 + '"\nint f(int x){return x;}\n',
        "int f(int x){ return __builtin_" + "a" * 60000 + "(x);}\n",
        "__attribute__((" + "b" * 60000 + ")) int f(int x){return x;}\n",
    ],
    ids=["include", "builtin", "attribute"],
)
def test_reject_reasons_are_short(target, source):
    verdict = check(target, "f", source, "O2")
    assert verdict.reject_reason is not None and verdict.reject_reason.startswith("banned_")
    assert len(verdict.reject_reason) <= 96, len(verdict.reject_reason)
    again = check(target, "f", source, "O2")
    assert again.reject_reason == verdict.reject_reason


def test_target_is_extracted_once_per_object(target, monkeypatch):
    calls = []
    real = compare.extract

    def counting(obj, symbol, *args, **kwargs):
        calls.append(kwargs.get("budget") is None)
        return real(obj, symbol, *args, **kwargs)

    monkeypatch.setattr(compare, "extract", counting)
    fresh = build("int f(int x){return x*5+2;}\n")
    for _ in range(3):
        check(fresh, "f", TARGET_SRC, "O2")
    assert calls.count(True) == 1  # one target extraction; the rest are budgeted candidate extractions


def test_cli_reports_a_broken_toolchain_in_one_line(tmp_path, monkeypatch, capsys):
    (tmp_path / "t.o").write_bytes(build(TARGET_SRC))
    (tmp_path / "c.c").write_text(TARGET_SRC)

    def tampered(*args, **kwargs):
        raise ToolchainError("cc1 does not match pinned sha256")

    monkeypatch.setattr(compare, "compile_source", tampered)
    assert cli.main(["verify", str(tmp_path / "t.o"), str(tmp_path / "c.c"), "--symbol", "f", "--opt", "O2"]) == 2
    err = capsys.readouterr().err
    assert err.count("\n") == 1 and "toolchain problem" in err and "Traceback" not in err


# Finding 7: a target longer than the fixed byte cap still matches itself.
def test_a_target_over_64_kib_of_code_matches_itself():
    big = raw_build("int f(volatile int *p){" + "*p+=1;" * 12000 + "return 0;}\n")
    image = extract(big, "f")
    assert len(image.code) > compare.MAX_CANDIDATE_CODE_BYTES
    assert compare.judge(image, big, "f") == (True, 1.0, None)
