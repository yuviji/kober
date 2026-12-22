# Proving Ground task generation

This is the task half of the Proving Ground (proposal section 4.3): the public corpus, the private per-miner mutation pipeline, the strip step and the issue gates, plus the attackers that test them. The reference (floor) miner is a separate work item.

Code lives in `kober/taskgen/`, data in `corpus/`, tests in `tests/taskgen/`.

## What a miner receives

For each task a miner gets (`task.json`):

- `target.o`: an x86-64 ELF relocatable object built by the pinned checker toolchain;
- `symbol`: the target function, always `fn_<10 hex>`;
- `tier` and `flags`: the full Season 1 compile command from `kober.checker.compile_flags(tier)`, `-fno-pie -nostdinc` included (see `docs/checker.md`);
- `toolchain_id` and `checker_version`: the exact toolchain and checker build that made and verifies the task;
- `context.h`: the types the code uses and the prototypes of the target, of every helper that survives in the object and of every external symbol the object refers to. Names are stripped (every tag included), items come in a seed-shuffled order, and there is no data and no initial value in it;
- `helpers`: the other functions defined in `target.o`. A miner must write them too, because the checker compares every function the target reaches by content;
- `notices`: `corpus/NOTICES.txt` and its sha256.

The validator keeps the secret source, which starts with `#include "context.h"`. Every task is issued only after the checker's own `compile_source`, allow-list included, compiles that source to the identical object, and the tests run `kober.checker.check` on every committed sample.

## The corpus

1,290 self-contained C function units from four pinned, permissively licensed projects:

| Source | Version | Upstream | Licence (SPDX) | Units |
| --- | --- | --- | --- | --- |
| musl | 1.2.5 (commit `0784374d`) | `github.com/kraj/musl` tag `v1.2.5` (mirror), cross-checked against the official `musl-1.2.5.tar.gz` | MIT, with per-file SunPro, BSD-2-Clause, BSD-3-Clause, ISC and public-domain notices | 581 |
| BearSSL | 0.6 | `bearssl.org/bearssl-0.6.tar.gz` | MIT | 523 |
| Monocypher | 4.0.2 (commit `0d85f98c`) | `github.com/LoupVaillant/Monocypher` | BSD-2-Clause OR CC0-1.0 (units that also use musl headers: `(BSD-2-Clause OR CC0-1.0) AND MIT`) | 103 |
| zlib | 1.3.1 (commit `51b7f2ab`) | `github.com/madler/zlib` | Zlib | 83 |

