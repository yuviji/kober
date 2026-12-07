"""Compile a fixed set of sources at every tier and write a canonical table of the results.

Two hosts that write the same table produce the same code for every source in
it. The table is how the arm64 cross toolchain is held to the Season's amd64
one (docs/toolchain-parity.md).

    uv run python toolchain/parity.py table --out parity-arm64.tsv --jobs 2
    uv run python toolchain/parity.py diff parity-amd64.tsv parity-arm64.tsv
    uv run python toolchain/parity.py diff docs/parity/parity-amd64.tsv.gz docs/parity/parity-arm64.tsv.gz

Sources:
  - every unit under ``corpus/units/`` at ``--corpus-ref`` (read with
    ``git archive``, never checked out);
  - every distinct source the checker's own test suite compiles, recorded by
    running ``tests/checker`` once with a hook on the sandbox.

Every source goes through ``compile_source`` with the Season flags at each of
the four tiers. A row is ``name, tier, status, object sha256, functions``,
where ``status`` is ``ok``, the reject reason, or ``not_judged:<reason>``, and
``functions`` lists ``symbol=sha256`` for each function the object defines,
hashed over what an exact match compares: code with relocation sites zeroed,
normalized relocations, binding and alignment. Lines starting with ``#`` hold
run metadata and are not compared.
"""

from __future__ import annotations

import argparse
import gzip
import hashlib
import io
import json
import os
import shutil
import subprocess
import sys
import tarfile
import tempfile
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.sections import SymbolTableSection

from kober.checker import OPT_TIERS, ExtractError, HostFault, checker_version, compile_source, extract
from kober.checker import sandbox
from kober.checker.flags import CONTEXT_HEADER_NAME, SOURCE_NAME
from kober.checker.toolchain import HOST_ARCH, TOOLCHAIN_ID

REPO = Path(__file__).resolve().parent.parent
# Statuses decided by an rlimit, or a check the host stopped. Where a source
# sits near a limit, a faster or less loaded host can finish where another
# stops, so a difference here is about the machine, not code generation; the
# diff reports these apart.
LIMIT_STATUSES = {"limit_cpu", "limit_memory", "limit_output", "limit_killed", "preprocessed_too_large"}


def _machine_decided(status: str) -> bool:
    return status in LIMIT_STATUSES or status.startswith("not_judged:")


def corpus_units(ref: str) -> tuple[str, list[tuple[str, str, str | None]]]:
    """(commit, [(name, source, None)]) for every ``corpus/units/**/*.c`` at ``ref``."""
    commit = subprocess.run(
        ["git", "-C", str(REPO), "rev-parse", f"{ref}^{{commit}}"], check=True, capture_output=True, text=True
    ).stdout.strip()
    blob = subprocess.run(
        ["git", "-C", str(REPO), "archive", "--format=tar", commit, "corpus/units"], check=True, capture_output=True
    ).stdout
    units = []
    with tarfile.open(fileobj=io.BytesIO(blob)) as tar:
        for member in tar.getmembers():
            if member.isfile() and member.name.endswith(".c"):
                units.append((member.name, tar.extractfile(member).read().decode("utf-8"), None))
    return commit, sorted(units)


class _Recorder:
    """pytest plugin: remember every (source, context header) the sandbox is given."""

    def __init__(self) -> None:
        self.sources: set[tuple[str, str | None]] = set()
        self._lock = threading.Lock()

    def pytest_configure(self, config) -> None:
        self._real = real = sandbox._run

        def recording(root, args, files, outputs, limits):
            if SOURCE_NAME in files:
                with self._lock:
                    self.sources.add((files[SOURCE_NAME], files.get(CONTEXT_HEADER_NAME)))
            return real(root, args, files, outputs, limits)

        sandbox._run = recording

    def pytest_unconfigure(self, config) -> None:
        sandbox._run = self._real


