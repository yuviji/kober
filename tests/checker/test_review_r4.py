"""Regression tests for the fourth checker review: host faults are never judged verdicts."""

from __future__ import annotations

import os
import shutil
import signal
import subprocess

import pytest
from helpers import build

from kober.checker import HostFault, allowlist, check, compile_source
from kober.checker import sandbox
from kober.checker import toolchain as tc
from kober.checker.compile import _failure_reason
from kober.checker.sandbox import RunResult, host_fault

TARGET_SRC = "int f(int x) { return x * 3 + 1; }\n"
DRIVER = "x86_64-linux-gnu-gcc-13"
SCAN_ARGS = [[["int f(int x){return x;}\n", ["<stddef.h>"]]]]

# Lines measured from the pinned tools: the driver under RLIMIT_NPROC=1, and
# cpp, cc1 and as writing to a full tmpfs.
VFORK_LINE = (
    f"{DRIVER}: fatal error: cannot execute '/usr/libexec/gcc-cross/x86_64-linux-gnu/13/cc1': "
    "vfork: Resource temporarily unavailable"
)
NO_SPACE_LINES = [
    "src.c:400:1: fatal error: error writing to /tmp/ccG0XheB.s: No space left on device",
    "src.c:401: fatal error: when writing output to pp.i: No space left on device",
    "/tmp/cc0MDARL.s: Fatal error: can't write 3 bytes to section .text of out.o: 'No space left on device'",
    "/tmp/ccH9eamv.s: Fatal error: out.o: No space left on device",
]

needs_nproc_limit = pytest.mark.skipif(os.geteuid() == 0, reason="RLIMIT_NPROC does not apply to root")


def _nproc_1(monkeypatch, module):
    """Run every subprocess ``module`` starts under ``prlimit --nproc=1``: it cannot fork or start a thread."""
    real_run = subprocess.run
    prlimit = shutil.which("prlimit")

    def run(argv, *args, **kwargs):
        return real_run([prlimit, "--nproc=1", "--", *argv], *args, **kwargs)

    monkeypatch.setattr(module.subprocess, "run", run)


# (a) The scan child needs no thread of its own.
@needs_nproc_limit
def test_the_scan_child_replies_on_a_host_that_cannot_start_threads(monkeypatch):
    _nproc_1(monkeypatch, allowlist)
    assert allowlist._run_child("raw", SCAN_ARGS, allowlist.SCAN_LIMITS) == (None, "")


# (b) A scan child that crashes is the host's fault.
@needs_nproc_limit
def test_libclang_aborting_without_threads_is_not_judged(monkeypatch):
    """The failure seen on CI: without LIBCLANG_NOTHREADS libclang aborts when pthread_create fails."""
    _nproc_1(monkeypatch, allowlist)
    monkeypatch.setattr(allowlist, "_CHILD_ENV", {})
    with pytest.raises(HostFault) as fault:
        allowlist._run_child("raw", SCAN_ARGS, allowlist.SCAN_LIMITS)
    assert fault.value.reason == "host_scan_crash"


def _child_exits(monkeypatch, returncode: int):
    def fake_run(*args, **kwargs):
        return subprocess.CompletedProcess(args, returncode, b"", b"")

    monkeypatch.setattr(allowlist.subprocess, "run", fake_run)


@pytest.mark.parametrize("signum", [signal.SIGABRT, signal.SIGSEGV, signal.SIGBUS])
def test_a_scan_child_crash_is_not_judged(monkeypatch, signum):
    _child_exits(monkeypatch, -signum)
    with pytest.raises(HostFault) as fault:
        allowlist._run_child("raw", SCAN_ARGS, allowlist.SCAN_LIMITS)
    assert fault.value.reason == "host_scan_crash"


@pytest.mark.parametrize("returncode", [-signal.SIGXCPU, 1])
def test_a_scan_child_at_its_cpu_limit_or_raising_is_still_a_scan_error(monkeypatch, returncode):
    _child_exits(monkeypatch, returncode)
    reason, failure = allowlist._run_child("raw", SCAN_ARGS, allowlist.SCAN_LIMITS)
    assert reason is None and failure.startswith(f"exit status {returncode}")


