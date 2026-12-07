# Toolchain parity: arm64 dev host vs the Season toolchain

Season 1 validators compile with Debian's native x86-64 `gcc-13` 13.3.0-16
(`toolchain_id` `gcc-13.3.0-16-x86_64-linux-gnu`). On Apple Silicon the checker
runs natively with Debian's x86-64 cross compiler instead: `gcc-13-cross`
13.3.0-16cross1 with `binutils-x86-64-linux-gnu` 2.44-3, built from the same
GCC and binutils sources (`toolchain_id`
`gcc-13.3.0-16cross1-x86_64-on-aarch64`). This page records how far the two
have been shown to produce the same output.

**Status: development host only.** The arm64 toolchain has its own
`toolchain_id`, so every verdict it writes carries a different
`checker_version` from a Season validator's and is never mistaken for one.
The comparison below found no code-generation difference, but it covers 1,480
sources, not every input a miner could submit. Until parity is shown at a much
larger scale, Season validators run on x86-64.

## What is compared

`toolchain/parity.py table` compiles a fixed set of sources at all four tiers
through `compile_source` (the allow-list, the sandbox and the exact Season
flags) and writes one row per (source, tier):

- `status`: `ok`, the reject reason, or `not_judged:<reason>`;
- the sha256 of the whole object file;
- for every function the object defines, the sha256 of what an exact match
  compares: the code with relocation sites zeroed, the normalized
  relocations, the binding and the alignment.

The sources:

- every unit in `corpus/units/` on `origin/lead/taskgen` at
  `d7f9cb9b9aff6161bcf160c8c5cc00388dcc9add`: 1,290 units from musl, zlib,
  BearSSL and Monocypher, read with `git archive`;
- every distinct source the checker's own test suite compiles (190 of them,
  including its hostile inputs: compile bombs, macro bombs, banned
  attributes, oversized objects), recorded by running `tests/checker` once
  with a hook on the sandbox. Both hosts recorded the same 190.

`toolchain/parity.py diff` compares two tables row by row. Differences where
either side was decided by an rlimit or stopped by the host are counted
apart from code-generation differences.

The driver hands the cross `cc1` exactly the options the native driver does,
including `-imultiarch x86_64-linux-gnu` (checked with `gcc -###` in the
sandbox). The only difference in the driver's commands is the path it runs
`as` from (`/usr/x86_64-linux-gnu/bin/as`, a link to the same
`x86_64-linux-gnu-as` 2.44).

## Result

| | Rows | Identical | Differ: codegen | Differ: limit or host |
| --- | ---: | ---: | ---: | ---: |
| Corpus units | 5,160 | 5,160 | 0 | 0 |
| Checker test sources | 760 | 750 | 0 | 10 |
| **Total** | **5,920** | **5,910** | **0** | **10** |

- **Compiled on both hosts: 5,577 rows, every one byte-identical**: the same
  object sha256 and the same hash for all 10,201 functions (9,332 from the
  corpus, 869 from the tests).
- **Rejected the same way on both: 333 rows**: 36 corpus rows and 297 test
  rows, with the same reject reason each time.
- **No row differs in code generation.**

The 36 corpus rows are 9 musl units that the checker rejects on both hosts
(`banned_directive:pragma`, from `#pragma STDC FENV_ACCESS ON`):
`math_fmaf__fmaf`, `math_fmal__fmal`, `math_ilogb__ilogb`,
`math_ilogbf__ilogbf`, `math_ilogbl__ilogbl`, `math_llrintl__llrintl`,
`math_nearbyint__nearbyint`, `math_nearbyintf__nearbyintf`,
`math_nearbyintl__nearbyintl`. That is a corpus question, not a parity one:
the remaining 1,281 units compile at every tier on both hosts.

### The 10 rows that differ

All 10 are hostile test inputs built to sit at the checker's resource limits.
Which limit stops them first depends on the speed and load of the machine,
which `docs/checker.md` ("Limits and open points") already documents:

| Source | Tier | x86-64 (CI) | arm64 (dev) |
| --- | --- | --- | --- |
| goto maze, 56 KB, no macros (`tests/2619025bdd778d5d`) | O2, Os | `limit_cpu` | `ok` |
| exponential `#if` preprocessor bomb, 577 B (`tests/c6969c19a3fad798`) | all four | `not_judged:host_wallclock` | `limit_memory` |
| the same bomb, 60 KB variant (`tests/322aad5c4c3a0a94`) | all four | `not_judged:host_wallclock` | `limit_memory` |

- The goto maze is the slowest `cc1` input known. On the CI runner, `cc1`
  used up its 10 s of CPU at `-O2` and `-Os`. The Apple Silicon core finished
  within the limit. At `-O0` and `-O1` both hosts compiled it to identical
  objects. Its arm64 `-O2` and `-Os` objects have no x86-64 counterpart, so
  they are not evidence either way.
