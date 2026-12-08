# The public reference (floor) miner

The reference miner is the free baseline Kober pays above (proposal 4.5 and 4.8). Its running score on the
*ungated* task distribution is the floor `F`; a miner earns only for `S - F`, and the task generator drops
any task the reference miner already scores on. It is open source, runs on the owner's hardware, never on
validators, and earns nothing by construction.

**Status: built and tested, not yet measured.** No floor number exists yet; the measurement runs on an
x86-64 box (see "Reproduce"). Every figure below marked "pending" is waiting on that run. Nothing here is
a result.

Code in `kober/floor/`, tests in `tests/floor/`, the box runner in `scripts/box/floor-measure.sh`.

## What it does

The miner reads only what any miner receives (`task.json`, `target.o`, `context.h`; `secret.*` is never
opened) and submits one C source. Per task, with a fixed budget (`kober/floor/budget.py`, version
`kober-floor/1`):

1. **Retrieval.** Two rankings over the public corpus. *Header*: the header attack's IDF-weighted
   containment of each corpus unit's stripped header items in `context.h`
   (`kober.taskgen.attacks.header.HeaderIndex`). *Image*: the checker's instruction-token similarity `m`
   between the target function and each corpus unit's function compiled at the task's tier. The top 3 of
   each (duplicates skipped, so at most 6) are renamed to the task symbol, compiled and scored. If a
   candidate's relocations pair one for one with the target's, the corpus's external names are renamed to
   the target's and the result is scored again. A candidate whose function image equals the target's is
   sent to the full checker; only an exact verdict stops the search.
2. **Decompiler pass (off by default).** `--decompiler` runs an open decompiler found on `PATH`
   (RetDec's `retdec-decompiler`, or the binary named by `KOBER_DECOMPILER`) over `target.o` and takes the
   named function. Its text is one more candidate, compiled and scored like any other.
3. **Permuter climb.** Hill climbing from the best retrieved candidate. One step is one move on a copy of
   the current source and one sandboxed compile; the copy is kept if `m` does not fall. The moves are the
   mutation grammar's own edits (loop and if/switch forms, expression split and merge through temporaries,
   compound assignment, local retyping, constant and operator perturbation) and the generic permuter moves
   (swap operands of a commutative operator, mirror a comparison, reorder adjacent statements, flip prefix
   and postfix increments). After 100 steps without improvement it restarts from the next-best retrieved
   candidate. Every random choice is a counter-mode SHA-256 stream of `(seed, task id, step)`, so a run is
   a function of the budget and the task.
4. **Verdict.** The best source is judged once by `kober.checker.check`, the checker validators run, and
   the result `(exact, m, reject_reason)` is what scores.

Budget of record: `header_k=3`, `image_k=3`, `permute_evals=300`, `stall_restart=100`, seed
`kober-floor-seed-v1`. That is at most 2 x 6 + 300 = 312 sandboxed compiles per task (313 with the
decompiler), plus the full check for each candidate whose image equals the target's, plus the final check.
The budget is counted in compiles, not seconds, so `F` does not depend on how fast the box is.
`--budget-seconds` adds a wall-clock cap on the climb for smoke runs and is off for a measurement of
record. In a smoke run on one throttled arm64 CPU (x86-64 cross compiler), three ungated tasks took 22 to 57 s
each at 306 compiles (0.07 to 0.19 s per compile). That is a timing observation, not a result: those three
tasks ended at m = 0.22, 0.31 and 0.34, and the floor itself is pending.

## The floor `F`

Per task, `s` is `kober_subnet.scoring.task_score` (imported, not copied): 1 for an exact match,
`0.2 * ((m - 0.9) / 0.1)^2` for `0.9 <= m < 1`, else 0, and 0 for a rejected submission. Per batch of
tasks `B = sum(w s) / sum(w)` with `w = sqrt(instructions) * opt_factor`. A hotkey's running score is
`S <- 0.9 S + 0.1 B` (proposal 4.4), so if its batches are draws from one distribution with mean `mu`,
`S` converges to `mu`. The reference miner is one hotkey; a measurement splits the task set into batches
(one per demo hotkey, 8 tasks each, from `groups.json`, else consecutive runs of 8 in `index.json`) and
reports

```
F = mean over batches of B
```