- `corpus/manifest.json` has the archive URL and sha256, the upstream commit, and the path, sha256 and SPDX id of every upstream file that contributed to a unit, 692 files in all.
- `corpus/licenses/` has each project's licence text; `corpus/notices/` has the copyright notice of every contributing file, verbatim (unit files carry no comments, so the notices live here).
- `corpus/NOTICES.txt` is both folders in one file (`python -m kober.taskgen.notices` rebuilds it). Task objects are binaries built from BSD-2-Clause, BSD-3-Clause, SunPro, ISC, MIT and Zlib code, and the BSD licences require their notices to travel with binary redistributions, so every task's `notices` field names this bundle and its sha256, and the miner package ships it. The bundle is global on purpose: a per-task attribution list would name the task's host.
- **musl provenance.** `musl.libc.org` did not answer from the build box, so musl came from the `kraj/musl` mirror. `corpus/manifest.json` records the official `musl-1.2.5.tar.gz` sha256 (`a9a118bbe84d8764da0ea0d28b3ab3fae8477fc7e4085d90102b8596fc7c75e4`, fetched as Debian's byte-identical `musl_1.2.5.orig.tar.gz`), and every one of the 466 upstream musl files the corpus uses (the generated `bits/alltypes.h` excluded) has the same sha256 in the official tarball (rechecked 2026-12-07).
- `corpus/index.json` lists each unit: id, source file, function, SPDX expression, origin files, and its instruction count at each tier.
- `corpus/units/<lib>/<file>__<function>.c` holds the units themselves.

Instruction counts at `-O2`: median 57, 10th percentile 18, 90th percentile 298, maximum 2,456. Every unit compiles at all four tiers and has at least 12 instructions at `-O2`.

### How units are extracted

`kober/taskgen/corpus_build.py` does it in two steps:

```
uv run python -I kober/taskgen/corpus_build.py fetch --dir /tmp/kober-src
uv run python -I kober/taskgen/corpus_build.py build --dir /tmp/kober-src --out corpus
```

1. **Fetch.** Download each pinned archive into its own new directory, check the sha256, unpack it with tarfile's `data` filter. Nothing from the upstream trees is ever executed: no configure, no make, no build scripts. musl's generated `bits/alltypes.h` is produced by a Python port of its `mkalltypes.sed` that only reads the `.h.in` files.
2. **Preprocess.** `gcc-13 -E -std=c11 -nostdinc` over each source file, with musl's public headers as the only libc. A few `-D` definitions remove GCC-only syntax (`__attribute__`, `__extension__` and similar); `asm` statements become a sentinel call, so any function that depends on them is dropped, never silently changed.
3. **Parse** the preprocessed file with pycparser 3.12 and canonicalise builtin type spellings (`long unsigned int` becomes `unsigned long`), so identical typedefs from different projects merge.
4. **Close over dependencies.** For each function defined in the file itself (not in a header), collect the typedefs, struct, union and enum definitions, static helper functions and data it references, transitively. Non-static functions it calls appear as prototypes only, so calls stay relocations. The unit is regenerated as plain C with no `#include` at all, and the target function gets external linkage.
5. **Validate.** The unit must re-parse, be at most 64 KiB, compile at `-O0`, `-O1`, `-O2` and `-Os`, define the symbol at each tier, and have at least 12 instructions at `-O2`.
6. **Deduplicate** by unit text and by `-O2` machine code.

957 files were scanned, 1,925 candidate functions came out, 1,861 had distinct text, and 1,290 survived validation and deduplication. 103 files did not preprocess (headers this setup does not provide, for example syscall numbers or locale internals); they are listed in `corpus/build-log.txt`.

Nine musl units (`fmaf`, `fmal`, `ilogb`, `ilogbf`, `ilogbl`, `llrintl`, `nearbyint`, `nearbyintf`, `nearbyintl`) open their function with `#pragma STDC FENV_ACCESS ON`, which the checker's allow-list rejects. GCC 13 does not implement that pragma, so the builder drops it (`drop_ignored_pragmas` in `corpus_build.py`). `tests/taskgen/test_corpus.py` puts it back and checks that each of the nine compiles to the identical object at all four tiers, on whichever toolchain runs the tests (CI runs it on the Season x86-64 toolchain and the arm64 dev host runs it on the cross compiler).

## Seeds

```
derive_seed(validator_seed, hotkey, tempo) =
    SHA-256("kober/taskgen/v1" || u32(len seed) || seed || u32(len hotkey) || hotkey || u64(tempo))
```

Inputs are length-prefixed so no two inputs share an encoding. All randomness after that comes from `Rng`, which is SHA-256 in counter mode with labelled child streams (`task0`, `attempt3`, `donor1` and so on). It does not depend on Python's `random` module, so it is stable across Python versions and processes. `batch(validator_seed, hotkey, tempo, n=8)` derives task `i` from the child stream `task{i}`, never reuses a host function within a batch, and returns `Task` objects. The same seed, corpus and toolchain always give the same tasks; `tests/taskgen/test_samples.py` regenerates all 32 committed samples, `secret.c` included, in two fresh processes with different `PYTHONHASHSEED` values and compares every byte.

## The mutation grammar (public)

The grammar is public by design; the only secret is the validator's seed. `mutate.grammar()` returns the table below for publication. Per attempt:

1. **Tier**, drawn once per task: `O0`:1, `O1`:2, `O2`:3, `Os`:2.
2. **Host**: a corpus unit with 12 to 300 instructions at `-O2`. **Donors**: one (p = 0.65) or two (p = 0.35) units with 6 to 120 instructions. Units the checker's allow-list would reject (nine musl math units carry a `#pragma`) are never drawn.
3. **Fusion** (`fuse`). Each donor's top-level items are merged into the host's unit and the donor's body is spliced into the host at a random top-level position. Donor parameters become locals bound to a host parameter of the same kind, to a small constant, or to a zeroed scratch buffer. The donor's result is fed back into every host return, or guards an early exit, so the optimiser cannot drop it.
4. **Visible rewrites** (`visible.py`), on every mutant, from the task's own "visible" seed:
   - `shuffle_fields` permutes the members of every struct no initializer lists by position;
   - `rewrite_data` redraws every number in every file-scope initializer (integers keep their byte width, floats are scaled by a drawn factor in [0.5, 1.5));
   - `rewrite_literals` redraws the letters and digits of every string literal. Escapes, punctuation and printf conversions keep their shape, so `"rounds=%u$"` becomes something like `"qwhtzc=%u$"`.
5. **Edits**, 8 to 16, each at a function drawn by size (statements + 1) among *every* function in the unit: the host with its fused donor code, and every helper. Operators are drawn by weight among those with a site:

   | Family | Operators (weight) |
   | --- | --- |
   | control flow | `for_to_while` 3, `while_to_for` 1, `invert_loop` 3, `dowhile_to_for` 2, `ifchain_to_switch` 3, `switch_to_ifchain` 3, `single_exit` 2, `if_swap` 2 |
   | small edits | `split_expr` 2, `merge_expr` 2, `compound_assign` 2, `perturb_const` 4, `perturb_op` 3, `retype_local` 3 |
   | non-local | `reorder_stmts` 2 (swap independent assignments), `loop_fission` 2, `loop_fusion` 1, `outline_block` 2 (1 to 3 statements into a new static helper taking its variables by pointer, `noinline` with p = 0.5), `inline_call` 2 (inline a call to a helper the unit defines), `predicate_rewrite` 2 (mirror, negate, De Morgan, `e` to `e != 0`, `&&` into nested ifs), `reassociate` 2, `strength_form` 1 (`x * 2^k` to and from `x << k`), `introduce_temp` 3 (hoist an integer subexpression into a fresh local of a drawn width) |

6. **Synthesised fragments** (`synth.py`; redesigned for hardening, see "Fragment hardening" below). A fragment is a chain of 1 to 3 statement blocks ("segments") written from the seed, each inserted at its own program point of the function, in program order, so host statements run between them. At its point a segment reads whatever the host has in scope there: parameters, initialised integer locals (loop counters included), fields of struct pointers the function was passed, byte loads through pointer parameters and the earlier fragments' accumulators. A segment may overwrite a host local (a "sink", chosen by a conservative analysis), the finished value steers up to two later host `if` conditions, and it is folded into the return value or an early exit. The segment steps draw from random-depth expression DAGs with shared subexpressions, mixing, rotation, xorshift, odd multipliers, selects, comparisons feeding arithmetic, signed and unsigned mixes, nested and early-exit counted loops and small switches, and from constants the compiler rewrites (division and modulo by constants, multipliers that become shift-and-add chains, folded masks and bit selects). The target gets 2 or 3 fragments plus one per 12 statements, at most 8; each helper gets one with p = 0.5. This is the part of every task that no corpus or code search can supply.

Semantics-preserving rewrites check their preconditions (no `continue` that would skip a `for` step, no `break` that would change target, side-effect-free duplicated conditions, no switch fallthrough). Perturbations stay well defined where it matters. Anything that still does not compile is caught by the first gate.

### Why literals and data are rewritten rather than gated

String literals and constant tables are data the miner must reproduce exactly, and the checker compares read-only data by content. Rewriting them is therefore fair: the miner reads the new values off the object, exactly as for any other binary. Gating tasks whose literals match the corpus instead would reject most hosts that print or parse anything, and the remaining tasks would still carry recognisable tables. With the rewrite, the `corpus_data` gate below is a backstop: no varied 16-byte run of any corpus data object, at any tier, may appear in a task.

## Strip

`strip.py` runs before the gates, so the gates judge exactly what is shipped:

- locals and parameters become `v0, v1, ...` and labels `L0, ...`, per function;
- the target becomes `fn_<hash>`, other functions `fn_<hash>_<k>`, file-scope data `d_<hash>_<k>`, typedefs `t<k>`, tags `s<k>`, enumeration constants `E<k>`, struct and union members `f<k>`. Tags are found by walking the whole unit, so a tag that is only referenced or forward-declared is renamed like a defined one. Each namespace is numbered densely (1, 2, 3, ...) in an order drawn from the task's seed (a child stream `names`), so sorting by number does not recover the order of the items in the fused unit. Small gaps remain in the member namespace in 4 of 32 headers (at most two pruned members show), so the count is not fully hidden. C standard types and libc entry points keep their names (`size_t`, `memcpy`, `sin`, ...) because a real binary shows them anyway;
- only what the target reaches survives: the transitive closure of its references over functions, data, prototypes and types. Everything else the fused units carried is dropped;
- **the secret source** is `#include "context.h"` followed by the surviving data (with its initial values), prototypes and function definitions;
- **the context header** holds only types (typedefs, struct, union and enum definitions) and the prototypes of the target, of the helpers that survive in the compiled object, and of the external symbols the object refers to, with parameter names removed. It never holds data or an initial value. Its items come in a seed-drawn topological order (an item follows the items whose names it uses, with typedefs expanded).

A test over every shipped `context.h` asserts that each identifier is a C keyword, a kept standard name, or one of the stripped patterns above. Member names are numbered by their original name across all structs, so two members that shared an upstream name still share a number (`s2.f11` and `s9.f11`): this is a known limit until members are numbered per struct, which needs the type of every member access.

Debug info is off and the object holds only what the source defines.

## Gates

A mutant is issued only if, at its tier, all of these hold (`gate.py`, cheapest first):

| Gate | Rule | Why |
| --- | --- | --- |
| `header_needs_data` | no header type refers to a data object | the header never carries data |
| `compile` | the stripped source compiles and defines the target | the task must be solvable from C |
| `too_short` / `too_long` | 12 <= instructions <= 1,000 | proposal 4.3 floor; the cap keeps regular tasks out of the long-horizon tier |
| `bytes_equal` | not the checker's exact match to the unmutated host | otherwise the original is the answer |
| `ud2_trap` | no `ud2` the unmutated host's function lacks | GCC proved undefined behaviour in the mutant and trapped on it; the fragment (and part of the host) is gone |
| `close_to_original` | m(target, host) <= 0.6 | proposal 4.3 |
| `close_to_corpus` | m(target, nearest corpus function or corpus helper) < 0.6 | proposal 4.3 |
| `helper_in_corpus` | no surviving helper is an exact match to any function the corpus compiles to | a pasted corpus helper is free credit, and its hash names the host |
| `helper_close_to_corpus` | each surviving helper of 12 or more instructions has m < 0.6 to every corpus function | the same bar as the target |
| `corpus_data` | no data object the target reaches shares a 16-byte run (with at least 8 distinct byte values) with any corpus data object, at any tier | a recognisable table names its source |
| `allowlist:*`, `header_changes_code` | the checker's own `compile_source`, allow-list included, accepts the secret source with the shipped header and gives the identical object | every task is solvable by a submission the checker accepts |
| `resample_*` | the grammar-resample gate below | the grammar is public |

This is the issue-gate list of proposal 4.3 step 4 except one gate: step 4 also drops tasks that the public reference (floor) miner matches (retrieval, an open decompiler, a model). That gate is not built yet; it belongs to the floor-miner work item, and until it exists a task can be one the floor miner solves.

m is the checker's fuzzy score: 1 - Levenshtein / max(length) over its instruction tokens (bytes with relocation sites zeroed, plus normalised relocations). The generator always computes it exactly; `kober.checker.similarity` returns the same value whenever the instruction counts are within 10% of each other.

**Helpers: mutate and gate, not reject.** Every surviving helper is mutated (edits land on any function, and helpers draw fragments) and gated like the target. Rejecting every task with a surviving helper was the alternative; GCC inlines nothing at `-O0`, so that would have removed nearly every `-O0` task whose host or donor calls a static helper. Measured below: the two helper gates rejected 35 of 159 sample attempts and 60 of 332 batch attempts, and 18 of 32 samples (62 of 128 batch tasks) still ship at least one surviving, mutated helper.

**Why 0.6 for the nearest-neighbour threshold.** Near-miss pay is 0 at m = 0.9 and positive only above it, so a corpus function below 0.6 leaves at least 40% of the instruction sequence to change before any near-miss pay. For 181 sampled corpus functions at `-O2`, the nearest *other* corpus function has median m = 0.31, and 18% of real functions already have a neighbour at 0.6 or above (measured with the earlier objdump-based score, which tokenises the same instructions). It is the same number as the own-original gate, so there is one published threshold.

**Nearest-neighbour search.** m <= min(len)/max(len), so corpus functions whose length ratio is below the threshold are skipped exactly and every other one gets the exact score. The decision equals an exhaustive search; the measurement below re-checks every issued task exhaustively.

## The grammar-resample gate

The grammar is public and the host is usually easy to find, so the cheapest attack is to redraw the grammar on the same host and donors and keep whatever lands closest. `resample.py` runs that attack before a task is issued, from a stronger position than a real attacker has: every draw gets the task's own host, donors, visible seed (struct layouts, data values and literals, all of which a miner reads off the task) and function signatures.

1. `draws` = 64 fresh draws of the grammar.
2. A greedy climb from the `starts` = 3 best draws by m: `rounds` = 12 rounds, each trying `batch` = 8 single grammar edits on each chain and keeping the best if it raises m (288 climb evaluations, about the size of the 300-step climb the attacker below uses).

A task is rejected if any candidate

- is an exact match (`resample_exact`),
- reaches m >= 0.6 (`resample_m`; the same published number as the other gates),
- reaches mnemonic-only similarity >= 0.8 (`resample_mnemonic`), or
- leaves less than 30% of the target's instructions, by mnemonic, outside a longest common subsequence with it (`resample_aligned`). The synthesised fragments are what keeps this share up: it is the decompilation work Kober actually buys.

A candidate whose compile keeps hitting a sandbox limit (three tries) rejects the task (`resample_incomplete`): an unknown score cannot pass the gate. So does a search that scored too little: fewer than 56 of the 64 draws, or fewer than 90% of the 352 evaluations, got a score (`resample_incomplete`, counted with the other rejections). A candidate the grammar cannot build is skipped and logged with its exception class, but a search that mostly failed to build says nothing about the task. One batch task of the earlier run was issued with at most 285 of 352 candidates scored; the floor now rejects that.

**The fragment oracle (`fragoracle_*`).** The same search also runs, first, with the stream the task's own fragments were drawn from (`Mutant.fragment_seed`): the strongest form of an attacker who has lifted every fragment out of the object. Its rejection reasons are `fragoracle_exact`, `fragoracle_m`, `fragoracle_mnemonic`, `fragoracle_aligned` (same thresholds as above: exact, m >= 0.6, mnemonic >= 0.8, under 30% unaligned) and `fragoracle_incomplete`. It runs first, because it is the stricter search and a doomed attempt stops there. An issued task has passed both searches, so its secret record carries both sets of statistics (`resample` and, nested, `resample.fragment_oracle`), and `measure` reports `fragoracle_best_m`, `fragoracle_best_mnemonic` and `fragoracle_min_unaligned` next to the plain ones. `ResampleGate(fragment_oracle=False)` switches it off (to measure its cost). Because fragments now depend on the host's scope, the oracle hands over the stream, not the exact fragment text: a draw with a different host edit lands a segment at a different point or reads different locals. That is the intended property (the fragment cannot be lifted as text), and it also means the oracle is not an upper bound on a miner who lifts the fragment text from the object by other means.

**Cost and why these numbers.** At most 64 + 288 = 352 evaluations per issued mutant (mutate, strip, compile, extract, score), about 0.2 CPU-seconds each on a native x86-64 core, plus what rejected attempts spend before they stop (draws run in chunks of 16 and a rejection stops at the end of its chunk). Measured on a 2-vCPU GitHub runner, batch of 128: a median of 352 evaluations and 54 s of wall time per issued task (about 110 CPU-seconds), p90 about 120 s; the 32 samples: a median of 358 evaluations, 71 s, p90 148 s (see Measurements, pre-hardening). That fits proposal 4.3 step 4, where expensive gating runs offline when a season's base pool is built. It is too expensive to run per tempo for every miner on a CPU-only validator; the split into an offline base pool plus cheap private final mutations is not built yet (see Known limits). 64 draws is the setting under which 4 of the 32 earlier-generator samples fell to an exact match (an attack of 64 draws and a 300-step climb); doubling either number roughly doubles cost per task. The fragment oracle doubles the evaluation budget of an issued task (704 instead of 352) and adds attempts the oracle rejects (each stops after at most one chunk of 16 draws or one climb round, far cheaper than a full search); the figures above are pre-hardening, and the measured per-task cost of the hardened generator is **pending re-measurement** (see Fragment hardening).

## Measurements

> **Pre-hardening.** Every number in this section (and in Determinism and the arm64 dev host) was measured on the generator before fragment hardening: the old fragment template and no fragment-oracle gate. `corpus/sample-tasks` still holds those tasks until the re-measurement below regenerates them. Nothing here describes the current generator.

Two CI runs on the Season toolchain (native x86-64, `gcc-13.3.0-16-x86_64-linux-gnu`), both from the public demo seed `kober-public-demo-seed-v1`, tempo 0. Raw data, per-task rows included, is in `docs/taskgen-measurements.json`, which records the run each part came from.

| Run | Commit | What it covers | Cost |
| --- | --- | --- | --- |
| run 47793671158 (`taskgen_scope=samples`) | `57bde22` | the 32 samples, regenerated with the current code, rechecked under a second hash seed; inversion, fragment-oracle, header and helper attacks | 202 runner-minutes (198 of shard time, 5 of merge), 52 min wall time |
| run 47778252838 (`taskgen_scope=full`) | `0aad387` | the 32 samples and a fresh 128-task batch (hotkeys `demo-hotkey-4` to `-19`) with the code before the tag-stripping, name-numbering and scored-candidate-floor changes | 410 runner-minutes, 52 min wall time |

**Every sample number below is from run 47793671158. Every batch number is from run 47778252838**, so the batch columns predate those three changes and the batch was not regenerated; the batch objects are not committed, so its header attack could not be rerun. The batch inversion attack ran with the constant solver gated at m >= 0.6, which never fired.

The runners are GitHub's standard Linux runners for a private repository: **2 vCPUs** (AMD EPYC 7763, 9V45 or 9V74, Intel Xeon), 7.7 GiB. In run 47793671158, 4 shards generated one hotkey (8 tasks) each and attacked it, 4 `recheck` shards regenerated the samples under `PYTHONHASHSEED=12345` without attacking, and a merge job assembled everything and ran the header and helper attacks. In run 47778252838, 10 shards generated 2 hotkeys (16 tasks) each and attacked them (2 for the samples, 8 for the batch), 2 `recheck` shards regenerated the samples, and a merge job assembled everything; the shards took 11 to 46 minutes each.

### Inversion attack: no exact match, no task score

`attacks.invert` in oracle mode is handed the task's host, donors, visible seed (struct layouts, data values, literals) and function signatures, makes 64 fresh grammar draws, climbs 300 single-edit steps from the best draw, then runs a greedy constant solver. In run 47793671158 the solver ran on every task (`--solver-min-m 0`), capped at 45 s per task: it hit that cap on all 32 and tried 91 of the 3,925 integer constant sites (2%), in a fixed shuffled order. The solver result is therefore a floor, not the solver's full power. In run 47778252838 the solver was gated at m >= 0.6, which no task reached, so it never ran.

| | sample (32) | batch (128) |
| --- | --- | --- |
| exact matches | **0** | **0** |
| task score s > 0 (needs m > 0.9) | 0 | 0 |
| batch score B per hotkey (min / max) | 0 / 0 | 0 / 0 |
| best m: median / p90 / max | 0.14 / 0.19 / 0.25 | 0.15 / 0.21 / 0.46 |
| tasks with best m >= 0.6 | 0 | 0 |
| best mnemonic-only similarity: median / max | 0.38 / 0.56 | 0.37 / 0.56 |
| attacker time per task: median / p90 (one process) | 157 s / 308 s | 79 s / 234 s |

The baseline, on the previous generator's 32 samples with the same attack: 4 exact matches from 64 draws alone (5 with a hand-guided constant solver), 9 of 32 at 0.9 or above (0.9 itself pays nothing), 26 of 32 at m >= 0.6.

Task score s follows proposal 4.4: s = 1 for an exact match, 0.2 * ((m - 0.9) / 0.1)^2 for 0.9 <= m < 1, else 0. B = sum(w * s) / sum(w) with w = sqrt(instructions) * opt_factor.

What this does **not** show: the attacker uses the same grammar the resample gate already searched, with a similar budget, so a pass is partly by construction.

### Fragment-lifting oracle attack: where the attacker gets close

The resample gate's "30% unaligned" rule holds only because of the synthesised fragments, and a fragment's constants sit in the object as immediates. `attacks.invert --mode fragments` models a miner who has lifted every fragment out of the object: each of its 64 draws and every climb step carries the task's *true* synthesised fragments (it is handed the stream they were drawn from, the strongest form of the lift: placement still varies with the draw), plus the host, donors, visible seed and signatures. It then searches only the remaining edits, with the same 64-draw, 300-step budget and the same capped constant solver as the inversion attack above. Run 47793671158, 32 samples:

| | fragment oracle | inversion attack (no fragments) |
| --- | --- | --- |
| exact matches | **0** | 0 |
| tasks with best m > 0.9 (s > 0) | **2** (0.929 and 0.961; s = 0.017 and 0.075) | 0 |
| tasks with best m >= 0.6 | **14 of 32** | 0 |
| best m: median / p90 / max | 0.56 / 0.85 / 0.96 | 0.14 / 0.19 / 0.25 |
| best mnemonic-only similarity: median / max | 0.79 / 1.00 | 0.38 / 0.56 |
| batch score B per hotkey (max) | 0.008 | 0 |

So handing the attacker the fragments moves the median best m from 0.14 to 0.56 and puts 14 of 32 tasks above the 0.6 gate threshold. The 14 span every tier (1 at `-O0`, 3 at `-O1`, 5 at `-O2`, 5 at `-Os`) and the two that reached the pay band have 113 and 155 instructions, the small end of the range (median 266). No exact match, but near-miss credit is positive above m = 0.9, so a fragment lifter would be paid a little on small tasks. What the number does and does not say:

- The oracle bounds how well fragments are lifted (it gets the lift for free); it is not an upper bound on attacker strength. Nothing here lifts fragments: that is a separate decompilation problem. The fragments are a small published template (mixing, rotation, xorshift, odd multiplier, select, bit branch, counted loop, byte load), so a decompiler or pattern matcher aimed at them is plausible, and this is the open risk for the incentive mechanism.
- The constant solver tried only 1 to 5 of the 43 to 195 constant sites per task (86 of 3,951 overall), so a miner who searches further reaches more than this. Both pay-band tasks have mnemonic similarity 1.00, meaning the instruction sequence is fully recovered and only operands differ: `a4cf431b` (m 0.961, 3 of 87 sites tried) and `7b23f0bd` (m 0.929, 1 of 43 sites tried). A miner that reads immediates straight off the disassembly closes that gap far more cheaply than the bit-flip solver does.
- This was measured on the 32 samples only.
- **This blocks issuing paid tasks and any gaming-resistance claim until fragment hardening is done and re-measured.** The generator is not wired into scoring, and nothing is paid from it.
- Combined with the header attack (host ranked first for half the tasks), a miner who can both find the host and lift the fragments is the attacker to worry about. Closing the gap needs fragment constants that are not plain immediates, richer fragment shapes, or fragments that fold into the host's own data flow. None of that is built.

### Fragment hardening (built; re-measurement pending)

The fragment oracle above showed fragments to be the weak spot: a cut-out block of readable immediates from a tiny template. The hardening below is built and unit-tested; **the measured effect is pending**: no gaming-resistance, acceptance-rate or cost number in this document describes the hardened generator. What changed, per option of the earlier plan:

- **(a) entangled with the host** (`synth.py`). A fragment is a chain of segments at separate program points. `scan` lists every insertion site with the host names usable there (parameters, initialised integer locals declared before the site in an enclosing block, `for` declarations, never a name an inner scope shadows without an initialiser; no site after an unconditional jump, none inside a switch's own block, none between the declarators of `struct { ... } a, b;`). A segment reads those names and the integer fields of struct pointers the function was passed (`p->field`). A pointer parameter is dereferenced only if the host neither tests it (any condition, `!p`, `&&`, comparisons), passes it to any call (an inlined helper may test it: `if (!ok(p))`), nor writes it anywhere; otherwise only its address may be read as a number. Dereferencing a tested pointer lets GCC delete the host's null branch or trap (`ud2`). The gate also rejects any mutant whose function holds a `ud2` the unmutated host's does not (`ud2_trap`). It may write a host local when `safe_sinks` proves every host use of that local harmless: the local is `unsigned int` or `unsigned long` family, and each use is a plain write or a read whose value reaches only a return value, an `if`, ternary or `switch` condition or another sink, through unsigned arithmetic and `/`, `%` or shifts with the local on the left (for 32-bit locals, only beside operands that cannot be signed 64-bit); the value of an assignment or ternary is followed to where it goes. An index, pointer, address, call argument, loop condition, shift count, divisor, store through a pointer, an `if`, `switch` or ternary condition inside any loop, or an `if` or `switch` condition whose branch can jump in a function with a `goto`, disqualifies the local, so the write can neither introduce undefined behaviour nor change how often a host loop runs. The finished value also xors one bit into up to two later host `if` conditions. Writes are expected to be rare because the analysis is conservative (a local used as an index or beside a byte load is out).
- **(c) constants the compiler transforms.** Division by a constant becomes a magic multiply (the divisor is no immediate; a unit test requires at least 18 of 20 divisors to be absent from the object), multipliers are sums or differences of two powers of two (shift-and-add or `lea`; a unit test requires at least 14 of 20 absent as immediates), masks are folded (`(t >> a) & ((1 << k) - 1)`, bit selects `(t & M) | (u & ~M)`), truncations and signed shifts and divisions by constants appear. A modulo multiplies back by its constant, so that constant stays visible. A constant that stays an immediate (random odd multipliers, xor masks) is exactly what the immediate-harvest solver below reads off the object.
- **(b) a richer grammar.** Expression DAGs of depth 2 to 3 with a shared subexpression used twice, comparisons (signed and unsigned) feeding arithmetic, ternaries, `/` and `%` by constants, signed `>>`, truncating casts, nested and early-exit counted loops (at most 9 and 4 by 4 iterations) and switches of 3 or 4 cases. Signed values appear only as casts feeding comparisons, `>>`, and division by a positive constant, so there is no signed overflow.
- **(d) the fragment oracle in the issue gate.** See The grammar-resample gate. Expected effect on generation: roughly 2x evaluations per issued task, plus extra rejected attempts; the old fragment oracle would have rejected about 14 of 32 samples at m >= 0.6.

**Undefined behaviour.** Every operation is defined for every input, given a valid pointer wherever a fragment reads through a pointer parameter the host does not test (fields and bytes up to offset 15, which assumes the caller passes a valid pointer, as the host itself does): unsigned arithmetic, shift counts that are constants in range, divisors that are non-zero constants, counted loops, signed casts only as described. `tests/taskgen/test_fragments.py` compiles fragmented hosts with `-Wall -Wextra -Wnull-dereference -Wshift-count-overflow -Wdiv-by-zero -Warray-bounds -Wstrict-overflow=2` and requires none of the undefined-behaviour warnings, checks the writer's shift counts and divisors by pattern, and tests the sink analysis case by case. No code is executed (the pinned toolchain is a cross compiler and the dev host cannot run x86-64), so there is no sanitizer run; that is a known gap.

Pass criteria, to be measured on x86-64 CI or the box over the 32 regenerated samples plus at least 128 batch tasks and published either way:

- (i) the fragment oracle with the immediate-harvest solver (`attacks.invert --mode fragments`, now with `attacks/harvest.py`: every immediate and displacement of the target, as value, absolute value and 32-bit wrap, plus perturbations of the missing ones, tried at the source constants of the climb's best candidate; `--harvest-seconds`, default 600 per task; reports `sites_tried` against `sites_total`, which must reach 100%, and `values_tried` against `values_total`): 0 exact, 0 tasks with s > 0, at most 10% of tasks at m >= 0.6;
- (ii) `attacks.invert --mode e2e`: the public layout (visible seed, signatures: what `context.h` and the object show a miner) is handed over for free, as in `oracle` mode, but the true host, donors and fragment stream are not; host is the header attack's top-ranked unit, donors come from the next three, every draw re-randomised, half the climb steps propose a fresh fragment from the published `synth.py` grammar, then the harvest solver. Each row records `host_guess_correct` (header top-1 equals the true host; analysis only). This is **not** the template-matching lifter the plan asked for: it finds a fragment only if a random proposal raises m, and with a wrong host guess an exact match is out of reach whatever the fragments are, so a zero here is read together with the host-guess rate. Pass: 0 exact and 0 s > 0. A real lifter is not built;
- (iii) the header attack rerun on the regenerated batch (its numbers predate the strip fix).

The harvest solver is not exhaustive: with the default 600 s it is expected to cover every constant once at about ten values each, far from all candidate values, and the `values_tried` share is reported so a pass is not over-read. No timing figure is claimed until the box run.

### Header attack: the host is still easy to find

`attacks.header` ranks the 1,290 corpus units by IDF-weighted containment of their stripped header items in the task's `context.h` (ties counted against the attacker). It normalises every stripped name to `_`, so it does not use the order or the numbers of the names (they are drawn from the seed and carry no information; see Strip).

| | sample (32), run 47793671158 | batch (128), run 47778252838 |
| --- | --- | --- |
| host ranked #1 | 16 (50%) | 52 (41%) |
| host in the top 3 | 24 | 79 |
| host in the top 10 | 27 | 107 |
| host and every donor in the top 10 | 8 | 32 |

Before (old samples): host #1 for 26 of 32. The header no longer carries data or initial values, its items are shuffled, and every tag is stripped, but struct definitions still name their source: a struct's member types survive the member shuffle, and 7 of the 32 sample headers run to 649 to 790 lines of type definitions, which give a lot to match on. Hiding the host would need type-level mutation (merging, splitting or padding structs) and redrawn enum values (an enum constant such as `16180` is the upstream's own value), which are not built.

### Helpers

Every helper that survives in a task object was checked against every function the unmutated host and donor units compile to: 0 of 23 (sample, run 47793671158) and 0 of 97 (batch, run 47778252838) are identical. Before: 29 of 29.

### Generation

| | sample (run 47793671158) | batch (run 47778252838) |
| --- | --- | --- |
| tasks / attempts (acceptance) | 32 / 159 (20%) | 128 / 332 (39%) |
| per tier, tasks (acceptance) | O0 5 (8%), O1 4 (100%), O2 16 (27%), Os 7 (21%) | O0 10 (11%), O1 36 (41%), O2 47 (56%), Os 35 (53%) |
| wall seconds per task on 2 vCPUs: median / p90 / max | 71 / 148 / 190 | 54 / 122 / 464 |
| resample evaluations per task: median / max | 358 / 495 | 352 / 449 |
| instructions per task: min / median / max | 96 / 266 / 832 | 115 / 289 / 955 |
| tasks with a surviving helper | 18 of 32 | 62 of 128 |
| failed tasks (64 attempts used up) | 0 | 0 |

Rejections across all attempts:

- sample: `resample_aligned` 42, `helper_close_to_corpus` 18, `helper_in_corpus` 17, `fuse` 15, `resample_incomplete` 14, `compile` 8, `resample_mnemonic` 4, `corpus_data` 3, `too_short` 3, `too_long` 2, `resample_m` 1;
- batch: `resample_aligned` 78, `helper_in_corpus` 35, `fuse` 32, `helper_close_to_corpus` 25, `compile` 13, `too_short` 8, `corpus_data` 7, `resample_m` 3, `close_to_original` 3.

The new scored-candidate floor rejected 14 of 159 sample attempts (`resample_incomplete`), which the batch run did not have. Of the 32 sample slots, 22 were issued with the same host and donors as before and 10 differ, because the floor rejected attempts the earlier run had issued, which moves a slot to a later attempt. Checked slot by slot against the earlier run: the 22 unchanged slots have the same host, donors and attempt count and no `resample_incomplete` rejection; the 10 changed slots each have 1 to 3 `resample_incomplete` rejections (14 in total) and each moved to a later attempt. Those 22 tasks compile to the same section contents as before (the same machine code, read-only data and data bytes) and differ only in the symbols and header names; that is why every task id changed (a task id hashes the header). The slower per-task time comes from these extra rejected attempts.

`resample_aligned` dominates: the draw-plus-climb search lines up more than 70% of the target's instructions often enough that one attempt in four fails on it. `-O0` is the expensive tier, because its targets carry every helper and those rarely clear the helper gates.

The gates' margins on the issued tasks:

| | sample: median / max | batch: median / max |
| --- | --- | --- |
| m to own host | 0.05 / 0.09 | 0.04 / 0.23 |
| m to nearest corpus function (exhaustive) | 0.07 / 0.14 | 0.07 / 0.23 |
| best resample m (gate's own search) | 0.12 / 0.23 | 0.14 / 0.37 |
| best resample mnemonic similarity | 0.39 / 0.55 | 0.41 / 0.61 |
| smallest unaligned share | 0.40 / 0.54 (min 0.31) | 0.38 / 0.53 (min 0.30) |

The exhaustive nearest-neighbour search never disagreed with the gate.

### Determinism and the arm64 dev host

- Run 47793671158 generated the 32 samples twice, under `PYTHONHASHSEED=0` and `12345`; `diff -r` found the two trees byte-identical (`results/determinism.txt` in the run's artifact), and the merge step now fails the job on any difference. (That run's merge job reported exit code 1 after it had written every output. Cause: `scripts/dev/linux.sh` runs `bash -lc`, a login shell, and an explicit `exit` there runs Debian's `~/.bash_logout`, which returns non-zero under `set -e`. The step now ends with `[ "$DET" -eq 0 ]` instead of `exit $DET`, the dev image no longer has `~/.bash_logout`, and every push that touches the dev image or the workflow checks both exit statuses in it. The next taskgen dispatch must end green.)
- On the arm64 dev host (Debian's x86-64 cross gcc-13, `gcc-13.3.0-16cross1-x86_64-on-aarch64`), the earlier generation of the 32 samples produced the same task ids with every `target.o`, `context.h`, `secret.c`, `secret.json` and `index.json` byte-identical to CI's; each `task.json` differed only in `toolchain_id` and `checker_version`, which record the host. The regenerated samples have not been re-run on arm64; the unit tests verify each one with `kober.checker.check` there.
- `tests/taskgen/test_samples.py` verifies every committed sample with `kober.checker.check` on either host. It requires the samples to come from the Season toolchain, and compares `checker_version` only when it runs on that toolchain.

### How to reproduce

Dispatch the CI workflow with `taskgen` set. `taskgen_scope=samples` regenerates and attacks the 32 samples only (202 runner-minutes in run 47793671158); `taskgen_scope=full` (the default) also generates and attacks a 128-task batch (410 runner-minutes). For example `gh workflow run ci.yml --ref <branch> -f taskgen=true -f taskgen_scope=samples`. The `taskgen-results` artifact holds `corpus/sample-tasks/`, `docs/taskgen-measurements.json` and every raw report and log. A shard runs, inside `scripts/dev/linux.sh`:

```
PYTHONHASHSEED=0 uv run python -m kober.taskgen.measure --first-hotkey <h> --hotkeys <1 or 2> \
    --emit out/<set> --progress out/<set>.progress --report out/<set>-shard-<h>.json
uv run python -m kober.taskgen.attacks.invert --tasks out/<set> --draws 64 --climb 300 \
    --solver-min-m 0 --solver-seconds 45 --out out/invert-<set>-<h>.json
uv run python -m kober.taskgen.attacks.invert --tasks out/<set> --draws 64 --climb 300 --mode fragments \
    --solver-min-m 0 --solver-seconds 45 --out out/fragments-<set>-<h>.json
```

(the full scope runs the first attack only, with `--solver-min-m 0.6` and no cap). The merge job reruns `measure` over the combined progress records (which skips generation and writes the reports), then runs `attacks.header`, `attacks.helpers` and `python -m kober.taskgen.report` (`--samples-only` merges the new sample numbers into the existing measurements file and keeps its batch). `.github/workflows/ci.yml` has the exact commands.

**Re-measurement of the hardened generator (pending; run on a native x86-64 box, not a Mac).** One script runs all of it:

```
WORKERS=6 scripts/box/fraghard-measure.sh          # scripts/box/fraghard-measure.sh --dry-run prints the commands and estimates
```

It needs a native x86-64 Linux box with `bwrap`, `prlimit` and `uv`, no Docker, and `WORKERS` no larger than the core count (the harvest budget is wall-clock time per task per worker; the script refuses otherwise and does one real sandboxed compile first). It runs four phases, resumable at three levels: a `phase-N.done` marker under `.kt/box-fraghard/` skips a finished phase, an attack whose report already exists is skipped, and generation resumes from `measure`'s per-hotkey progress records; state from another commit is refused. (1) regenerate the 32 samples into `corpus/sample-tasks` (deleting `corpus/PRE_HARDENING_SAMPLES`) and the determinism recheck under another `PYTHONHASHSEED` and 4 workers; (2) the fragments, invert and e2e attacks (harvest 600 s), header and helpers on the samples; (3) the 128-task batch; (4) the fragments attack (harvest 600 s, criterion (i)'s budget), the e2e attack (up to 600 s, what fits in `PHASE4_HOURS`, default 9) and the header attack on the batch. The per-phase estimates it prints are assumptions (250 s per generated task and worker, attacks spending their whole budget): about 0.7, 3.3, 1.5 and 8.9 hours at 6 workers, 14.4 hours in all. The budgets used are recorded in `.kt/box-fraghard/phase4-budget.json` and `summary.md`, which also marks a criterion INCOMPLETE (not PASS) if any attack task errored or the harvest did not run on every non-exact task. The e2e attack is handed the public layout (visible seed, signatures) but not the true host, donors or fragments, and records whether its header-guessed host was the true one. It ends with `.kt/box-fraghard/summary.md`: the criteria readings, measured numbers, commit SHA, commands and wall times. Nothing in this document is a measured claim about the hardened generator until that run is committed. The commands it runs, for reference (`--workers 4` on a 4+ core machine):

```
# 1. the 32 public samples, regenerated into corpus/sample-tasks (replaces the pre-hardening tasks)
PYTHONHASHSEED=0 uv run python -m kober.taskgen.measure --first-hotkey 0 --hotkeys 4 --workers 4 \
    --emit corpus/sample-tasks --progress out/samples.progress --report out/samples-report.json
# 2. a 128-task batch (hotkeys demo-hotkey-4 to -19), not committed
PYTHONHASHSEED=0 uv run python -m kober.taskgen.measure --first-hotkey 4 --hotkeys 16 --workers 4 \
    --emit out/batch --progress out/batch.progress --report out/batch-report.json
# 3. attacks, on both sets (A = corpus/sample-tasks, then out/batch)
uv run python -m kober.taskgen.attacks.invert --tasks <A> --mode fragments --draws 64 --climb 300 \
    --solver-min-m 0 --solver-seconds 45 --harvest-seconds 600 --workers 4 --out out/fragments-<set>.json
uv run python -m kober.taskgen.attacks.invert --tasks <A> --draws 64 --climb 300 \
    --solver-min-m 0 --solver-seconds 45 --harvest-seconds 600 --workers 4 --out out/invert-<set>.json
uv run python -m kober.taskgen.attacks.invert --tasks <A> --mode e2e --draws 64 --climb 300 \
    --solver-min-m 0 --solver-seconds 45 --harvest-seconds 600 --workers 4 --out out/e2e-<set>.json
uv run python -m kober.taskgen.attacks.header --tasks <A> --out out/header-<set>.json
uv run python -m kober.taskgen.attacks.helpers --tasks <A> --out out/helpers-<set>.json
# 4. determinism: step 1 again under PYTHONHASHSEED=12345 into out/recheck, then diff -r corpus/sample-tasks out/recheck
```

Read from the reports: acceptance and rejection reasons (watch `fragoracle_*`, and failed tasks: with the oracle in the gate a host may exhaust its 64 attempts), seconds and evaluations per issued task, the fragment oracle and e2e attackers' exact, s > 0 and m >= 0.6 counts, and `harvest_all_sites_tried` and `harvest_sites_tried_share`. Measure the gate's cost once with `ResampleGate(fragment_oracle=False)` on a few hotkeys to separate the oracle's share. Until step 1 has regenerated and committed the samples, `corpus/PRE_HARDENING_SAMPLES` exists and the slow comparison test in `tests/taskgen/test_samples.py` is a strict xfail (the two-hash-seed agreement test is always enforced) (the samples still verify, but the current generator no longer reproduces them); regenerating deletes the marker and the test is enforced from then on.

## Season 1 floor F

**F = 0.0**, measured on 200 ungated tasks (25 batches), the full sample of record. `SEASON_1.floor` in `subnet/kober_subnet/config.py` is now 0.0 and **replaces the proposal's 0.05 start value** (proposal 4.5 called 0.05 the Season 1 start value until a measurement existed). The Season 1 config hash changed with it, from `aaf762f3bbd997f217e496276e6be3c75b589be054aeac04287f32bf8c715800` to `11c16913c51b52bc5d877d4792fd30c2fa909a01824378e1e801603bf3348a01` (pinned in `tests/subnet/test_scoring.py`); any hash already committed on chain is stale.

What F = 0 means, plainly: `q = max(0, S - F)` is positive for any running score above 0, so a miner earns weight as soon as its running score is above what the free reference miner earns, which is nothing. There is no margin below which a positive score goes unpaid. A miner with m = 0.99 on every task and no exact match converges to S = 0.162 and is paid on it (test `TestNearMissFarming`): near-miss credit, capped at 0.2 per task, is paid from the first task above m = 0.9. The proposal's 0.05 would have absorbed a little of that; the measurement does not justify it, and no margin has been added.

Raw report (rows, batches, provenance, no submitted sources): `docs/floor/season1-floor.json`.

| | floor miner (`kober-floor/1`), ungated |
| --- | --- |
| tasks / batches | **200 / 25** (25 demo hotkeys, 8 tasks each; full, `of_record: true`) |
| exact matches / tasks with s > 0 (m > 0.9) | **0 / 0** |
| tasks with m >= 0.6 | 40 of 200 |
| m: min / p25 / median / p75 / p90 / max | 0.123 / 0.301 / 0.438 / 0.554 / 0.684 / **0.895** |
| m: mean | 0.434 |
| batch score B | 0 on every batch (mean, stdev and 95% bootstrap interval all 0) |
| steady-state running score p50 / p95 / **p99** | 0.0 / 0.0 / **0.0** |
| errors / unjudged / sandbox-limited compiles | 0 / 0 / 0 |
| exact by stage | retrieval 0, permute 0 |
| wall time | 1,163 s with 5 workers on the 8-core box, shared with other jobs |

The closest task reached m = 0.895, below the 0.9 near-miss line, so nothing was paid. 0.895 is close enough that a slightly stronger free miner would start to be paid on some tasks: F = 0 holds for this miner, not for a better free one (see the local miner in `docs/miners.md`, which is a different strategy and does not set F).

**The retrieval-inversion attacker.** Not re-run on the ungated set: it costs about 157 s per task (median, one process), roughly 9 CPU-hours for 200 tasks, and the box is shared. The last measured result is the one above in "Inversion attack: no exact match, no task score": 0 exact, 0 paid, best m median 0.14 and max 0.25 on the 32 samples (run 47793671158, pre-hardening code), 0 of 128 on the batch (run 47778252838). Its converged running score is 0, so it does not raise F. The fragment-lifting oracle is not a miner (it is handed the fragments), and is excluded; it paid 2 of 32 tasks with B at most 0.008, a running score below 0.001, which would not change F at any rounding used here. Re-measure the attacker on the ungated set at the next season boundary, and the floor miner weekly (proposal 4.8).

**Method.** Per task s is `kober_subnet.scoring.task_score` (1 for an exact match, `0.2 * ((m - 0.9) / 0.1)^2` for 0.9 <= m < 1, else 0); per batch of 8, B is the weighted mean; the running score follows `S <- 0.9 S + 0.1 B`; F is the p99 of 4,000 steady-state resamples of the batch scores (`kober.floor.scoring`). The floor miner used the published `Budget()`: `header_k=3`, `image_k=3`, `permute_evals=300`, `stall_restart=100`, seed `kober-floor-seed-v1`, no decompiler and no model. Limits: the proposal's reference miner also has an open decompiler and a model pass, neither built (`model_pass: "not implemented"`), so this is a lower bound on what a free method reaches. Provenance in the report: git commit `8bb6bb7` with a dirty tree (the local-miner files were added while the run was in flight; the floor code and budget were not touched), corpus index sha256, `PYTHONHASHSEED=0`, Intel Xeon, checker version `kober-checker/0.1.0+py3.13+gcc-13.3.0-16-x86_64-linux-gnu+2d48eb2fa7e9+38f770e09f5d`.

Commands (x86-64 Season toolchain, from the repo root):

```sh
PYTHONHASHSEED=0 uv run python -m kober.floor.ungated --hotkeys 25 --emit out/ungated
PYTHONHASHSEED=0 uv run python -m kober.floor.run --tasks out/ungated --out out/season1-floor.json --workers 5
```

## Attackers

`kober/taskgen/attacks/` holds the attacks every generator change must be measured against. They use only what a miner receives plus the public corpus and grammar.

- `invert`: assumes the host and donors were retrieved, draws the grammar `--draws` times, climbs `--climb` single-edit steps from the best draw, then runs a greedy constant solver over every integer constant of the target (by default on every task; `--solver-min-m` limits it to tasks whose climb reached that m). `--mode oracle` (default) also hands every draw the task's visible seed and signatures, which a miner reads off the task; `--mode blind` re-randomises them. `--mode fragments` also hands every draw the stream the task's synthesised fragments were drawn from, so each draw carries the task's true fragment text and only the host edits are left to find (a miner who lifted the fragments out of the object). `--solver-seconds` caps the bit-flip solver per task, trying its sites in a fixed shuffled order. `--mode e2e` uses no oracle input (header-ranked host and donors, re-randomised draws, half the climb steps propose a fresh `synth.py` fragment). After the climb and the bit-flip solver, `attacks/harvest.py` runs the immediate-harvest solver for `--harvest-seconds` per task (default 600; 0 disables) and the report gives sites and values tried against totals.
- `header`: ranks corpus units by IDF-weighted containment of their stripped header items in the task's `context.h`, ties counted against the attacker.
- `helpers`: checks every helper in `target.o` against every function the unmutated host and donor units compile to.

## Sample tasks

`corpus/sample-tasks/` holds 32 tasks from the public demo seed `kober-public-demo-seed-v1`: hotkeys `demo-hotkey-0` to `demo-hotkey-3`, tempo 0. Each task directory has `task.json` (exactly what a miner gets, minus the inline bytes), `target.o`, `context.h` and, because the seed is public, `secret.c` and `secret.json` (host, donors, operator log, similarities, resample statistics, task seed). They come from run 47793671158 (see Measurements), on the Season toolchain.

## Toolchain

Task generation compiles, extracts and compares only through `kober.checker` (`kober/taskgen/toolchain.py`):

- `Toolchain.compile` runs the pinned GCC in the checker's sandbox with `compile_flags(tier)` and the checker's file names, skipping the allow-list scans (the generator compiles its own mutants hundreds of times per task). A compile stopped by a sandbox limit is retried three times and then raises `CompileLimit`; a mutant whose own compile does that is rejected (`compile_limit`).
- `Toolchain.compile_checked` is `kober.checker.compile_source`, allow-list included; every issued task passes it.
- `Toolchain.image` is `kober.checker.extract`, plus the checker's instruction tokens and the Capstone mnemonics.

The corpus image cache (`~/.cache/kober/taskgen/`) is keyed by the corpus digest and the full `checker_version`, so any change to the toolchain, headers, flags or checker code rebuilds it. It holds every function each unit compiles to (unit functions and their helpers) and every data object they reach.

## Tests

```
scripts/dev/linux.sh 'uv sync --frozen && ./toolchain/fetch.sh && uv run pytest -q -m "not slow" tests/taskgen'
scripts/dev/linux.sh 'uv run pytest -q -m slow tests/taskgen'   # regenerates all 32 samples twice (long)
```

They cover:

- seed derivation and `Rng` determinism;
- every operator (control flow, small edits, non-local) applying and still compiling; synthesised fragments surviving `-O2` and every tier; `test_fragments.py`: fragments reading host locals and fields, segments interleaved with host statements, a written host local read by later host code, the sink analysis case by case, no undefined-behaviour warnings, division and multiplier constants not appearing as immediates, the fragment-oracle gate (with a fake evaluator), and the harvest solver recovering the constants of a known shape; the visible rewrites, including literal escapes and printf conversions;
- fusion, and the visible seed pinning what a miner can read;
- batch determinism, different hotkeys and tempos getting different tasks, and every issued task carrying the Season 1 flags and verifying with `kober.checker.check`;
- each gate rejecting what it should: identical, does not compile, too short, one edit from the original, another corpus function, an unmutated surviving helper, a corpus table, a target a grammar draw reproduces;
- strip removing searchable names, and the header holding no initial values and following the seed's order;
- every committed sample verifying with the checker, and all 32 regenerating byte for byte, `secret.c` included, in two processes with different `PYTHONHASHSEED` values (the hash-seed agreement test is always enforced; the comparison with the committed samples is a strict xfail while `corpus/PRE_HARDENING_SAMPLES` exists);
- the notices bundle being current and named by every sample.

## Known limits

- **Fragment hardening is unmeasured.** The pre-hardening numbers (fragment oracle: m >= 0.6 on 14 of 32 samples, m > 0.9 on 2) describe the old template. The hardened design is built and unit-tested, but its effect, its acceptance rate and its cost per task are pending the box run in How to reproduce; until then no gaming-resistance claim stands and nothing is paid from generated tasks. Known weaknesses of the new design: host-local writes are rare because the sink analysis is conservative; the e2e attacker has no template-matching lifter, so a miner with a real lifter is unmeasured; the harvest solver covers about 4% of candidate values at 600 s; no fragment was executed under a sanitizer (the toolchain is a cross compiler); the oracle hands over the stream, not the placement, so it is weaker than an attacker who finds each segment's host context.
- **The host is still retrievable from `context.h`** in about half the tasks (see the header attack). Struct types are shuffled but not otherwise mutated, enum values are the upstream's, and members that shared an upstream name share a number across structs.
- **The reference-miner gate is not built.** Proposal 4.3 step 4 also drops tasks that the public reference miner matches; until the floor miner exists, a task can be one it solves.
- **Per-miner privacy at scale is not designed.** Per-miner tasks cost about 110 CPU-seconds each; a shared base pool with cheap final mutations would let two miners receive siblings of one base task, and a solution to one would be close to a solution to the other. A sibling-solution attacker has not been built or measured.
- **Cost.** About 110 CPU-seconds per issued task on the CI runners, more for `-O0` (8% to 11% of attempts pass). That suits an offline base pool built once per season (proposal 4.3 step 4). The cheap per-validator final mutation on top of that pool is not built, so today every task pays the full gate.
- The corpus leans on crypto and libm code (BearSSL 41%, musl math 18%). More general-purpose sources (sqlite, lua, stb) would widen it.
- A validator whose compiles keep hitting sandbox limits or host faults rejects more mutants, so it may issue different tasks from a faster one. That changes which tasks are issued, never whether a gate is skipped.
