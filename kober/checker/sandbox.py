"""Run the pinned compiler in a bubblewrap sandbox with hard resource limits.

The sandbox sees only the pinned toolchain (read-only, as /usr), a fresh copy
of the pinned headers (read-only, at /kober/include) and a fresh work dir. No
network, no host /etc, /home or /proc, an empty environment (apart from PATH,
LC_ALL and SOURCE_DATE_EPOCH=0), and every capability dropped. Every file the
compiler can open from the work dir or the headers is dated 0, so
``__TIMESTAMP__`` is the same on every validator wherever it expands.
Miner code is only ever compiled here, never executed.

Whether the host or the input stopped a run is decided from exit statuses,
never from free text on stderr: the candidate's own diagnostics (``#warning``,
``#error``) land there too. The few stderr lines the checker reads are matched
whole, and only lines the driver, ``cc1`` or bubblewrap print under their own
names, which no candidate diagnostic can start with.
"""

from __future__ import annotations

import os
import re
import shutil
import signal
import subprocess
import tempfile
from dataclasses import dataclass, field
from pathlib import Path

from kober.checker.flags import CONTEXT_HEADER_NAME, SANDBOX_INCLUDE, SANDBOX_WORK, SOURCE_NAME
from kober.checker.toolchain import GCC_DRIVER, ToolchainError, pinned_headers, root_dir


@dataclass(frozen=True)
class Limits:
    """Per-process limits. CPU, memory, output and open files are rlimits, so
    the point where they stop a process depends only on the input and the
    pinned binaries. The wall clock only catches a starved host: it is set
    well above the CPU limits of the processes a stage runs, so hitting it is
    reported as a ``HostFault``, never as a verdict."""

    cpu_seconds: int = 10
    wall_seconds: float = 60.0
    memory_bytes: int = 1 << 30
    output_bytes: int = 16 << 20
    open_files: int = 64
    stack_bytes: int = 8 << 20


# The compile stage runs the driver, cc1 and as, each with its own 10 s CPU limit;
# 60 s of wall clock is twice their sum.
DEFAULT_LIMITS = Limits()


class HostFault(RuntimeError):
    """The validator host, not the candidate, stopped a check: a wall-clock
    timeout, a process killed from outside (the kernel OOM killer), a failed
    fork, a full tmpfs, a sandbox that could not start. ``reason`` is a stable
    code. ``check()`` turns it into a ``not_judged`` result, which is never
    scored as such (see "Judged and not judged" in docs/checker.md)."""

    def __init__(self, reason: str, detail: str = ""):
        super().__init__(f"{reason}: {detail}" if detail else reason)
        self.reason = reason


@dataclass
class RunResult:
    returncode: int
    stderr: str
    timed_out: bool
    outputs: dict[str, bytes] = field(default_factory=dict)

    def stderr_lines(self) -> list[str]:
        """Whole stderr lines, split on LF only.

        GCC ends every diagnostic line with LF, and a ``#warning`` or
        ``#error`` cannot contain one, so each item is one line the compiler
        printed. Python's ``splitlines`` would also split on form feeds and
        other characters a directive can carry.
        """
        return self.stderr.split("\n")