def test_sources() -> tuple[int, list[tuple[str, str, str | None]]]:
    """(pytest exit code, [(name, source, header)]) for the checker suite's sources.

    Each is named by the sha256 of its source and header, so both hosts name
    the same source the same way.
    """
    import pytest

    recorder = _Recorder()
    code = pytest.main(["-q", "-p", "no:cacheprovider", str(REPO / "tests/checker")], plugins=[recorder])
    named = []
    for source, header in recorder.sources:
        digest = hashlib.sha256(json.dumps([source, header]).encode()).hexdigest()[:16]
        named.append((f"tests/{digest}", source, header))
    return int(code), sorted(named)


def _function_hashes(obj: bytes) -> str:
    elf = ELFFile(io.BytesIO(obj))
    names = sorted(
        {
            sym.name
            for sec in elf.iter_sections()
            if isinstance(sec, SymbolTableSection)
            for sym in sec.iter_symbols()
            if sym["st_info"]["type"] == "STT_FUNC" and isinstance(sym["st_shndx"], int)
        }
    )
    out = []
    for name in names:
        try:
            image = extract(obj, name)
        except ExtractError as exc:
            out.append(f"{name}=error:{exc.code}")
            continue
        canon = json.dumps(
            [image.code.hex(), [r.offset for r in image.relocs], [r.token() for r in image.relocs], image.binding, image.align]
        )
        out.append(f"{name}={hashlib.sha256(canon.encode()).hexdigest()}")
    return ";".join(out)


def _row(name: str, source: str, header: str | None, tier: str) -> str:
    try:
        result = compile_source(source, tier, header)
    except HostFault as fault:
        return "\t".join((name, tier, f"not_judged:{fault.reason}", "-", "-"))
    if not result.ok:
        return "\t".join((name, tier, result.reject_reason, "-", "-"))
    return "\t".join((name, tier, "ok", hashlib.sha256(result.obj).hexdigest(), _function_hashes(result.obj) or "-"))


def _log(msg: str) -> None:
    print(msg, file=sys.stderr, flush=True)


def _host_load() -> str:
    """Processes (and zombies) this user owns, threads, fds, /dev/shm and free memory, for the progress log."""
    uid, procs, zombies, threads = os.getuid(), 0, 0, 0
    for pid in filter(str.isdigit, os.listdir("/proc")):
        try:
            status = Path(f"/proc/{pid}/status").read_text()
        except OSError:
            continue
        fields = dict(line.split(":\t", 1) for line in status.splitlines() if ":\t" in line)
        if int(fields.get("Uid", "-1").split()[0]) != uid:
            continue
        procs += 1
        zombies += fields.get("State", "").startswith("Z")
        threads += int(fields.get("Threads", "0"))
    shm = shutil.disk_usage("/dev/shm").used >> 20 if os.path.isdir("/dev/shm") else -1
    mem = next((line.split()[1] for line in Path("/proc/meminfo").read_text().splitlines() if line.startswith("MemAvailable")), "0")
    fds = len(os.listdir("/proc/self/fd"))
    return f"procs={procs} zombies={zombies} threads={threads} fds={fds} shm={shm}MiB mem_avail={int(mem) >> 10}MiB"


def table(args: argparse.Namespace) -> int:
    started = time.monotonic()
    commit, units = corpus_units(args.corpus_ref)
    pytest_code, tests = test_sources() if args.tests else (None, [])
    jobs = [(n, s, h, t) for n, s, h in [*units, *tests] for t in OPT_TIERS]
    _log(f"{len(units)} corpus units and {len(tests)} test sources, {len(jobs)} compiles, {args.jobs} workers")
    _log(f"  0/{len(jobs)}  {_host_load()}")
    rows = []
    with ThreadPoolExecutor(args.jobs) as pool:
        for i, row in enumerate(pool.map(lambda j: _row(*j), jobs), 1):
            rows.append(row)
            if i % 250 == 0:
                _log(f"  {i}/{len(jobs)}  {time.monotonic() - started:.0f} s  {_host_load()}")
    meta = {
        "host": HOST_ARCH,
        "toolchain_id": TOOLCHAIN_ID,
        "checker_version": checker_version(),
        "corpus_ref": args.corpus_ref,
        "corpus_commit": commit,
        "corpus_units": len(units),
        "test_sources": len(tests),
        "tests_exit_code": pytest_code,
        "rows": len(rows),
        "seconds": round(time.monotonic() - started, 1),
    }
    body = "".join(f"# {k}: {v}\n" for k, v in meta.items()) + "".join(r + "\n" for r in sorted(rows))
    Path(args.out).write_text(body)
    _log(json.dumps(meta))
    return 0


