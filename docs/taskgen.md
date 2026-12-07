# Proving Ground task generation

This is the first half of the Proving Ground (proposal section 4.3). It covers the public corpus, the private per-miner mutation pipeline, the issue gates and the strip step. The reference (floor) miner and the retrieval-inversion attacker come next and are not part of this document.

Code lives in `kober/taskgen/`, data in `corpus/`, tests in `tests/taskgen/`.

## What a miner receives

For each task a miner gets:

- `target.o`: an x86-64 ELF relocatable object compiled with the pinned gcc-13;
- `symbol`: the target function, always `fn_<10 hex>`;
- `flags`: the exact compile flags (one tier of `-O0`, `-O1`, `-O2`, `-Os`);
- `context.h`: every type, global and prototype the function needs, with names stripped (below);
- `helpers`: other functions the secret source defines (usually inlined away; when one survives in the object, the miner has to write it too).

The validator keeps the secret mutated source. `compile(secret.c, tier, context.h)` reproduces `target.o` byte for byte; the tests check this for every committed sample task.

## The corpus

1,290 self-contained C function units from four pinned, permissively licensed projects:

| Source | Version | Upstream | Licence (SPDX) | Units |
| --- | --- | --- | --- | --- |
| musl | 1.2.5 (commit `0784374d`) | `github.com/kraj/musl` tag `v1.2.5` (mirror; `git.musl-libc.org` did not answer from this box) | MIT, with per-file SunPro, BSD-2-Clause, BSD-3-Clause, ISC and public-domain notices | 581 |
| BearSSL | 0.6 | `bearssl.org/bearssl-0.6.tar.gz` | MIT | 523 |
| Monocypher | 4.0.2 (commit `0d85f98c`) | `github.com/LoupVaillant/Monocypher` | BSD-2-Clause OR CC0-1.0 | 103 |
| zlib | 1.3.1 (commit `51b7f2ab`) | `github.com/madler/zlib` | Zlib | 83 |

- `corpus/manifest.json` has the archive URL and sha256, the upstream commit, and the path, sha256 and SPDX id of every upstream file that contributed to a unit, 692 files in all.
- `corpus/licenses/` has each project's licence text; `corpus/notices/` has the copyright notice of every contributing file, verbatim (unit files carry no comments, so the notices live here).
- `corpus/index.json` lists each unit: id, source file, function, SPDX expression, origin files, and its instruction count at each tier.
- `corpus/units/<lib>/<file>__<function>.c` holds the units themselves.

Instruction counts at `-O2`: median 57, 10th percentile 18, 90th percentile 298, maximum 2,456. Every unit compiles at all four tiers and has at least 12 instructions at `-O2`.

### How units are extracted

`kober/taskgen/corpus_build.py` does it in two steps:

```
uv run --no-project --with pycparser==3.12 --with rapidfuzz==3.14.7 python -I kober/taskgen/corpus_build.py fetch --dir /tmp/kober-src
uv run --no-project --with pycparser==3.12 --with rapidfuzz==3.14.7 python -I kober/taskgen/corpus_build.py build --dir /tmp/kober-src --out corpus
```

1. **Fetch.** Download each pinned archive into its own new directory, check the sha256, unpack it with tarfile's `data` filter. Nothing from the upstream trees is ever executed: no configure, no make, no build scripts. musl's generated `bits/alltypes.h` is produced by a Python port of its `mkalltypes.sed` that only reads the `.h.in` files.
2. **Preprocess.** `gcc-13 -E -std=c11 -nostdinc` over each source file, with musl's public headers as the only libc. A few `-D` definitions remove GCC-only syntax (`__attribute__`, `__extension__` and similar); `asm` statements become a sentinel call, so any function that depends on them is dropped, never silently changed.
3. **Parse** the preprocessed file with pycparser 3.12 and canonicalise builtin type spellings (`long unsigned int` becomes `unsigned long`), so identical typedefs from different projects merge.
4. **Close over dependencies.** For each function defined in the file itself (not in a header), collect the typedefs, struct, union and enum definitions, static helper functions and data it references, transitively. Non-static functions it calls appear as prototypes only, so calls stay relocations. The unit is regenerated as plain C with no `#include` at all, and the target function gets external linkage.
5. **Validate.** The unit must re-parse, be at most 64 KiB, compile at `-O0`, `-O1`, `-O2` and `-Os`, define the symbol at each tier, and have at least 12 instructions at `-O2`.
6. **Deduplicate** by unit text and by `-O2` machine code.