# (c) The driver failing to start cc1 or as, and a full tmpfs.
@pytest.mark.parametrize("line", [VFORK_LINE, *NO_SPACE_LINES])
def test_spawn_and_no_space_lines_are_host_faults(line):
    fault = host_fault(RunResult(returncode=1, stderr=f"{line}\ncompilation terminated.\n", timed_out=False))
    assert fault is not None and fault.reason == "host_os_error"


@pytest.mark.parametrize(
    "stderr",
    [
        f"src.c:1:2: warning: #warning {VFORK_LINE}\n",
        f"src.c:1:2: error: #error {NO_SPACE_LINES[0]}\n",
        "src.c:3:1: error: static assertion failed: \"x\\012" + VFORK_LINE.replace("'", "\\'") + '"\n',
        f"{DRIVER}: fatal error: cannot execute 'cc1': Too many open files\n",
        "context.h:1:10: fatal error: context.h: Too many open files\n",
    ],
)
def test_lookalike_lines_are_not_host_faults(stderr):
    run = RunResult(returncode=1, stderr=stderr, timed_out=False)
    assert host_fault(run) is None
    assert _failure_reason(run, "compile") == "compile_error"


@needs_nproc_limit
def test_the_real_driver_line_for_a_failed_vfork_is_a_host_fault(tmp_path):
    """The pinned driver itself, run under RLIMIT_NPROC=1 outside the sandbox."""
    driver = tc.root_dir() / tc.GCC_DRIVER
    (tmp_path / "src.c").write_text(TARGET_SRC)
    proc = subprocess.run(
        [shutil.which("prlimit"), "--nproc=1", "--", str(driver), "-c", "-O2", "src.c", "-o", "out.o"],
        cwd=tmp_path,
        capture_output=True,
        env={"PATH": "/usr/bin", "LC_ALL": "C"},
    )
    stderr = proc.stderr.decode()
    assert proc.returncode == 1 and "fork: Resource temporarily unavailable" in stderr, stderr
    fault = host_fault(RunResult(returncode=proc.returncode, stderr=stderr, timed_out=False))
    assert fault is not None and fault.reason == "host_os_error", stderr


def test_a_full_tmp_in_the_sandbox_is_not_judged(monkeypatch):
    """A 4 KiB /tmp: cc1 cannot write its assembly."""
    real_argv = sandbox._bwrap_argv

    def small_tmp(*args):
        argv = real_argv(*args)
        at = argv.index("--tmpfs")
        return [*argv[:at], "--size", "4096", *argv[at:]]

    monkeypatch.setattr(sandbox, "_bwrap_argv", small_tmp)
    source = "".join(f"int f{i}(int x) {{ return x * {i} + {i}; }}\n" for i in range(400))
    with pytest.raises(HostFault) as fault:
        compile_source(source, "O2")
    assert fault.value.reason == "host_os_error"


# (d) The forgery guard: a candidate carrying the same text keeps its true verdict.
@pytest.fixture(scope="module")
def target() -> bytes:
    return build(TARGET_SRC)


@pytest.mark.parametrize("marker", [VFORK_LINE, *NO_SPACE_LINES])
def test_a_warning_carrying_a_host_line_still_matches(target, marker):
    verdict = check(target, "f", f"#warning {marker}\n" + TARGET_SRC, "O2")
    assert verdict.judged and verdict.exact, verdict.to_json()


@pytest.mark.parametrize("marker", [VFORK_LINE, *NO_SPACE_LINES])
@pytest.mark.parametrize("newline", ["", "\\n"])
def test_a_static_assert_carrying_a_host_line_is_a_compile_error(target, marker, newline):
    text = marker.replace("\\", "\\\\").replace('"', '\\"')
    verdict = check(target, "f", f'_Static_assert(0, "{newline}{text}");\n' + TARGET_SRC, "O2")
    assert (verdict.judged, verdict.reject_reason) == (True, "compile_error"), verdict.to_json()