def _load(path: str) -> tuple[dict[str, str], dict[tuple[str, str], tuple[str, ...]]]:
    meta, rows = {}, {}
    data = Path(path).read_bytes()
    text = (gzip.decompress(data) if path.endswith(".gz") else data).decode()
    for line in text.splitlines():
        if line.startswith("# "):
            key, _, value = line[2:].partition(": ")
            meta[key] = value
        elif line:
            name, tier, *rest = line.split("\t")
            rows[(name, tier)] = tuple(rest)
    return meta, rows


def diff(args: argparse.Namespace) -> int:
    meta_a, a = _load(args.a)
    meta_b, b = _load(args.b)
    for key in ("host", "toolchain_id", "corpus_commit", "corpus_units", "test_sources", "tests_exit_code", "seconds"):
        print(f"{key:16} {meta_a.get(key)}  |  {meta_b.get(key)}")
    both = sorted(a.keys() & b.keys())
    same = [k for k in both if a[k] == b[k]]
    differ = [k for k in both if a[k] != b[k]]
    by_limit = [k for k in differ if _machine_decided(a[k][0]) or _machine_decided(b[k][0])]
    codegen = [k for k in differ if k not in by_limit]
    ok_rows = [k for k in same if a[k][0] == "ok"]
    functions = sum(len(a[k][2].split(";")) for k in ok_rows if a[k][2] != "-")
    print()
    print(f"rows compared     {len(both)}")
    print(f"identical         {len(same)}  ({len(ok_rows)} compiled, {functions} functions; {len(same) - len(ok_rows)} same reject)")
    print(f"differ: codegen   {len(codegen)}")
    print(f"differ: limit     {len(by_limit)}  (an rlimit or a host fault decided at least one side)")
    print(f"only in {args.a}: {len(a.keys() - b.keys())}")
    print(f"only in {args.b}: {len(b.keys() - a.keys())}")
    for k in [*codegen, *by_limit][: args.show]:
        print(f"\n{k[0]} -{k[1]}")
        for label, row in (("a", a[k]), ("b", b[k])):
            print(f"  {label}: status={row[0]} object={row[1][:16]}")
        fa = dict(f.split("=", 1) for f in a[k][2].split(";")) if a[k][2] != "-" else {}
        fb = dict(f.split("=", 1) for f in b[k][2].split(";")) if b[k][2] != "-" else {}
        for fn in sorted(fa.keys() | fb.keys()):
            if fa.get(fn) != fb.get(fn):
                print(f"  function {fn}: {str(fa.get(fn))[:16]} vs {str(fb.get(fn))[:16]}")
    return 0 if not differ and a.keys() == b.keys() else 1


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    t = sub.add_parser("table", help="compile every source at every tier and write the table")
    t.add_argument("--out", required=True)
    t.add_argument("--corpus-ref", default="origin/lead/taskgen", help="git ref holding corpus/units")
    t.add_argument("--no-tests", dest="tests", action="store_false", help="skip the checker suite's sources")
    t.add_argument("--jobs", type=int, default=2)
    t.set_defaults(func=table)
    d = sub.add_parser("diff", help="compare two tables; exit 1 on any difference")
    d.add_argument("a")
    d.add_argument("b")
    d.add_argument("--show", type=int, default=20, help="print details for this many differing rows")
    d.set_defaults(func=diff)
    args = parser.parse_args()
    return args.func(args)


if __name__ == "__main__":
    sys.exit(main())