957 files were scanned, 1,925 candidate functions came out, 1,861 had distinct text, and 1,290 survived validation and deduplication. 103 files did not preprocess (headers this setup does not provide, for example syscall numbers or locale internals); they are listed in `corpus/build-log.txt`.

## Seeds

```
derive_seed(validator_seed, hotkey, tempo) =
    SHA-256("kober/taskgen/v1" || u32(len seed) || seed || u32(len hotkey) || hotkey || u64(tempo))
```

Inputs are length-prefixed so no two inputs share an encoding. All randomness after that comes from `Rng`, which is SHA-256 in counter mode with labelled child streams (`task0`, `attempt3`, `donor1` and so on). It does not depend on Python's `random` module, so it is stable across Python versions and processes. `batch(validator_seed, hotkey, tempo, n=8)` derives task `i` from the child stream `task{i}`, never reuses a host function within a batch, and returns `Task` objects. The same seed, corpus and toolchain always give the same tasks; `tests/taskgen/test_samples.py` regenerates the committed sample in a fresh process to prove it.

## The mutation grammar (public)

The grammar is public by design. The only secret is the validator's seed. Per attempt:

1. **Tier**, drawn once per task: `O0`:1, `O1`:2, `O2`:3, `Os`:2.
2. **Host**: a corpus unit with 12 to 300 instructions at `-O2`. **Donors**: one (p = 0.65) or two (p = 0.35) corpus units with 6 to 120 instructions.
3. **Fusion** (`fuse`). Each donor's top-level items are merged into the host's unit; identical items are shared and clashing names are renamed. The donor's body is spliced into the host at a random top-level position. Donor parameters become locals bound to a host parameter of the same kind (pointer to pointer, arithmetic to arithmetic, through a cast), to a small constant, or to a zeroed scratch buffer when the host has no pointer. Donor returns become an assignment plus a `goto` to the block's end. The donor's result is fed back so the optimiser cannot drop it: either it is xored, added, subtracted or or'ed into every host return, or it guards an early exit.
4. **Control-flow rewrites**, 1 to 4, operators drawn by weight among those with an applicable site: `for_to_while` 3, `while_to_for` 1, `invert_loop` (while into if + do-while) 3, `dowhile_to_for` (do-while into `for(;;)` with a break) 2, `ifchain_to_switch` 3, `switch_to_ifchain` 3, `single_exit` (every return becomes assign plus goto) 2, `if_swap` (negate the condition, swap the branches) 2.
5. **Small edits**, 2 to 6: `split_expr` 2, `merge_expr` 2, `compound_assign` (`x op= e` to and from `x = x op e`) 2, `perturb_const` 4, `perturb_op` 3, `retype_local` (integer width and signedness of a local or parameter) 3.

Rewrites that preserve meaning check their preconditions: no `continue` that would skip a `for` step, no `break` that would change target, side-effect-free conditions where a condition is duplicated, and no fallthrough when a switch is unrolled. Perturbations stay well defined where it matters: shift counts stay in 1 to 30, case labels and array sizes are never touched, and divisors are never perturbed. Anything that still fails to compile is caught by the first gate. `mutate.grammar()` returns this table for publication.

## Gates

A mutant is issued only if, at its tier, all of these hold (`kober/taskgen/gate.py`):

