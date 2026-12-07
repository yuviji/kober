"""Run the pinned compiler in a bubblewrap sandbox with hard resource limits.

The sandbox sees only the pinned toolchain (read-only, as /usr), the pinned
headers (read-only, at /kober/include) and a fresh work dir. No network, no
host /etc, /home or /proc, an empty environment, and every capability dropped.
Miner code is only ever compiled here, never executed.

``KOBER_SANDBOX=none`` skips bubblewrap and runs the compiler straight from
the toolchain root. Use it only inside a container that already gives the same
isolation (``--network none --read-only``), for example the Containerfile in
``toolchain/``.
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
    cpu_seconds: int = 10
    wall_seconds: float = 20.0
    memory_bytes: int = 1 << 30
    output_bytes: int = 16 << 20
    open_files: int = 64


DEFAULT_LIMITS = Limits()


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

    return preexec


def _bwrap_argv(root: Path, work: Path) -> list[str]:
    bwrap = shutil.which("bwrap")
    if not bwrap:
        raise ToolchainError("bubblewrap (bwrap) is required; or set KOBER_SANDBOX=none inside a container")
    return [
        bwrap,
        "--unshare-all",
        "--die-with-parent",
        "--new-session",
        "--cap-drop", "ALL",
        "--clearenv",
        "--setenv", "PATH", "/usr/bin",
        "--setenv", "LC_ALL", "C",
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
    """Run the pinned GCC driver with ``args`` in a fresh work dir holding ``files``."""
    root = root_dir()
    mode = os.environ.get("KOBER_SANDBOX", "bwrap")
    with tempfile.TemporaryDirectory(prefix="kober-", dir=_work_parent()) as tmp:
        work = Path(tmp)
        for name, text in files.items():
            (work / name).write_text(text)
        if mode == "none":
            include = str(headers_dir())
            args = [include if a == SANDBOX_INCLUDE else a for a in args]
            argv = [str(root / GCC_DRIVER), *args]
            env = {"PATH": str(root / "usr/bin"), "LC_ALL": "C"}
            cwd = str(work)
        else:
            argv = [*_bwrap_argv(root, work), "/" + GCC_DRIVER, *args]
            env = {}
            cwd = None
        proc = subprocess.Popen(
            argv,
            cwd=cwd,
            env=env,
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
