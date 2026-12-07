"""The validator calls check() from a thread pool: concurrent checks must neither hang nor disagree."""

from __future__ import annotations

import queue
import threading
import time

from helpers import build

from kober.checker import check, sandbox

TARGET_SRC = "int f(int x) { return x * 3 + 1; }\n"
SOURCES = [
    TARGET_SRC,  # exact
    "int f(int x) { return 3 * x + 1; }\n",  # same bytes, different text
    "int f(int x) { return x * 3 + 2; }\n",  # near miss
    "int f(int x) { return x * 5 - 1; }\n",
    "#warning x86_64-linux-gnu-gcc-13: fatal error: Killed signal terminated program cc1\n" + TARGET_SRC,
    "#error out of memory\n",  # preprocess_error
    "int f(int x) { return y; }\n",  # compile_error
    "int f(int x) { __asm__(\"nop\"); return x; }\n",  # banned_token, decided by the scan child
    '#include <string.h>\nint f(int x) { return (int)strlen("abc") + x; }\n',
    "static const int t[] = {1, 2, 3, 4};\nint f(int x) { return t[x & 3]; }\n",
]
CHECKS = 200
THREADS = 8
# Natively the whole run takes seconds; the bound only has to catch a hang.
DEADLINE_SECONDS = 900


def test_no_preexec_fn_anywhere(monkeypatch):
    """Every child the checker starts is a plain exec: no Python runs between fork and exec."""
    seen = []
    real = sandbox.subprocess.Popen

    def spy(*args, **kwargs):
        seen.append(kwargs.get("preexec_fn"))
        return real(*args, **kwargs)

    monkeypatch.setattr(sandbox.subprocess, "Popen", spy)
    target = build(TARGET_SRC)
    assert check(target, "f", TARGET_SRC, "O2").exact
    assert seen and all(fn is None for fn in seen)


def test_200_concurrent_checks_finish_and_match_the_serial_run():
    target = build(TARGET_SRC)
    serial = [check(target, "f", src, "O2").to_json() for src in SOURCES]
    assert '"exact":true' in serial[0] and '"exact":true' in serial[1]

    jobs: queue.Queue[int] = queue.Queue()
    for i in range(CHECKS):
        jobs.put(i)
    results: dict[int, str] = {}
    errors: list[BaseException] = []
    lock = threading.Lock()

    def worker() -> None:
        while True:
            try:
                i = jobs.get_nowait()
            except queue.Empty:
                return
            try:
                verdict = check(target, "f", SOURCES[i % len(SOURCES)], "O2").to_json()
            except BaseException as exc:  # reported below; a worker must not die silently
                with lock:
                    errors.append(exc)
                return
            with lock:
                results[i] = verdict

    # Daemon threads, so a hang fails this test instead of blocking interpreter exit.
    threads = [threading.Thread(target=worker, daemon=True) for _ in range(THREADS)]
    start = time.monotonic()
    for t in threads:
        t.start()
    for t in threads:
        t.join(timeout=max(0.0, DEADLINE_SECONDS - (time.monotonic() - start)))
    stuck = [t for t in threads if t.is_alive()]
    assert not stuck, f"{len(stuck)} threads still running after {DEADLINE_SECONDS} s; {len(results)} checks done"
    assert not errors, errors
    assert len(results) == CHECKS
    for i, verdict in results.items():
        assert verdict == serial[i % len(SOURCES)], (i, verdict)