| Gate | Rule | Why |
| --- | --- | --- |
| `compile` | the stripped source compiles and defines the symbol | the task must be solvable from C |
| `too_short` / `too_long` | 12 <= instructions <= 1,000 | proposal 4.3 floor; the cap keeps regular tasks out of the long-horizon tier |
| `bytes_equal` | masked bytes differ from the unmutated host's | otherwise the original is the answer |
| `close_to_original` | m(mutant, host) <= 0.6 | proposal 4.3 |
| `close_to_corpus` | m(mutant, nearest corpus function) < 0.6 | proposal 4.3 |

Here m = 1 - Levenshtein / max(length) over normalised instructions (proposal 4.2 step 4).

**Why 0.6 for the nearest-neighbour threshold.** Near-miss pay starts at m = 0.9. A corpus function below 0.6 means at least 40% of the instruction sequence still has to change before near-miss pay even starts. The measured baseline also shows that 0.6 is not loose. For 181 sampled corpus functions at `-O2`, the nearest *other* corpus function has median m = 0.31, and 18% of real functions already have a corpus neighbour at 0.6 or above. So an issued mutant is at least as far from the corpus as about four in five genuine library functions are from each other. It uses the same threshold as the own-original gate, so there is one published number.

**Nearest-neighbour search.** Edit similarity obeys m <= min(len)/max(len), so corpus functions whose length ratio is below the threshold are skipped exactly; every other function of the same tier gets the exact score. The gate decision therefore equals an exhaustive search, at about a quarter of the cost (median 2.9 ms against 11.7 ms over 1,290 functions). For a slower similarity backend, `query(..., shortlist=k)` ranks the survivors by a bottom-k MinHash sketch (k = 64) over instruction 3-grams and scores only the top k plus the host and donors. With k = 32 it flipped no gate decision on the 256 measured tasks, but with the fast backend it is not faster than the exact path, so the exact path is the default.

## Strip

`gate.strip` runs before the gates, so the gates judge exactly what is shipped:

- locals and parameters become `v0, v1, ...` and labels become `L0, ...`, per function;
- the target becomes `fn_<hash>`; every other function becomes `fn_<hash>_<k>` and file-scope data becomes `d_<hash>_<k>`. Typedefs become `t<k>`, tags `s<k>`, enumeration constants `E<k>` and struct and union members `f<k>`. C standard types and libc entry points keep their names (`size_t`, `uint32_t`, `memcpy`, `sin`, ...) because a real binary shows them anyway;
- parameter names are removed from every declaration in the context header;
- the context header is the unit's top-level items in their original order, with each function definition replaced by its prototype. The secret source is the function definitions.

Debug info is off (`-g0`) and the object holds only what the unit defines. String literals and constant tables survive, because they are in the object's data anyway.

## Measurements

The measurement uses the public demo seed `kober-public-demo-seed-v1`: 16 hotkeys times 2 tempos times 8 tasks, 256 tasks. It is not a validator secret. The command and its raw output:

```
uv run --no-project --with pycparser==3.12 --with rapidfuzz==3.14.7 \
    python -m kober.taskgen.measure --hotkeys 16 --tempos 2 --report docs/taskgen-measurements.json
```

Results are in `docs/taskgen-measurements.json`. They were measured on the shared 8-vCPU build box (gcc-13 13.3.0-16, Python 3.13.5) while other jobs were running, so timings are noisy.

| Tier | Tasks | Attempts | Acceptance per attempt | Attempts per task (mean, max) | Seconds per task (median / p90 / max) | Instructions (min / median / p90 / max) |
| --- | --- | --- | --- | --- | --- | --- |
| O0 | 29 | 30 | 96.7% | 1.03, 2 | 0.13 / 0.40 / 1.39 | 48 / 190 / 427 / 455 |
| O1 | 68 | 103 | 66.0% | 1.51, 5 | 0.19 / 0.67 / 1.23 | 18 / 106 / 211 / 712 |
| O2 | 97 | 140 | 69.3% | 1.44, 6 | 0.18 / 0.67 / 1.31 | 14 / 99 / 231 / 831 |
| Os | 62 | 89 | 69.7% | 1.44, 4 | 0.20 / 0.77 / 12.08 | 17 / 74.5 / 175 / 268 |
| All | 256 | 362 | 70.7% | 1.41 | | |