# The driver names itself by the basename it was run as.
_DRIVER_NAME = Path(GCC_DRIVER).name
# The driver's report of a cc1 or as that died of a signal (gcc.cc, execute()).
# fatal_error for SIGKILL/SIGTERM/SIGINT/SIGQUIT, internal_error for the rest.
_SIGNAL_LINE = re.compile(
    rf"{re.escape(_DRIVER_NAME)}: (?:fatal error|internal compiler error): "
    r"(?P<signal>[A-Za-z/ ]+) signal terminated program (?:cc1|as)"
)
_KILLED = "Killed"  # strsignal(SIGKILL)
# cc1 or as out of address space: GGC's mmap failure (perror, no prefix) or
# libiberty's xmalloc_failed.
_MEMORY_LINE = re.compile(
    r"virtual memory exhausted: Cannot allocate memory"
    r"|(?:cc1|as): out of memory allocating \d+ bytes after a total of \d+ bytes"
)
# prlimit (an rlimit above the host's hard limit) and bubblewrap report their
# own setup failures under their names, then exit 1.
_SETUP_LINE = re.compile(r"(?:prlimit|bwrap): .*")
# The driver could not start cc1 or as (libiberty's pex_* calls), for example
# vfork failing with EAGAIN when the host is out of processes.
_SPAWN_LINE = re.compile(
    rf"{re.escape(_DRIVER_NAME)}: fatal error: cannot execute '[^']*': "
    r"(?:vfork|fork|posix_spawnp?|pipe|execvp?|pex_\w+): .*"
)
# A full tmpfs (/tmp or the work dir). Nothing a source does fills one: every
# file the tools write is capped by the output rlimit, which fails with
# SIGXFSZ, not ENOSPC. Measured formats: cc1 and cpp report under the source
# location they stopped at, as under its temporary .s file, the driver under
# its own name. A candidate cannot print a whole line of any of these shapes:
# its diagnostics say "warning:" or "error:", never "fatal error: error writing".
_ENOSPC = "No space left on device"
_NO_SPACE_LINE = re.compile(
    rf"(?:{re.escape(SOURCE_NAME)}|{re.escape(CONTEXT_HEADER_NAME)})(?::\d+){{1,2}}: fatal error: "
    rf"(?:error writing to|when writing output to) [^:']+: {_ENOSPC}"
    rf"|/tmp/cc\w+\.s: Fatal error: can't write \d+ bytes to section \S+ of [^:']+: '{_ENOSPC}'"
    rf"|/tmp/cc\w+\.s: Fatal error: [^:']+: {_ENOSPC}"
    rf"|(?:{re.escape(_DRIVER_NAME)}|cc1|as): .*: {_ENOSPC}"
)
# bwrap exits 128 + n when the process it runs dies of signal n.
_BWRAP_SIGNAL_BASE = 128


def tool_signal(run: RunResult) -> str | None:
    """The signal name the driver reported for cc1 or as (``"Killed"``, ``"CPU time limit exceeded"``), if any."""
    for line in run.stderr_lines():
        m = _SIGNAL_LINE.fullmatch(line)
        if m:
            return m["signal"]
    return None


def tool_out_of_memory(run: RunResult) -> bool:
    return any(_MEMORY_LINE.fullmatch(line) for line in run.stderr_lines())


def driver_signal(run: RunResult) -> int | None:
    """The signal that ended the driver itself, from bwrap's exit status."""
    if _BWRAP_SIGNAL_BASE < run.returncode <= _BWRAP_SIGNAL_BASE + 64:
        return run.returncode - _BWRAP_SIGNAL_BASE
    return None


def host_fault(run: RunResult) -> HostFault | None:
    """The ``HostFault`` for a run the host stopped, or None if the input decides its outcome.

    Every limit the sandbox sets is an rlimit, and none of them sends SIGKILL
    first (CPU sends SIGXCPU, output SIGXFSZ, address space fails the
    allocation), so a SIGKILL anywhere in the tree came from outside the
    sandbox: the kernel OOM killer or an operator.
    """
    if run.returncode < 0:
        # bwrap itself; nothing inside the sandbox can signal it.
        reason = "host_killed" if run.returncode == -signal.SIGKILL else "host_os_error"
        return HostFault(reason, f"bwrap ended by signal {-run.returncode}")
    if driver_signal(run) == signal.SIGKILL or tool_signal(run) == _KILLED:
        return HostFault("host_killed", "a compiler process was SIGKILLed from outside the sandbox")
    lines = run.stderr_lines()
    if run.returncode == 1 and any(_SETUP_LINE.fullmatch(line) for line in lines):
        return HostFault("host_os_error", "the sandbox did not start")
    if any(_SPAWN_LINE.fullmatch(line) for line in lines):
        return HostFault("host_os_error", "the driver could not start cc1 or as")
    if any(_NO_SPACE_LINE.fullmatch(line) for line in lines):
        return HostFault("host_os_error", "a tmpfs is full")
    return None


def _work_parent() -> str | None:
    """Prefer a tmpfs for the work dir so nothing touches disk."""
    shm = Path("/dev/shm")
    return str(shm) if shm.is_dir() and os.access(shm, os.W_OK) else None


def _prlimit_argv(limits: Limits) -> list[str]:
    """``prlimit`` (util-linux) sets the rlimits, then execs bubblewrap.

    Not ``preexec_fn``: validators call the checker from threads, and Python
    code run between fork and exec can deadlock on a lock another thread held
    at the fork. With this prefix the forked child runs no Python at all.
    """
    prlimit = shutil.which("prlimit")
    if not prlimit:
        raise ToolchainError("prlimit (util-linux) is required to compile submissions")
    return [
        prlimit,
        # Soft limit first (SIGXCPU, reported as limit_cpu); hard limit a second later.
        f"--cpu={limits.cpu_seconds}:{limits.cpu_seconds + 1}",
        f"--as={limits.memory_bytes}:{limits.memory_bytes}",
        f"--fsize={limits.output_bytes}:{limits.output_bytes}",
        f"--nofile={limits.open_files}:{limits.open_files}",
        "--core=0:0",
        # Pinned so a deep-recursion crash in cc1 does not depend on the host's ulimit.
        f"--stack={limits.stack_bytes}:{limits.stack_bytes}",
        "--",
    ]


