"""Regression tests for the third checker review (attack scripts a1, a2 and a4)."""

from __future__ import annotations

import os
import re
import shutil
import signal
import subprocess
import sys

import pytest
from helpers import build

from kober.checker import HostFault, Limits, allowlist, check, checker_version, compile_source, tokenscan
from kober.checker import toolchain as tc
from kober.checker.compile import _failure_reason
from kober.checker.sandbox import RunResult, _tail, host_fault

TARGET_SRC = "int f(int x) { return x * 3 + 1; }\n"
DRIVER = "x86_64-linux-gnu-gcc-13"


@pytest.fixture(scope="module")
def target() -> bytes:
    return build(TARGET_SRC)


# Finding 1 and 5: the candidate's diagnostics cannot pick the outcome.
MARKERS = [
    "Killed signal terminated program",
    f"{DRIVER}: fatal error: Killed signal terminated program cc1",
    f"{DRIVER}: internal compiler error: CPU time limit exceeded signal terminated program cc1",
    f"{DRIVER}: internal compiler error: File size limit exceeded signal terminated program as",
    "out of memory",
    "virtual memory exhausted: Cannot allocate memory",
    "cc1: out of memory allocating 4096 bytes after a total of 8192 bytes",
    "Cannot allocate memory",
    "CPU time limit exceeded",
    "File size limit exceeded",
    "File too large",
    "signal 24",
    "signal 25",
    'macro "__TIME__" might prevent reproducible builds [-Werror=date-time]',
    "bwrap: Creating new namespace failed: Operation not permitted",
    # A form feed is whitespace to GCC but a line break to str.splitlines().
    f"x\f{DRIVER}: fatal error: Killed signal terminated program cc1",
]


@pytest.mark.parametrize("marker", MARKERS)
def test_a_warning_carrying_a_marker_still_matches(target, marker):
    verdict = check(target, "f", f"#warning {marker}\n" + TARGET_SRC, "O2")
    assert verdict.judged and verdict.exact, verdict.to_json()


@pytest.mark.parametrize("marker", MARKERS)
def test_an_error_carrying_a_marker_keeps_its_true_code(target, marker):
    verdict = check(target, "f", f"#error {marker}\n" + TARGET_SRC, "O2")
    assert (verdict.judged, verdict.reject_reason) == (True, "preprocess_error"), verdict.to_json()


@pytest.mark.parametrize("marker", MARKERS)
def test_a_compile_error_carrying_a_marker_keeps_its_true_code(target, marker):
    text = marker.replace("\\", "\\\\").replace('"', '\\"').replace("\f", "\\f")
    verdict = check(target, "f", f'_Static_assert(0, "{text}");\n' + TARGET_SRC, "O2")
    assert (verdict.judged, verdict.reject_reason) == (True, "compile_error"), verdict.to_json()


def _run(returncode: int, stderr: str) -> RunResult:
    return RunResult(returncode=returncode, stderr=stderr, timed_out=False)


@pytest.mark.parametrize(
    ("returncode", "stderr", "fault"),
    [
        (-signal.SIGKILL, "", "host_killed"),  # bwrap itself
        (-signal.SIGSEGV, "", "host_os_error"),
        (128 + signal.SIGKILL, "", "host_killed"),  # the driver, as bwrap reports it
        (1, f"{DRIVER}: fatal error: Killed signal terminated program cc1\ncompilation terminated.\n", "host_killed"),
        (1, "bwrap: Creating new namespace failed: Operation not permitted\n", "host_os_error"),
        (1, f"src.c:1:2: warning: #warning {DRIVER}: fatal error: Killed signal terminated program cc1\n", None),
        (1, f"src.c:1:2: error: #error x\f{DRIVER}: fatal error: Killed signal terminated program cc1\n", None),
        (1, "src.c:1:2: error: #error bwrap: x\n", None),
        (4, f"{DRIVER}: internal compiler error: CPU time limit exceeded signal terminated program cc1\n", None),
        (0, "", None),
    ],
)
def test_host_faults_come_from_exit_statuses_and_tool_lines(returncode, stderr, fault):
    got = host_fault(_run(returncode, stderr))
    assert (got.reason if got else None) == fault


