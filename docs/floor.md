# The public reference (floor) miner

The reference miner is the free baseline Kober pays above (proposal 4.5 and 4.8). Its running score on the
*ungated* task distribution sets the floor `F`; a miner earns only for `S - F`, and the task generator will
drop any task the reference miner already scores on (the gate exists in `kober/floor/gate.py` but is not
wired into issue yet). The code is in this repository and will be published with it; it runs on the owner's
hardware, never on validators, and is meant to earn nothing by construction: `F` is set so that a hotkey
running it earns nothing (see "The floor F").

**Status: built, tested and measured once.** On 200 ungated tasks (25 batches) the floor miner got 0 exact
matches, 0 paid tasks and a best m of 0.895, so F = 0.0 (`docs/taskgen.md` "Season 1 floor F",
`docs/floor/season1-floor.json`).

Code in `kober/floor/`, tests in `tests/floor/` (CI runs them), the box runner in `scripts/box/floor-measure.sh`.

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
4. **Verdict.** The best sources, best first and at most `final_checks` (3), go through
   `kober.checker.check`, the checker validators run, until one is not rejected; its result
   `(exact, m, reject_reason)` is what scores.

Budget of record: `header_k=3`, `image_k=3`, `permute_evals=300`, `stall_restart=100`, `final_checks=3`, seed
`kober-floor-seed-v1`. That is at most 2 x 6 + 300 = 312 sandboxed compiles per task (313 with the
decompiler), plus the full check for each candidate whose image equals the target's, plus up to 3 final
checks (the best source first; if the checker rejects it, for example at the allow-list, the next best, so one
reject does not zero a task a lower candidate would pay). The budget is counted in compiles, not seconds, so
`F` does not depend on how fast the box is. `--budget-seconds` adds a wall-clock cap for smoke runs and takes
a run off the record. How long a task takes on the x86-64 box is not measured yet.

**Host faults.** A check the host stopped (`Verdict.judged` false) is retried up to 3 times. A fault a retry
recovered is only counted (`recovered_host_faults`) and the run stays of record. A check that stays
unjudged makes the task row `judged: false`, scores nothing and takes the run off the record
(`unjudged_rows`). A compile the sandbox limits stopped is not "does not compile": it is counted
(`compile_limits`) and also takes the run off the record. On a resumed run, error, unjudged and
sandbox-limited rows are redone; finished rows are kept.

## The floor `F`

Per task, `s` is `kober_subnet.scoring.task_score` (imported, not copied): 1 for an exact match,
`0.2 * ((m - 0.9) / 0.1)^2` for `0.9 <= m < 1`, else 0, and 0 for a rejected submission. Per batch of
tasks `B = sum(w s) / sum(w)` with `w = sqrt(instructions) * opt_factor`; a measurement splits the task set
into batches (one per demo hotkey, 8 tasks each, from `groups.json`).

**The rule: the Season `F` is the 99th percentile of the steady-state running score, not the mean.** A
hotkey's running score is `S <- 0.9 S + 0.1 B` (proposal 4.4). The weight rule `q = max(0, S - F)` is convex,
so if `F` were the mean batch score, a hotkey running this very miner would have an `S` scattering around
the mean, above `F` about half the time, and would earn a small positive weight; the floor code is public,
so anyone could run it on extra hotkeys. Proposal 4.8 says the reference miner earns nothing, so `F` must
sit above the scatter. `kober.floor.scoring.steady_state` resamples the measured batch scores with
replacement, runs the subnet's own `update_running` for 80 batches from `S = 0` and keeps the final `S`, 4000
times from a fixed seed. The report gives p50, p95 and p99 of that distribution, and `F = p99`. The plain mean
batch score, its 95% bootstrap interval and the stdev are reported as diagnostics only. With fewer batches
(25 hotkeys give 25), p99 is itself an estimate; the report's interval and the batch count say how much to
trust it.