with a 95% bootstrap interval over batches (2000 resamples, fixed seed) and, as a sanity figure only,
`S_replayed`, the recursion run over the batches from `S = 0`, which starts below `mu` and is not `F`.

**How scoring takes `F`.** `subnet/kober_subnet/config.py` holds `SEASON_1.floor = 0.05`, a placeholder.
`compute_weights` gives each miner `q = max(0, S - floor)`, and `Q_target = target_miners * (1 - floor)`.
That config comment says `F` must be the higher of this miner's and the retrieval attacker's converged
score, measured with this exact `task_score`. Committing the Season 1 value is a one-line config change
after the measurement; `kober.floor.run` prints `season_floor_in_use` next to the measured `F`. Pending.

## The reference-miner gate

`kober.floor.gate.floor_matches(task, budget=GATE_BUDGET, miner=None)` returns True if the floor miner
scores `s > 0` on the task (an exact match, or `m` above 0.9), which is what the generator must refuse to
issue (proposal 4.3 step 4). `GATE_BUDGET` is retrieval and a 60-compile climb, CPU only. It takes a
`kober.taskgen.gate.Task` or a `kober.floor.FloorTask`. It is **not wired into** `kober/taskgen/gate.py`
or `pipeline.py` yet: the generator gate is changing on another branch, so wiring it in is a follow-up.
Two things to decide there: a gate that runs at issue time costs up to 60 compiles per candidate task, and
the gate budget is weaker than the measurement budget, so a task the gate lets through can still be
solved by the full miner (that is what `F` then absorbs).

## Reproduce

On a native x86-64 Linux box (no Docker; needs `uv`, `bwrap`, `prlimit`):

```sh
scripts/box/floor-measure.sh --dry-run                    # print commands and a time estimate
WORKERS=6 scripts/box/floor-measure.sh                    # the 32 gated public samples
WORKERS=6 scripts/box/floor-measure.sh --ungated 16       # F's own distribution: 16 hotkeys x 8 tasks
```

The script writes `.kt/box-floor/report-<stamp>.json` (rows per task, batches, `F`, interval, budget,
checker version) and a log. By hand:

```sh
./toolchain/fetch.sh
PYTHONHASHSEED=0 uv run python -m kober.floor.ungated --hotkeys 16 --emit out/ungated
uv run python -m kober.floor.run --tasks out/ungated --workers 6 --out out/floor-report.json
```

`kober.floor.ungated` emits the generator's mutants before every gate that asks whether a free tool can
solve the task (corpus-distance, helper, corpus-data and grammar-resample gates are off); a mutant still
has to compile, define the target, stay within the size limits and pass the checker's allow-list. Seeds and
per-hotkey streams are `kober.taskgen.measure`'s, so slot `i` of hotkey `h` starts from the same first
attempt as in the gated samples.

Tests (fast, fake checker and compiler; two real-compile tests marked `slow`):

```sh
scripts/dev/linux.sh 'uv sync && ./toolchain/fetch.sh && uv run pytest -q tests/floor'
```

Measured results: **pending** (floor `F`, exact and paid counts per stage, interval).

## Known limits

- **No decompilation model.** The proposal's reference miner includes an LLM4Decompile-class model and a
  fixed number of compile-and-fix rounds. Neither is implemented (`ModelDecompiler` is a stub that
  declines and the report says `model_pass: "not implemented"`). So `F` measured here is a lower bound on
  what a stronger free tool reaches, and the Season value should not be set from it alone.
- **No decompiler is installed.** The RetDec hook is written against its documented command line and
  tested with a stand-in binary, never against RetDec itself; nothing downloads one. Its output (types,
  globals) often will not compile under `-nostdinc`, and the pass keeps only the named function behind a
  small typedef prelude. Treat it as unproven until someone runs it on the box.
- **Retrieval only sees the corpus.** Tasks built from fragments the corpus lacks are out of its reach by
  design; hill climbing on `m` is a weak guide on small functions, where `m` is flat.
- **Context is used for ranking only.** The miner does not otherwise read `context.h` (for example to
  recover struct layouts or helper prototypes).
- **Gate not wired in**, see above. **Batching** for ungated tasks uses the demo hotkeys' groups; real
  per-hotkey streams will differ.
- The arm64 dev toolchain has its own `toolchain_id`; numbers meant for the record come from the x86-64
  Season toolchain only.