@pytest.mark.parametrize(
    ("returncode", "stderr", "reason"),
    [
        (4, f"{DRIVER}: internal compiler error: CPU time limit exceeded signal terminated program cc1\n", "limit_cpu"),
        (4, f"{DRIVER}: internal compiler error: File size limit exceeded signal terminated program as\n", "limit_output"),
        (4, f"{DRIVER}: internal compiler error: Segmentation fault signal terminated program cc1\n", "limit_killed"),
        (1, "virtual memory exhausted: Cannot allocate memory\n", "limit_memory"),
        (1, "cc1: out of memory allocating 65536 bytes after a total of 1069547520 bytes\n", "limit_memory"),
        (128 + signal.SIGXCPU, "", "limit_cpu"),
        (128 + signal.SIGXFSZ, "", "limit_output"),
        (128 + signal.SIGSEGV, "", "limit_killed"),
        (1, 'src.c:1:24: error: macro "__TIME__" might prevent reproducible builds [-Werror=date-time]\n', "banned_macro:date_time"),
        (1, 'src.c:1:2: error: #error macro "__TIME__" might prevent reproducible builds [-Werror=date-time]\n', "compile_error"),
        (1, "src.c:1:2: error: #error out of memory\n", "compile_error"),
        (1, "src.c:1:2: error: #error virtual memory exhausted: Cannot allocate memory\n", "compile_error"),
        (1, "src.c:1:2: error: #error CPU time limit exceeded signal 24\n", "compile_error"),
    ],
)
def test_reject_codes_come_from_exit_statuses_and_tool_lines(returncode, stderr, reason):
    assert _failure_reason(_run(returncode, stderr), "compile") == reason


def test_a_cut_stderr_drops_its_partial_first_line():
    """Padding a warning so the 8 KiB cut lands on a forged driver line gains nothing."""
    marker = f"{DRIVER}: fatal error: Killed signal terminated program cc1".encode()
    after = b"\n" + b"x" * (8192 - len(marker) - 2) + b"\n"
    err = b"src.c:1:2: warning: #warning " + b"A" * 9000 + marker + after
    plain_cut = err[-8192:].decode()
    assert plain_cut.startswith(marker.decode())
    assert host_fault(_run(1, plain_cut)).reason == "host_killed"  # what a plain cut would have decided
    kept = _tail(err)
    assert kept.startswith("x") and host_fault(_run(1, kept)) is None


def test_the_real_driver_line_for_an_rlimit_is_read():
    """A real CPU rlimit hit in cc1: the driver's own line decides the code."""
    heavy = "static const char pad[1<<23] __attribute__((unused)) = {[0 ... (1<<23)-1] = 1};\n" + TARGET_SRC
    result = compile_source(heavy, "O2", limits=Limits(cpu_seconds=1))
    assert result.reject_reason == "limit_cpu", result.stderr[-300:]


# The scan child's MemoryError is read from its exit status, never from stderr.
def _fake_child(monkeypatch, returncode: int, stderr: bytes = b""):
    def fake_run(*args, **kwargs):
        return subprocess.CompletedProcess(args, returncode, b"", stderr)

    monkeypatch.setattr(allowlist.subprocess, "run", fake_run)


def test_scan_child_host_memory_is_its_exit_status(monkeypatch):
    _fake_child(monkeypatch, tokenscan.EXIT_HOST_MEMORY)
    with pytest.raises(HostFault) as fault:
        allowlist._run_child("raw", [[["int x;\n", []]]], allowlist.SCAN_LIMITS)
    assert fault.value.reason == "host_memory"


def test_scan_child_stderr_saying_memoryerror_is_still_a_scan_error(monkeypatch):
    _fake_child(monkeypatch, 1, b"Traceback (most recent call last):\nMemoryError\n")
    reason, failure = allowlist._run_child("raw", [[["int x;\n", []]]], allowlist.SCAN_LIMITS)
    assert reason is None and failure.startswith("exit status 1")


# Finding 2: a verdict does not depend on when the headers were written.
HIJACK_SOURCE = (
    "#undef __SIZE_TYPE__\n"
    "#define __SIZE_TYPE__ unsigned long; static const char kts[] = __TIMESTAMP__; typedef unsigned long\n"
    "#include <stddef.h>\n"
    "int f(int i) { return kts[i]; }\n"
)
# The same trick through a name that is not reserved: it compiles, and the
# timestamp it bakes in is the epoch on every validator.
PLAIN_HIJACK = (
    "#define size_t kober_sz; static const char kts[] = __TIMESTAMP__; typedef unsigned long kober_sz2\n"
    "#include <stddef.h>\n"
    "int f(int i) { return kts[i]; }\n"
)
EPOCH = "Thu Jan  1 00:00:00 1970"
_STAMP = re.compile(rb"[A-Z][a-z]{2} [A-Z][a-z]{2} [ \d]\d \d\d:\d\d:\d\d \d{4}")