def _bwrap_argv(root: Path, include: Path, work: Path) -> list[str]:
    bwrap = shutil.which("bwrap")
    if not bwrap:
        raise ToolchainError("bubblewrap (bwrap) is required to compile submissions")
    return [
        bwrap,
        "--unshare-all",
        "--die-with-parent",
        "--new-session",
        "--cap-drop", "ALL",
        "--clearenv",
        "--setenv", "PATH", "/usr/bin",
        "--setenv", "LC_ALL", "C",
        # -Werror=date-time is silent inside a system header, and a user macro
        # can expand there, so these decide: a fixed clock for __DATE__ and
        # __TIME__, and every readable file dated 0 for __TIMESTAMP__.
        "--setenv", "SOURCE_DATE_EPOCH", "0",
        "--ro-bind", str(root / "usr"), "/usr",
        "--symlink", "usr/lib", "/lib",
        "--symlink", "usr/lib64", "/lib64",
        "--symlink", "usr/bin", "/bin",
        "--ro-bind", str(include), SANDBOX_INCLUDE,
        "--dev", "/dev",
        "--tmpfs", "/tmp",
        "--bind", str(work), SANDBOX_WORK,
        "--chdir", SANDBOX_WORK,
    ]  # fmt: skip


def run_gcc(
    args: list[str],
    files: dict[str, str],
    outputs: list[str],
    limits: Limits = DEFAULT_LIMITS,
) -> RunResult:
    """Run the pinned GCC driver with ``args`` in a fresh work dir holding ``files``.

    Raises ``HostFault`` when the host fails the run (no fork, no tmpfs space,
    the wall clock, an outside SIGKILL); everything else is in the ``RunResult``.
    """
    root = root_dir()
    try:
        result = _run(root, args, files, outputs, limits)
    except OSError as exc:
        raise HostFault("host_os_error", f"{type(exc).__name__}: {exc}") from exc
    if result.timed_out:
        raise HostFault("host_wallclock", f"no result within {limits.wall_seconds} s")
    fault = host_fault(result)
    if fault is not None:
        raise fault
    return result


def _write_dated_zero(path: Path, data: bytes) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    os.utime(path, (0, 0))


# Bytes of stderr kept for the classification and for humans.
_STDERR_TAIL = 8192


def _tail(err: bytes) -> str:
    """The last ``_STDERR_TAIL`` bytes of ``err``, starting at a line boundary.

    A cut through the middle of a line would leave a fragment that begins with
    whatever text the candidate put there, so the partial first line is dropped.
    """
    if len(err) > _STDERR_TAIL:
        err = err[-_STDERR_TAIL:]
        err = err[err.find(b"\n") + 1 :] if b"\n" in err else b""
    return err.decode("utf-8", errors="replace")


def _run(root: Path, args: list[str], files: dict[str, str], outputs: list[str], limits: Limits) -> RunResult:
    with tempfile.TemporaryDirectory(prefix="kober-", dir=_work_parent()) as tmp:
        work = Path(tmp) / "work"
        include = Path(tmp) / "include"
        work.mkdir()
        include.mkdir()
        for name, data in pinned_headers():
            _write_dated_zero(include / name, data)
        for name, text in files.items():
            _write_dated_zero(work / name, text.encode("utf-8"))
        proc = subprocess.Popen(
            [*_prlimit_argv(limits), *_bwrap_argv(root, include, work), "/" + GCC_DRIVER, *args],
            env={},
            stdin=subprocess.DEVNULL,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.PIPE,
            start_new_session=True,
        )
        timed_out = False
        try:
            _, err = proc.communicate(timeout=limits.wall_seconds)
        except subprocess.TimeoutExpired:
            timed_out = True
            os.killpg(proc.pid, signal.SIGKILL)
            _, err = proc.communicate()
        result = RunResult(returncode=proc.returncode, stderr=_tail(err), timed_out=timed_out)
        for name in outputs:
            path = work / name
            if path.is_file():
                result.outputs[name] = path.read_bytes()
        return result
