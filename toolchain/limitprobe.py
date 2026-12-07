"""Measure how the two preprocessor bombs from the parity run end at 1, 2 and 4 workers.

On the x86-64 parity run all eight checks of these two sources ran out of
wall clock (not judged), while arm64 recorded ``limit_memory``
(docs/toolchain-parity.md). This prints each check's result and wall time,
and for every ``cc1`` process it saw (sampled from /proc every 20 ms; the
sandbox's PID namespace is visible from outside): time on a CPU, time
runnable but waiting for one, the rest of its life (blocked or sleeping),
and its peak resident set. Per worker count it also prints the CPU count,
memory, swap traffic and pressure-stall totals.

    uv run python toolchain/limitprobe.py
"""

from __future__ import annotations

import json
import os
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from kober.checker import OPT_TIERS, HostFault, compile_source

TARGET_SRC = "int f(int x){return x*3+1;}\n"
_DEFS13 = "#define A0 1\n" + "".join(f"#define A{i} (A{i - 1}+A{i - 1})\n" for i in range(1, 14))
_DEFS25 = "#define A0 1\n" + "".join(f"#define A{i} (A{i - 1}+A{i - 1})\n" for i in range(1, 26))
# The parity table's names for them (sha256 of [source, header], first 16 hex digits).
SOURCES = {
    "tests/c6969c19a3fad798": _DEFS25 + "#if A25\n#endif\n" + TARGET_SRC,
    "tests/322aad5c4c3a0a94": _DEFS13 + "#if A13\n#endif\n" * 4000 + TARGET_SRC,
}
_SAMPLE_S = 0.02


class _Sampler(threading.Thread):
    """Last /proc sample of every cc1 process alive while it runs."""

    def __init__(self) -> None:
        super().__init__(daemon=True)
        self.seen: dict[int, dict] = {}
        self.stop = threading.Event()

    def run(self) -> None:
        while not self.stop.is_set():
            now = time.monotonic()
            for pid in filter(str.isdigit, os.listdir("/proc")):
                try:
                    if Path(f"/proc/{pid}/comm").read_text().strip() != "cc1":
                        continue
                    run_ns, wait_ns, _ = Path(f"/proc/{pid}/schedstat").read_text().split()
                    status = dict(
                        line.split(":", 1) for line in Path(f"/proc/{pid}/status").read_text().splitlines()
                    )
                except (OSError, ValueError):
                    continue
                entry = self.seen.setdefault(int(pid), {"first": now, "states": {}})
                state = status["State"].split()[0]
                entry["states"][state] = entry["states"].get(state, 0) + 1
                entry.update(
                    last=now,
                    run_s=int(run_ns) / 1e9,
                    runq_wait_s=int(wait_ns) / 1e9,
                )
                hwm = int(status.get("VmHWM", "0 kB").split()[0]) >> 10
                entry["hwm_mib"] = max(entry.get("hwm_mib", 0), hwm)
            time.sleep(_SAMPLE_S)

    def report(self) -> list[dict]:
        rows = []
        for e in self.seen.values():
            life = e["last"] - e["first"]
            rows.append(
                {
                    "seen_s": round(life, 2),
                    "run_s": round(e["run_s"], 2),
                    "runq_wait_s": round(e["runq_wait_s"], 2),
                    "other_s": round(max(0.0, life - e["run_s"] - e["runq_wait_s"]), 2),
                    "hwm_mib": e["hwm_mib"],
                    "states": e["states"],
                }
            )
        return rows


def _check(name: str, tier: str) -> dict:
    start = time.monotonic()
    try:
        status = compile_source(SOURCES[name], tier).reject_reason or "ok"
    except HostFault as exc:
        status = f"not_judged:{exc.reason}"
    return {"source": name, "tier": tier, "status": status, "wall_s": round(time.monotonic() - start, 2)}


def _meminfo() -> dict[str, int]:
    fields = dict(line.split(":", 1) for line in Path("/proc/meminfo").read_text().splitlines())
    return {k: int(fields[k].split()[0]) >> 10 for k in ("MemTotal", "MemAvailable", "SwapTotal", "SwapFree")}


def _counters() -> dict[str, int]:
    rows = dict(line.split() for line in Path("/proc/vmstat").read_text().splitlines())
    out = {k: int(rows.get(k, 0)) for k in ("pswpin", "pswpout", "pgmajfault")}
    for res in ("cpu", "memory", "io"):
        path = Path(f"/proc/pressure/{res}")
        if path.exists():
            some = path.read_text().splitlines()[0]
            out[f"psi_{res}_some_ms"] = int(some.rsplit("total=", 1)[1]) // 1000
    return out


def main() -> int:
    print(json.dumps({"nproc": os.cpu_count(), "affinity": len(os.sched_getaffinity(0)), "mem_mib": _meminfo()}))
    for jobs in (1, 2, 4):
        sampler = _Sampler()
        sampler.start()
        before = _counters()
        checks = [(n, t) for n in SOURCES for t in OPT_TIERS]
        with ThreadPoolExecutor(jobs) as pool:
            for row in pool.map(lambda c: _check(*c), checks):
                print(json.dumps({"jobs": jobs, **row}), flush=True)
        after = _counters()
        sampler.stop.set()
        sampler.join()
        for proc in sampler.report():
            print(json.dumps({"jobs": jobs, "cc1": proc}), flush=True)
        delta = {k: after[k] - before.get(k, 0) for k in after}
        print(json.dumps({"jobs": jobs, "host_delta": delta, "mem_mib": _meminfo()}), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