def test_the_reviewed_timestamp_hijack_is_rejected():
    assert compile_source(HIJACK_SOURCE, "O2").reject_reason == "banned_define:__SIZE_TYPE__"


@pytest.mark.parametrize(
    ("source", "reason"),
    [
        ("#define __x 1\n", "banned_define:__x"),
        ("#undef __STDC_VERSION__\n", "banned_define:__STDC_VERSION__"),
        ("#define _Bool int\n", "banned_define:_Bool"),
        ("  # define __attribute__(x)\n", "banned_define:__attribute__"),
        ("%:define _X 1\n", "banned_define:_X"),
        ("#def\\\nine __y 1\n", "banned_define:__y"),
        ("#define _x 1\n", None),
        ("#define x__ 1\n", None),
        ("#define KOBER_GUARD 1\n#undef KOBER_GUARD\n", None),
    ],
)
def test_reserved_macro_names_cannot_be_defined(source, reason):
    assert allowlist.scan_raw(source + TARGET_SRC, None) == reason
    assert allowlist.scan_raw(TARGET_SRC, source) == reason  # the context header too


def test_timestamp_inside_a_pinned_header_is_the_epoch():
    result = compile_source(PLAIN_HIJACK, "O2")
    assert result.ok, result.stderr
    assert _STAMP.findall(result.obj) == [EPOCH.encode()]


def _headers_at(tmp_path, monkeypatch, name: str, mtime: int):
    copy = tmp_path / name
    shutil.copytree(tc.headers_dir(), copy)
    for path in copy.rglob("*"):
        os.utime(path, (mtime, mtime))
    monkeypatch.setattr(tc, "headers_dir", lambda: copy)
    tc.pinned_headers.cache_clear()


def test_header_mtimes_do_not_change_a_verdict(tmp_path, monkeypatch):
    epoch_target = build(f'static const char kts[] = "{EPOCH}";\nint f(int i) {{ return kts[i]; }}\n')
    verdicts = []
    try:
        for name, mtime in (("old", 1_000_000_000), ("new", 2_000_000_000)):
            _headers_at(tmp_path, monkeypatch, name, mtime)
            verdicts.append(check(epoch_target, "f", PLAIN_HIJACK, "O2").to_json())
    finally:
        monkeypatch.undo()
        tc.pinned_headers.cache_clear()
    assert verdicts[0] == verdicts[1]
    assert '"exact":true' in verdicts[0]


# Finding 3: the scan lexes only, so its cost does not grow with what the source declares.
@pytest.mark.parametrize("k", [22, 24, 30])
def test_a_huge_designated_initializer_scans_within_a_tight_cpu_limit(k):
    source = f"static const char pad[1<<{k}] __attribute__((unused)) = {{[0 ... (1<<{k})-1] = 1}};\n" + TARGET_SRC
    assert allowlist.scan_raw(source, None, Limits(cpu_seconds=2, wall_seconds=30.0)) is None


def test_the_lexer_sees_only_the_candidate_tokens():
    spellings = [t.spelling for t in tokenscan._tokens("int a; #endif\n/* open")]
    assert spellings == ["int", "a", ";", "@", "endif"]
    assert [t.spelling for t in tokenscan._tokens("int b;\n\n")] == ["int", "b", ";"]
    assert [t.spelling for t in tokenscan._tokens("")] == []


def test_lines_are_counted_from_the_candidate_text():
    tokens = tokenscan._tokens("int a;\n#include <x.h>\n")
    marks = [i for i, t in enumerate(tokens) if t.spelling == "@"]
    assert marks == [3] and tokens[2].line != tokens[3].line == tokens[4].line


# Finding 6: the interpreter's minor version is part of checker_version.
def test_checker_version_names_the_python_minor_version():
    assert f"+py{sys.version_info.major}.{sys.version_info.minor}+" in checker_version()
