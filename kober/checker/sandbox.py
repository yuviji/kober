"""Run the pinned compiler in a bubblewrap sandbox with hard resource limits.

The sandbox sees only the pinned toolchain (read-only, as /usr), the pinned
headers (read-only, at /kober/include) and a fresh work dir. No network, no
host /etc, /home or /proc, an empty environment (apart from PATH, LC_ALL and
SOURCE_DATE_EPOCH=0), and every capability dropped.
Miner code is only ever compiled here, never executed.
"""

from __future__ import annotations

import os
import resource
import shutil
import signal
import subprocess
import tempfile
from dataclasses import dataclass, field
from pathlib import Path

from kober.checker.flags import SANDBOX_INCLUDE, SANDBOX_WORK
from kober.checker.toolchain import GCC_DRIVER, ToolchainError, headers_dir, root_dir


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
    fork, a full tmpfs. ``reason`` is a stable code. ``check()`` turns it into
    a ``not_judged`` result, which is never scored and may be retried."""

    def __init__(self, reason: str, detail: str = ""):
        super().__init__(f"{reason}: {detail}" if detail else reason)
        self.reason = reason


@dataclass
class RunResult:
    returncode: int
    stderr: str
    timed_out: bool
    outputs: dict[str, bytes] = field(default_factory=dict)


def _work_parent() -> str | None:
    """Prefer a tmpfs for the work dir so nothing touches disk."""
    shm = Path("/dev/shm")
    return str(shm) if shm.is_dir() and os.access(shm, os.W_OK) else None


def _apply_limits(limits: Limits):
    def preexec() -> None:
        # Soft limit first (SIGXCPU, reported as limit_cpu); hard limit a second later.
        resource.setrlimit(resource.RLIMIT_CPU, (limits.cpu_seconds, limits.cpu_seconds + 1))
        resource.setrlimit(resource.RLIMIT_AS, (limits.memory_bytes, limits.memory_bytes))
        resource.setrlimit(resource.RLIMIT_FSIZE, (limits.output_bytes, limits.output_bytes))
        resource.setrlimit(resource.RLIMIT_NOFILE, (limits.open_files, limits.open_files))
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
        # Pinned so a deep-recursion crash in cc1 does not depend on the host's ulimit.
        resource.setrlimit(resource.RLIMIT_STACK, (limits.stack_bytes, limits.stack_bytes))

    return preexec


def _bwrap_argv(root: Path, work: Path) -> list[str]:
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
        # Defence in depth behind -Werror=date-time: a fixed clock for
        # __DATE__/__TIME__, and work files dated 0 for __TIMESTAMP__.
        "--setenv", "SOURCE_DATE_EPOCH", "0",
        "--ro-bind", str(root / "usr"), "/usr",
        "--symlink", "usr/lib", "/lib",
        "--symlink", "usr/lib64", "/lib64",
        "--symlink", "usr/bin", "/bin",
        "--ro-bind", str(headers_dir()), SANDBOX_INCLUDE,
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
    except subprocess.SubprocessError as exc:  # preexec_fn failed, e.g. an rlimit above the host's hard limit
        raise HostFault("host_os_error", f"{type(exc).__name__}: {exc}") from exc
    if result.timed_out:
        raise HostFault("host_wallclock", f"no result within {limits.wall_seconds} s")
    if result.returncode == -signal.SIGKILL or "Killed signal terminated program" in result.stderr:
        raise HostFault("host_killed", result.stderr[-300:])
    return result


def _run(root: Path, args: list[str], files: dict[str, str], outputs: list[str], limits: Limits) -> RunResult:
    with tempfile.TemporaryDirectory(prefix="kober-", dir=_work_parent()) as tmp:
        work = Path(tmp)
        for name, text in files.items():
            path = work / name
            path.write_bytes(text.encode("utf-8"))
            os.utime(path, (0, 0))
        proc = subprocess.Popen(
            [*_bwrap_argv(root, work), "/" + GCC_DRIVER, *args],
            env={},
            stdin=subprocess.DEVNULL,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.PIPE,
            preexec_fn=_apply_limits(limits),
            start_new_session=True,
        )
        timed_out = False
        try:
            _, err = proc.communicate(timeout=limits.wall_seconds)
        except subprocess.TimeoutExpired:
            timed_out = True
            os.killpg(proc.pid, signal.SIGKILL)
            _, err = proc.communicate()
        result = RunResult(
            returncode=proc.returncode,
            stderr=err[-8192:].decode("utf-8", errors="replace"),
            timed_out=timed_out,
        )
        for name in outputs:
            path = work / name
            if path.is_file():
                result.outputs[name] = path.read_bytes()
        return result