Rejections across all attempts: `close_to_original` 32, `fuse` 32 (no compatible parameter binding, or a struct-valued donor), `too_short` 21, `compile` 14, `bytes_equal` 6, `close_to_corpus` 1. No task failed after its 64 allowed attempts. Corpus images are compiled once per tier and cached in `~/.cache/kober/taskgen/`; that one-off step takes about 45 s for all four tiers on 8 threads and is excluded from the per-task times.

Similarity of the 256 issued tasks:

| Measure | min | p10 | median | p90 | max |
| --- | --- | --- | --- | --- | --- |
| m to own host | 0.00 | 0.05 | 0.19 | 0.45 | 0.60 |
| m to nearest corpus function (exhaustive) | 0.07 | 0.16 | 0.29 | 0.50 | 0.60 |
| mnemonic-only similarity to own host | 0.00 | 0.16 | 0.39 | 0.68 | 0.93 |

The last row is the important caveat. m compares whole instructions, operands included, so a change in register allocation alone lowers it a lot. On mnemonics alone, one in ten issued tasks keeps at least 68% of its host's instruction skeleton, and the worst keeps 93%. The gates say "not retrievable by byte similarity"; they do not say "structurally unrelated to the corpus". The retrieval-inversion attacker (next work item) is the real test of whether that matters. If it does, the cheapest fix is a second gate on mnemonic-only similarity to the host and donors.

## Sample tasks

`corpus/sample-tasks/` holds 32 tasks from the demo seed: hotkeys `demo-hotkey-0` to `demo-hotkey-3`, tempo 0. Tiers: 16 `O2`, 7 `Os`, 5 `O0`, 4 `O1`. Instructions range from 14 to 321. Each task directory has `task.json` (exactly what a miner would get, minus the inline bytes), `target.o`, `context.h`, and, because the seed is public, `secret.c` and `secret.json` (host, donors, operator log, similarities). Regenerate with:

```
uv run --no-project --with pycparser==3.12 --with rapidfuzz==3.14.7 \
    python -m kober.taskgen.measure --hotkeys 4 --tempos 1 --emit corpus/sample-tasks
```

## Toolchain seam

Task generation talks to the compiler only through the `Toolchain` protocol in `kober/taskgen/toolchain.py`: `compile(source, tier, context_header)`, `image(obj, symbol)` and `similarity(a, b)`. The `TemporaryGcc13` adapter there shells out to `/usr/bin/gcc-13` with the flags above and parses `objdump -d -r` output. It is temporary; `kober.checker` (pinned ELF reader, relocation masking, Capstone fuzzy score) replaces it. The corpus image cache is keyed by the corpus index digest and an adapter name, so a new backend gets a fresh cache.

## Tests

```
uv run --no-project --with pycparser==3.12 --with rapidfuzz==3.14.7 --with pytest python -m pytest tests/taskgen -q
```

The tests cover:

- seed derivation and `Rng` determinism;
- every operator applying and still compiling;
- fusion;
- batch determinism, and different hotkeys and tempos getting different tasks;
- each gate rejecting what it should (identical, does not compile, too short, one edit from the original, another corpus function);
- strip removing searchable names;
- every committed sample compiling back to its exact object and regenerating from the public seed.

## Known limits

- The corpus leans on crypto and libm code (BearSSL 41%, musl math 18%). More general-purpose sources (sqlite, lua, stb) would widen it.
- `helpers` lists every other function in the secret source, including ones the optimiser inlined away.
- At `-O2` and `-Os`, GCC can split a cold part of a function into `<symbol>.cold`. The temporary adapter reads only `.text.<symbol>`; the checker should define how cold parts count.
- Musl was fetched from a GitHub mirror. The tarball's embedded commit id is the v1.2.5 tag commit, but it should be cross-checked against `git.musl-libc.org` once that host answers.
- Debian's gcc-13 builds PIE code by default. Season 1's pinned flags should state `-fPIE` or `-fno-pie` explicitly, because the choice changes how globals are addressed.