- The preprocessor bombs run `cpp` into its 2 s CPU limit and its 1 GiB
  address-space limit at about the same moment. On arm64, `cpp` reached
  1 GiB after 1.1 to 1.8 s of CPU, so the memory limit came first. On the
  x86-64 runner it used up its 2 s of CPU at 0.8 to 0.93 GiB, so alone it
  ends `limit_cpu`. In the parity run, four workers compiled all four tiers
  of the same bomb at once on the runner's 2 vCPUs, and the checks ran past
  the 10 s wall clock (not judged, never a verdict). A follow-up probe
  (`toolchain/limitprobe.py`, CI run 47774791414) reproduced all 8 at four
  workers and measured why: each `cpp` waited 2.2 to 6.7 s for a CPU, and
  also spent 1.2 to 5.5 s neither running nor runnable. That off-CPU time
  shows up even with one worker (3.0 to 4.2 s) and is not memory pressure;
  its cause is not established. `docs/checker.md` ("Limits and open points")
  has the table and the worker rule that follows from it.

## Runs

| Host | Where | Workers | Time | Table | sha256 of the uncompressed table |
| --- | --- | ---: | ---: | --- | --- |
| x86-64 | GitHub `ubuntu-24.04` runner (2 vCPUs), CI run 47767548260, artifact `parity-amd64` | 4 | 676 s | `docs/parity/parity-amd64.tsv.gz` | `18e63112c731a021f9a06979341c4f729142958f0238cf3b4a913bb71c9c599b` |
| arm64 | Apple Silicon, `scripts/dev/linux.sh`, Docker capped at 2 CPUs | 2 | 341 s | `docs/parity/parity-arm64.tsv.gz` | `1efbdfcf212e21d947f826475364438f8130f9ad8843e30f88f400dfa2d8e84e` |

Both tables were made from commit `93d0c98` (checker code hash
`82de896a1096`, which both tables' `checker_version` lines carry) and are
committed gzipped, so the result can be checked without the CI artifact,
which expires. `parity.py diff` reads them as they are:

```
$ uv run python toolchain/parity.py diff docs/parity/parity-amd64.tsv.gz docs/parity/parity-arm64.tsv.gz --show 0
rows compared     5920
identical         5910  (5577 compiled, 10201 functions; 333 same reject)
differ: codegen   0
differ: limit     10  (an rlimit or a host fault decided at least one side)
only in docs/parity/parity-amd64.tsv.gz: 0
only in docs/parity/parity-arm64.tsv.gz: 0
```

Both ran the checker suite first to record its sources: 274 passed on each
(70.4 s on the runner, 38.1 s on arm64).

**An earlier x86-64 run is not counted.** The first dispatch (CI run
47765746431) went wrong partway: after about 3,440 compiles the runner could no longer create
processes or threads (`pthread_create failed: Resource temporarily
unavailable` from libclang in the scan children), and every row after that
failed: 2,226 `not_judged:host_os_error`, 237 `scan_error` and 2
`compile_error`. Of the 3,456 rows that run judged without a host error,
3,454 matched the arm64 table exactly. The other 2 were the `compile_error`
rows (`ok` on arm64), the last ones before the failures began. The rerun logged this user's process, zombie, thread and
file-descriptor counts, `/dev/shm` use and free memory every 250 compiles.
All stayed flat, and no row failed. The cause on the first runner was not
found. That run showed one real weakness: a host that cannot create a thread
turned into judged `scan_error` and `compile_error` results, and judged
results are meant to depend only on the source. That is fixed: the scan
child runs with `LIBCLANG_NOTHREADS=1`, so libclang never starts a thread, a
scan child that crashes is not judged (`host_scan_crash`), and the driver's
report that it could not start `cc1` or `as` is `host_os_error`
(`tests/checker/test_review_r4.py` reproduces both under `prlimit --nproc=1`).

## Reproduce

```sh
# arm64 (or any host), in the dev container
git fetch origin lead/taskgen
scripts/dev/linux.sh 'uv sync --frozen && ./toolchain/fetch.sh &&
  uv run python toolchain/parity.py table --out parity-arm64.tsv --jobs 2 --corpus-ref origin/lead/taskgen'

# native x86-64, on CI
gh workflow run ci.yml --ref lead/checker -f parity=true -f corpus_ref=origin/lead/taskgen
gh run download <run id> -n parity-amd64

# compare (exit 1 on any difference); also reads the committed .tsv.gz tables
scripts/dev/linux.sh 'uv run python toolchain/parity.py diff parity-amd64.tsv parity-arm64.tsv'

# the preprocessor bombs at 1, 2 and 4 workers, on native x86-64
gh workflow run ci.yml --ref lead/checker -f limitprobe=true
```

## Open points

- **Scale.** 1,480 sources at four tiers is a first check, not a proof.
  Before arm64 could ever judge for a Season, run the table over the task
  generator's mutants (thousands per Proving Ground round) as well as the
  corpus.
- **Limit cliffs.** The rows above show that a source built to sit at a
  limit can get a different judged result on a faster or less loaded
  machine. This is not specific to arm64. `docs/checker.md` covers it.