**What the figure is called.** The report has `distribution` (`ungated` or `gated`, from the task
directory's marker) and `of_record`. It is true, and the figure is named `F`, only for the default
`Budget()` on the ungated distribution with no `--limit`, no wall-clock cap, no error row, no unjudged row,
no sandbox-limited compile and at least 25 batches (the 200-task sample). Anything else reports `floor_score` with the label "not of record, not an F",
for example the 32 gated public samples ("floor score on issued tasks"). Provenance in the report: git commit
and dirty flag, sha256 of the corpus index, of `groups.json` and of the task index, the generation seed and
tempo, the gates that were off, `PYTHONHASHSEED`, CPU model, checker version.

**How scoring takes `F`.** `subnet/kober_subnet/config.py` holds `SEASON_1.floor = 0.0`, the measured F; it replaced the proposal's 0.05 start value.
`compute_weights` gives each miner `q = max(0, S - floor)`, and `Q_target = target_miners * (1 - floor)`.
That config comment says `F` must be the higher of this miner's and the retrieval attacker's converged
score, measured with this exact `task_score`. Committing the Season 1 value is a one-line config change
done (config hash `11c16913…`); `season_floor_in_use` sits next to the measured figure in the report.

**Open question for Yuvraj (not decided here): which distribution is `F` subtracted from?** The proposal
defines `F` on the ungated distribution, and that stays the default. But miners are scored on issued
(gated) tasks, where the floor miner by construction scores about 0, so subtracting an ungated `F` from
scores on gated tasks may discount free work twice. The report supports deciding: run `--gated` as well and
compare "floor score on issued tasks" with the ungated `F`.

## The reference-miner gate

`kober.floor.gate.floor_matches(task, budget, miner=None)` returns True if the task must **not** be issued:
the floor miner scores `s > 0` on it (an exact match, or `m` above 0.9), or the miner could not be tested on
it. It **fails closed**: an unreadable target, a check the host kept stopping and a compile the sandbox kept
stopping, and any compile the sandbox limits stopped (`compile_limits > 0`, even if the search finished) all answer True, because a task the reference miner could not be run on in full is not known to be hard.
It takes a `kober.taskgen.gate.Task` or a `kober.floor.FloorTask`.

Two budgets, two call sites (proposal 4.3 step 4: the pool is gated offline; validators re-check only the
cheap retrieval baseline):

- `reference_gate(task)`, `OFFLINE_BUDGET` = the full measurement budget: when a season's base pool is built
  offline, on the owner's hardware.
- `retrieval_gate(task)`, `RETRIEVAL_BUDGET` (`permute_evals=0`: retrieval and its compiles, no climb, CPU only):
  the re-check a validator applies to a privately mutated task.

Neither is wired into `kober/taskgen/gate.py` or `pipeline.py` yet: that file is changing on another branch,
so wiring is a follow-up. The full-budget gate is about 312 compiles per candidate task, so it belongs to the
offline pool build, not to issue time.

## The ungated distribution

`kober.floor.ungated` emits the generator's mutants with **every issue condition still on**: the proposal 4.3
step 2 conditions (bytes differ from the original, `close_to_original`, `close_to_corpus`), the helper and
corpus-data gates, size limits, the header and allow-list checks. Only the two gates that ask "can a free tool
already solve this" are off: the grammar-resample gate (`resample=None`) and the reference-miner gate. So the
set holds no unmutated or near-corpus functions, and each task's `secret.json` carries the real `sim_to_host`,
`nn_sim` and helper similarities. A `distribution.json` marker records this. Seeds, hosts and per-hotkey
streams are `kober.taskgen.measure`'s, so slot `i` of hotkey `h` starts from the same first attempt as in the
gated samples (which differ only where the resample gate rejected that attempt).

## Reproduce

On a native x86-64 Linux box (no Docker; needs `uv`, `bwrap`, `prlimit`):

```sh
scripts/box/floor-measure.sh --dry-run                    # print commands and a time estimate
WORKERS=6 scripts/box/floor-measure.sh                    # the record run: 25 hotkeys x 8 = 200 ungated tasks
WORKERS=6 scripts/box/floor-measure.sh --gated            # and the 32 gated public samples, labelled as such
```

The script pins `PYTHONHASHSEED=0` and writes `.kt/box-floor/report-ungated.json` (and `report-gated.json`) and
a log. The names are fixed, so rerunning the command resumes an interrupted run.
The estimate it prints (about 232 tasks at up to 312 compiles; 0.07 to 0.2 s per compile is a guess) is not a
measurement. By hand:

```sh
./toolchain/fetch.sh
PYTHONHASHSEED=0 uv run python -m kober.floor.ungated --hotkeys 25 --emit out/ungated
PYTHONHASHSEED=0 uv run python -m kober.floor.run --tasks out/ungated --workers 6 --out out/floor-report.json
```

The worker pool uses the `spawn` start method (each worker builds its own miner from the corpus image
cache the parent wrote first), so a fork-with-threads hang is not expected; if a run ever stalls, suspect the
pool first. A run appends each finished task to `out/floor-report.<budget tag>.rows.jsonl`; rerunning the same command
resumes, and the report is written even if the run is interrupted (marked not of record). One failing task is
an `error` row, not an abort.

Tests (fast, fake checker and compiler, plus two cheap real-compile tests marked `realcompile`; CI runs
both in the pinned x86-64 image):

```sh
scripts/dev/linux.sh 'uv sync && ./toolchain/fetch.sh && uv run pytest -q tests/floor'
```

Measured results: see `docs/taskgen.md` "Season 1 floor F" (F = 0.0; gated floor score not run).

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
- **`F` needs the attacker too.** The config says `F` is the higher of this miner's and the retrieval
  attacker's score; this PR measures only the former.
- The arm64 dev toolchain has its own `toolchain_id`; numbers meant for the record come from the x86-64
  Season toolchain only.
