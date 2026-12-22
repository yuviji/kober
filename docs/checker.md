# The Kober checker

The checker is the product. Anyone with the repo can reproduce any verdict, byte for byte. It never runs miner code: it compiles a candidate in a sandbox and compares bytes.

## Season 1 compile command

Every target and every candidate is compiled with exactly this, plus one tier flag (`-O0`, `-O1`, `-O2` or `-Os`):

```
x86_64-linux-gnu-gcc-13 -c <tier> -std=c11 -nostdinc -isystem /kober/include
  -march=x86-64 -mtune=generic -fno-pie
  -ffunction-sections -fdata-sections -fno-reorder-blocks-and-partition -fmerge-constants
  -fno-stack-protector -fno-stack-clash-protection -fcf-protection=none
  -fno-asynchronous-unwind-tables -fno-unwind-tables -g0 -fno-ident
  -Werror=date-time
```

Code gets the list from `kober.checker.compile_flags(tier)` (the source of truth is `FIXED_FLAGS` in `kober/checker/flags.py`). The checker adds `-fmax-errors=20`, which only shortens error output. GCC 13.3.0-16 hands cc1 exactly these options, plus `-imultiarch x86_64-linux-gnu`, which does nothing under `-nostdinc` (checked with `gcc -###` in the sandbox). The task generator must compile targets through `compile_source`, or with this exact list, or its targets will not match.

## Verify a match yourself

```sh
uv run kober verify target.o candidate.c --symbol clamp --opt O2
```

```
MATCH     clamp  -O2  identical bytes, relocations and rodata
{"checker_version":"kober-checker/0.1.0+py3.13+gcc-13.3.0-16-x86_64-linux-gnu+<manifest>+<code>","exact":true,"hotkey":"","m":1.0,"reject_reason":null,"task_id":""}
```

`py3.13` is the Python minor version running the checker; `<manifest>` and `<code>` are 12 hex digits each (see `checker_version` below); `kober toolchain info` prints the real string.

The exit code is 0 on an exact match and 1 otherwise, 2 if the target object or the toolchain is unusable, and 3 if this machine could not judge the candidate (see "Judged and not judged"). The JSON verdict goes to stdout and the one-line summary to stderr. Add `--header ctx.h` if the task ships a context header. The first run downloads the pinned compiler (about 37 MB, about 3 seconds).

Related helpers:

- `kober compile src.c --opt O2 -o out.o` compiles a source under the same rules.
- `kober disasm out.o --symbol clamp` shows the function as the checker sees it.
- `kober toolchain info` prints the toolchain id, the manifest hash and the full `checker_version`.

## What is pinned, and why

**Compiler.** GCC 13.3.0-16 from Debian 13 (trixie), x86-64, as twelve `.deb` files pinned by version and sha256 in `toolchain/packages.lock`: the GCC driver and `cc1`, binutils `as`, and their libraries (isl, mpc, mpfr, gmp, zlib, zstd, glibc). `toolchain/fetch.sh` (or `kober toolchain fetch`) downloads them from the Debian pool, or from snapshot.debian.org by content hash if the pool has moved on. Any file whose sha256 differs is refused. The files are unpacked into a private root, and the sha256 of `cc1`, the driver and `as` is checked again at unpack time and once more the first time each process uses the root, so a corrupted or edited root is refused. The host's own `/usr` is never used, so the host's apt state cannot change a verdict. `toolchain_id` is `gcc-13.3.0-16-x86_64-linux-gnu`.

**Hosts.** The lock holds one package set per host architecture, and `kober toolchain fetch` takes the one for the machine it runs on. The amd64 set above is the Season toolchain: Season validators run on x86-64. The arm64 set is Debian's x86-64 cross compiler (`gcc-13-cross` 13.3.0-16cross1, built from the same GCC 13.3.0 and binutils 2.44 sources) with arm64 builds of the same libraries, eleven `.deb` files pinned the same way, with its own sha256 pins for `cc1`, the driver and `as`. Its `toolchain_id` is `gcc-13.3.0-16cross1-x86_64-on-aarch64`, so every verdict it writes carries a different `checker_version` and cannot pass for a Season validator's. It exists so the checker can be developed natively on Apple Silicon. The driver hands its `cc1` exactly the options listed above (checked with `gcc -###` in the sandbox), and `docs/toolchain-parity.md` has the measured comparison with the Season toolchain. The manifest hash covers only the running host's package rows.

**Headers.** `toolchain/include/` is a small, committed, freestanding set: `stddef.h stdint.h stdbool.h limits.h stdarg.h string.h stdlib.h ctype.h`, with types taken from GCC's predefined macros and library functions as prototypes only. The compiler runs with `-nostdinc -isystem /kober/include`, so these are the only headers that exist. The sandbox never mounts the checkout's files: each run gets a fresh copy of the bytes the manifest hash covers, dated 0 like the source and the context header. A file's mtime is whenever that machine checked it out, and `__TIMESTAMP__` reads the mtime of the file it expands in.

**Flags.** Each task uses one tier (`-O0`, `-O1`, `-O2`, `-Os`) plus these fixed flags (`kober/checker/flags.py`):

| Flag | Why |
| --- | --- |
| `-c -std=c11` | One relocatable object, one language version. |
| `-nostdinc -isystem /kober/include` | Only the pinned headers exist. |
| `-march=x86-64 -mtune=generic` | Spelled out rather than taken from the distro spec file. |
| `-fno-pie` | Debian's gcc-13 is built with `--enable-default-pie`, so this must be explicit. Position-dependent code keeps relocations simple: an indexed global is one absolute `R_X86_64_32S`, other data references are `PC32`, calls are `PLT32`, and nothing goes through the GOT. (`-fno-pic` would add nothing: the driver folds it into `-fno-pie`.) |
| `-ffunction-sections -fdata-sections` | Each function and each data object gets its own section, so a symbol's bytes are its whole section and each referenced object can be found exactly. |
| `-fno-reorder-blocks-and-partition` | At `-O2` GCC would split cold paths into `fn.cold` in `.text.unlikely`, outside the compared bytes. This keeps one contiguous body. |
| `-fmerge-constants` | String literals and FP constants go into mergeable sections at every tier (by default only from `-O1`), so they can be compared one by one even at `-O0`. |
| `-fno-stack-protector -fno-stack-clash-protection -fcf-protection=none` | Hardening some distros switch on by default; off and explicit. |
| `-fno-asynchronous-unwind-tables -fno-unwind-tables -g0 -fno-ident` | No `.eh_frame`, no debug info, no `.comment`: nothing in the object depends on paths or versions. |
| `-Werror=date-time` | `__DATE__`, `__TIME__` and `__TIMESTAMP__`, even built by token pasting, are compile errors (reject `banned_macro:date_time`). GCC does not apply the warning inside a system header, and a linemarker (`# 1 "f.h" 3`) can declare the rest of a file one, so the raw scan bans linemarkers and `#line`. A user macro can still expand inside a pinned header (`#define size_t ...` before `#include <stddef.h>`), and there the warning is silent. So the sandbox, not the warning, is what makes the result fixed: `SOURCE_DATE_EPOCH=0` fixes `__DATE__` and `__TIME__`, and every file the compiler can read is dated 0, which fixes `__TIMESTAMP__` at `Thu Jan  1 00:00:00 1970`. The raw scan also refuses `#define` and `#undef` of reserved names (`__x`, `_X`), so GCC's predefined macros such as `__SIZE_TYPE__` cannot be redefined. |

The **manifest hash** is a sha256 over the toolchain id, `packages.lock`, every pinned header and the flag table. The **code hash** is a sha256 over the checker's own source (`kober/checker/*.py`) and the installed versions of `libclang`, `pyelftools`, `capstone` and `rapidfuzz`. Every verdict carries `checker_version = kober-checker/<version>+py<major>.<minor>+<toolchain_id>+<manifest[:12]>+<code[:12]>`. Two validators whose Python minor version, pins, checker code or dependency versions differ in any way get different strings, so their verdicts cannot be mistaken for each other's.

**Python dependencies** are pinned exactly in `pyproject.toml` and `uv.lock`: `libclang==18.1.1` (allow-list), `pyelftools==0.33` (ELF reader), `capstone==5.0.9` (instruction boundaries) and `rapidfuzz==3.14.7` (edit distance).

## The pipeline (proposal 4.2)

1. **Text rules.** Valid UTF-8, at most 64 KiB, no NUL, no trigraphs (also none formed by joining line splices), no splice left over after joining splices once, no `_Pragma`.
2. **Raw token scan (libclang, in a child process).** `#include` must name a pinned header or `"context.h"`. Banned directives (`#pragma`, `#include_next`, `#embed`, `#ident`, `#line`, GCC linemarkers, and so on), `#define` or `#undef` of a reserved name (`__x` or `_X`, reject `banned_define:<name>`), banned identifiers (`asm`, `__asm__`, `__has_include`, ...), builtins outside the allow-list and `[[` attributes are rejected. libclang never sees a live directive: line splices are joined first (otherwise `%\` newline `:pragma` would become a directive again after the replacement), then every `#` and `%:` becomes `@`, and trigraphs are off. Clang then defines no macros, opens no files and executes no pragmas. libclang only lexes: the disarmed text sits inside `#if 0` ... `#endif`, which the candidate cannot close because it has no `#` left, so clang's parser skips all of it, and the tokens come from `clang_tokenize`, which re-lexes the range raw. The cost is linear in the input's bytes and does not grow with what the source declares: a 115-byte array with a `[0 ... (1<<30)-1]` range designator scans as fast as an empty file. Both libclang scans run in a fresh child (`python -I kober/checker/tokenscan.py`, which imports nothing from the package) that sets its own limits before reading the source: 5 s CPU, 1 GiB address space, 8 MiB stack, with a 30 s wall clock. The densest 64 KiB input (64,000 tokens) takes 0.55 s of child CPU under Rosetta, so the CPU limit is a backstop. The child runs with `LIBCLANG_NOTHREADS=1` as its whole environment, so libclang parses on the calling thread and never needs to start one. If the child hits its CPU rlimit, raises a Python exception or replies with nonsense, the verdict is the reject `scan_error`. If it runs out of wall clock, is killed from outside, dies of SIGABRT, SIGSEGV or SIGBUS, or its Python allocator fails far below its rlimit (the child exits with status 75), the check is not judged. Either way the validator carries on.
3. **Preprocess in the sandbox.** `gcc -E -P -MD` with the task's flags, under its own limits: 2 s CPU (legitimate preprocessing takes milliseconds) and an output cap at 64 KiB, so a macro bomb is stopped the moment its expansion passes the cap. GCC's dependency list must name only the source, the context header and pinned headers.
4. **Preprocessed token scan (libclang, in a child process).** At most 64 KiB (all eight pinned headers preprocess to 3.5 KB). Every macro has been expanded here, so token pasting cannot hide `__asm__`, and `_Pragma` has become a visible `#pragma` line. Attributes are checked here: only `unused`, `aligned`, `packed` and `noinline` are allowed.
5. **Compile in the sandbox.** The flags above. The sandbox is bubblewrap with every namespace unshared (no network), all capabilities dropped and an empty environment apart from `PATH`, `LC_ALL=C` and `SOURCE_DATE_EPOCH=0`. The pinned root is mounted read-only as `/usr` and a fresh copy of the headers read-only, both the headers and the work files are dated 0, the work dir is a fresh tmpfs directory, and there is no host `/etc`, `/home` or `/proc`. Limits: 10 s CPU per process (driver, `cc1`, `as`), 1 GiB address space, 16 MiB output file size, 8 MiB stack, 64 open files, and a 60 s wall clock. The rlimits are set by `prlimit` (util-linux), which then execs bubblewrap. They are not set from a Python `preexec_fn`, because validators call `check()` from threads, and Python code run between fork and exec can deadlock on a lock another thread held at the fork. The scan children set their own limits after they start. The suite runs 200 checks across 8 threads and requires every verdict to equal the serial run's. Nothing produced is ever executed.
6. **Extract and compare (pyelftools, Capstone).** The symbol must be a `STT_FUNC` in an executable `.text*` section. A candidate function over 64 KiB of code (or the target's size, if larger), or with more than 8 times the target's instructions, is the reject `candidate_too_large` (decided from its size before it is disassembled where possible). So is a candidate whose walk over the TU-local functions and data it reaches passes 8 times what the target's walk took, in bytes, relocations or nodes (floors 4 KiB, 64, 16). The budget is checked before each node is read, and it counts, it does not time, so every validator stops at the same point. A `.bss` object is never allocated: it is identified by its size and alignment and counts against the budget at its declared size, so neither the time nor the memory a verdict needs depends on it. It matches when the bytes (relocation sites masked), the binding, the alignment (its section's `sh_addralign`) and the normalized relocation list are all identical. Relocations into read-only data are compared by the content of the object they point at, not by label: GCC's `.LC0` and `.rodata.CSWTCH.5` names and the order of strings inside a merged section do not matter, but one changed byte in a string does. TU-local `static` objects are numbered by first use, so consistent renaming still matches and merging two variables does not. TU-local functions and objects the target references are compared by content however long the chain of references is: each is hashed once, and a reference into a cycle (mutual recursion) names which function it points at. `kober/checker/README.md` has the full normalization table.
7. **Fuzzy score.** `m = 1 - edit_distance / max(len_target, len_candidate)` over instruction tokens, as decomp.me and objdiff show. `m` is exactly 1.0 only for an exact match. Near misses earn credit only above `m = 0.9` (proposal 4.4: `s = 0.2 * ((m - 0.9) / 0.1)^2`, which is 0 at `m = 0.9`), and the edit distance is at least the length gap, so when the instruction counts differ by more than 10% of the longer one, the checker skips the edit distance and reports `m = 1 - |len_target - len_candidate| / max(len_target, len_candidate)`. That is an upper bound on the true score, always below 0.9, and identical on every validator. It is fine for payment, but it is not a score: reports (the floor and attacker numbers, the judge page) must aggregate the task score `s`, or the share of tasks with `m > 0.9`, never the raw mean of `m`, and should show out-of-band values as "below 0.9".
8. **Verdict.** `(task_id, hotkey, exact, m, reject_reason, checker_version)` as canonical JSON, or a `not_judged` result (below).

## Judged and not judged

A verdict has to be a fact about the candidate, never about the validator's machine, or two honest validators disagree. So `check()` returns one of two kinds of result, and `Verdict.judged` says which:

- **Judged.** Every reject, near miss and match. That includes the rlimit-based limits (`limit_cpu`, `limit_memory`, `limit_output`, `preprocessed_too_large`), compiler crashes (`limit_killed`), a scan child at its CPU limit or raising an exception (`scan_error`) and `checker_error:<Name>` for an unexpected exception in the checker's own code: each is decided by the input and the pinned binaries and code, so every validator with the same `checker_version` reproduces it. A deterministic checker bug stays a scored reject on purpose: the batch score is a weighted mean (proposal 4.4), so a miner that could turn a task it cannot solve into an unscored one would gain by dodging.
- **Not judged** (`"status":"not_judged"` in the JSON, which a judged record never carries). The host stopped the check: a wall clock ran out (`host_wallclock`; every wall clock is well above the CPU limits it waits on, so a source that only burns CPU never reaches one, but see "Limits and open points" for a loaded host), a process was SIGKILLed from outside (`host_killed`), the scan child crashed (`host_scan_crash`) or its Python allocator failed (`host_memory`), the driver could not start `cc1` or `as`, a tmpfs was full or the sandbox could not be set up (`host_os_error`), or the validator process raised `MemoryError`, `OSError` or `RecursionError` (`checker_error:<Name>`).

  A scan-child crash counts as the host's because the scan only lexes: no known input comes near its limits (the densest 64 KiB source takes about 0.2 s of CPU), and the one crash ever seen was libclang aborting when a CI runner could not create a thread (`docs/toolchain-parity.md`, "Runs"). Calling such a crash not judged is also the safe side of the policy below. If a submission really does crash the scan, the retry crashes again, the task's own source passes, and the task scores 0. Calling a host fault judged would instead score an honest miner 0 and publish a record no other validator reproduces.

**How the checker tells them apart.** Never from free text. The candidate's own diagnostics (`#warning`, `#error`, `_Static_assert` messages) land on the compiler's stderr, so a phrase like "Killed signal terminated program" there proves nothing. The checker reads:

- the exit status of bubblewrap: killed by a signal means the host (`host_killed` for SIGKILL); `128 + n` means the driver died of signal n;
- the exit status of the scan child: status 75 is its own report of a failed Python allocation, and SIGABRT, SIGSEGV or SIGBUS is a crash;
- and only these stderr lines, matched whole and split on LF alone: the driver's report that `cc1` or `as` died of a signal (`x86_64-linux-gnu-gcc-13: fatal error: Killed signal terminated program cc1`), `cc1`'s out-of-memory messages, GCC's own `-Werror=date-time` error, the `prlimit: ...` or `bwrap: ...` setup errors those two tools print before the compiler starts, the driver's report that it could not start a tool (`x86_64-linux-gnu-gcc-13: fatal error: cannot execute '.../cc1': vfork: Resource temporarily unavailable`), and the measured shapes of a write to a full tmpfs (`src.c:400:1: fatal error: error writing to /tmp/ccG0XheB.s: No space left on device` from `cc1`, `src.c:401: fatal error: when writing output to /tmp/pp.i: ...` from `cpp`, and `/tmp/cc0MDARL.s: Fatal error: ...: No space left on device` from `as`). No source makes a tool fail with ENOSPC: every file the tools write is capped by the output rlimit, which stops them with SIGXFSZ first. That holds per source, not across a pool: work dirs share the host's tmpfs, and each object can reach 16 MiB, so size it at about 32 MiB of `/dev/shm` per worker (Docker's default is 64 MiB; pass `--shm-size` to a containerised validator). `Too many open files` is deliberately not on the list: the 64 open files are the sandbox's own rlimit, and an rlimit outcome is judged. Every candidate diagnostic starts with `src.c:`, `context.h:` or a caret line, and a directive cannot contain a newline. When stderr is longer than the 8 KiB kept, the cut first line is dropped, so padding cannot slide a forged line to the front.

None of the sandbox's limits sends SIGKILL first (CPU sends SIGXCPU, output SIGXFSZ, address space fails the allocation), so a SIGKILL anywhere in the tree came from outside: the kernel OOM killer or an operator.

**What a validator does with a not-judged result.** The validator (the subnet package, which lands on main with the subnet code) settles not-judged checks only after every miner's first checks have finished, one check at a time on an otherwise idle pool, and follows this policy:

1. Retry the check once.
2. If it is still not judged and the miner is already at its exclusion cap (`max_unjudged_tasks`, 1 per miner per round by default), the task scores 0 (`over_cap`).
3. Otherwise check the task's own reference source with the same checker. If the reference is judged normally (an exact match), the fault follows the submission: the task is scored as a reject (`s = 0`), recorded as judged with the host reason as its `reject_reason`.
4. Only if the reference fails too is the task excluded from the batch: its weight leaves the weighted mean, and a miner with no judged task that round keeps its running score.

Each miner also has a settle budget (`settle_budget_s`, 30 s of check time per round by default). Once its retries and reference checks have used it, the miner's remaining not-judged tasks score 0 (`over_budget`): an answer that is slow on a quiet host is the miner's own.

So a miner cannot buy an unscored task. If its submission alone triggers the fault, the reference passes and the task scores 0, exactly what a reject would have scored. A task is excluded only when the validator cannot judge its own source, at most once per miner per round, and the miner controls nothing about that. The most a hostile submission costs the validator is one retry and one reference check within that miner's budget. A not-judged result is never published as a verdict record.

**Memory sizing.** The OOM killer is the one host fault a submission could invite: every compiler process may use up to its 1 GiB address-space limit, so a validator that runs more workers than its RAM can hold can have `cc1` killed under it. Size the worker pool by memory as well as cores:

    workers <= min(cores, (RAM - 2 GiB) / 1.25 GiB)

Per worker, at most one compiler process runs at a time (the driver runs `cc1`, then `as`; the scan children run before and after, never alongside), and each is capped at 1 GiB of address space, which bounds its resident memory. The worker process itself held 56 to 57 MB across every source measured, and a scan child at most 109 MB, so 1.25 GiB per worker covers the cap with room to spare. 2 GiB is left for the OS and the validator's other processes. The highest `cc1` resident set measured is 518 MB: a 115-byte range-designator array, run under Rosetta, which exhausted the 1 GiB address space at that point because the translator reserves address space of its own. Natively, `cc1` can get closer to the cap, which is why the rule uses the cap and not the measurement. 8 workers need at least 8 cores and 12 GiB, and 16 workers 16 cores and 22 GiB. More workers than cores is what turned 8 checks into `host_wallclock` on the parity run ("Limits and open points").

`kober/checker/README.md` has the full list.

## What a match does not cover

A match proves the function's own bytes, relocations, binding and alignment, and the content of the TU-local code and read-only data it reaches. It deliberately does not cover:

- **Writable or external globals, beyond their name.** A relocation to a global symbol is compared by symbol name and addend (proposal 4.1 item 3), because the linker resolves it by name. So `int t[4] = {1,2,3,4};` matches `int t[4] = {9,9,9,9};` and `extern int t[4];`. A global's contents belong to the TU that defines it, not to the function. Defined read-only globals are the exception: they also carry a content hash, because their values are constants the function relies on. TU-local (`static`) writable data has no meaningful name, so it is compared by content.
- **Other functions in the candidate's file.** Extra functions, variables and types that the target never references are ignored.
- **What the code does at run time.** Equal bytes mean equal behaviour, but the checker never runs anything, so it says nothing about a non-matching candidate's behaviour.

Function alignment *is* covered: `__attribute__((aligned(64)))` on the function changes its section's `sh_addralign`, which changes where a linker places it, so it is a mismatch (m = 0.999999). `aligned` stays on the attribute allow-list because it is legitimate, and codegen-relevant, on types and variables.

## Measured

Timings come from four places. Only the first is the kind of machine a validator runs on; the dev containers are for development, not for validator timings.

- **Native x86-64 (CI, `ubuntu-24.04` GitHub runner; this private repository gets the 2-vCPU, 7.7 GiB class).** The full suite: 270 tests in 57.6 s (run 47762411138), including one test that runs 200 checks across 8 threads; 175 tests took 36.4 s before the threaded test and this round's regression tests were added (run 47754477954).
- **Native arm64 dev container (Apple Silicon, `scripts/dev/linux.sh`, capped at 2 CPUs, arm64 cross toolchain).** The full suite: 274 tests in 38.1 s to 182 s depending on what else the machine was running (170 to 182 s with two other test jobs sharing the VM; 270 tests took 40.3 s). With the host-fault tests, 312 tests took 93.8 to 94.9 s with three copies of the suite running at once. No Rosetta: the image and the toolchain are arm64 binaries generating x86-64 code, and `docs/toolchain-parity.md` compares their output with the Season toolchain's.
- **Dev container under Rosetta (Apple Silicon, the earlier amd64 image; no longer used).** About 3 to 4 times slower than native. The full suite: 268 tests (all but the threaded test) took 641 s, and the earlier 175 took 300 s. One honest `check()` at `-O2` takes about 0.8 s on an otherwise idle machine and up to 2.6 s with other containers running, most of it starting the two scan children and two sandboxed compiler runs. A scan child takes about 0.26 s whatever the source declares: 0.26 s for a `[0 ... (1<<24)-1]` designator array and 0.25 s for `(1<<30)`, the same as an empty file. The densest 64 KiB input (64,000 tokens) takes 0.55 s.
- **The earlier Linux build box** (8 cores, Debian 13, shared at a load average of 5 to 16). One `check()` of a 9-line CRC loop at `-O2` that matches its target took a median of 125 ms (minimum 114 ms, 15 runs, after one warm-up), each scan child about 30 ms. The hostile-source table below is from that box, measured before the scan became lexer-only; no row in it was decided by the scan.

**Hostile sources** (whole `check()` unless noted):

| Source | Result | Time |
| --- | --- | --- |
| 245 bytes: `f` calls a static helper of 30,000 macro-expanded statements | `preprocessed_too_large` | 0.2 s |
| the same object built without the caps, judged alone | `candidate_too_large` | 29 ms |
| 249 bytes: 8 MiB of rodata and 40,000 pointers into it | `preprocessed_too_large` | 0.1 s |
| the same object built without the caps, judged alone | `candidate_too_large` | 13 ms |
| `static char big[1UL<<40]` | `candidate_too_large`, flat memory (42 MB peak RSS for the whole process) | 0.16 s |
| exponential `#if` (cpp CPU bomb) | `limit_cpu` | 2.1 s |
| 4,000 `#if` lines of 16k tokens each | `limit_cpu` | 2.4 s |
| 5,000 macro-expanded statements, 35 KB preprocessed | `candidate_too_large` | 0.7 s |
| 64 KB goto maze, no macros (the slowest `cc1` input found) | `limit_cpu` | 14.6 s wall at load 16 |

**Worst case per check.** By the limits alone: 5 s for each of the two scan children, 2 s for `cc1 -E`, 10 s each for `cc1` and `as`, so about 32 s of CPU. In practice the scan children take well under a second even under Rosetta, `as` sees at most 16 MiB of assembly, and the goto maze above is the slowest input found, so the measured ceiling is about 12 s of CPU: 10 s in `cc1` plus about 2 s for everything else. Judging the compiled object is bounded by the walk budget and takes milliseconds.

**Throughput.** A validator checks 10 tasks per miner per tempo (8 short plus up to 2 long-horizon), and a tempo is 4,320 s. Run checks in a pool of worker processes, one per core and within the memory rule above, sized so 10 x N checks at the 12 s ceiling fit in a tempo: N = 30 needs 1 core (3,600 core-seconds), N = 256 needs 8 cores (30,720 core-seconds) and 12 GiB of RAM, even if every miner submits a worst-case source. Honest submissions take about 0.1 s each natively.

## Limits and open points

- The Containerfile (`toolchain/Containerfile`, `debian:trixie-slim` pinned by a multi-architecture digest) has not been built or run. Built on arm64 it would carry the arm64 dev toolchain and its `checker_version`, not the Season's. It uses the same pinned `.deb` files and the same bubblewrap sandbox, which needs `--security-opt seccomp=unconfined` under Docker's default profile.
- The CPU limits are counted in CPU seconds, so a submission sitting right at a limit could be rejected on a slow validator and accepted on a fast one. Since the scan only lexes, the one place this remains is the compiler's own 10 s limit. Example: an exact match plus an unused 115-byte line `static const char pad[1<<K] __attribute__((unused)) = {[0 ... (1<<K)-1] = 1};`. Under Rosetta, K = 21 matches in 13 s wall and K = 22 is `limit_cpu`; natively the cliff sits at a larger K. Near both the CPU and the address-space limit (K = 24), one validator can record `limit_cpu` and a faster one `limit_memory`: both score 0, but the records differ. Legitimate single functions compile in well under a second, about 1% of the CPU limit. Wall-clock timeouts are never verdicts.
- **A loaded host can still stop a check by the wall clock.** The preprocess stage allows 2 s of CPU in 10 s of wall clock, a 5x margin, and that margin was not enough on the parity run's runner. Measured with `toolchain/limitprobe.py` on the same class of runner (2 vCPUs, 7.7 GiB, CI run 47774791414), for the two preprocessor bombs at all four tiers:

  | Workers | Results | Wall per check | cpp on CPU | cpp waiting for a CPU | cpp neither |
  | ---: | --- | ---: | ---: | ---: | ---: |
  | 1 | 8 `limit_cpu` | 5.8 to 7.0 s | 2.6 to 2.7 s | under 0.1 s | 3.0 to 4.2 s |
  | 2 | 7 `limit_cpu`, 1 `host_wallclock` | 8.9 to 10.6 s | 2.3 to 2.4 s | 0.1 to 0.7 s | 5.5 to 7.5 s |
  | 4 | 8 `host_wallclock` | 10.3 to 12.5 s | 2.0 to 2.5 s | 2.2 to 6.7 s | 1.2 to 5.5 s |

  Two things add up. Four workers on two vCPUs leave each `cpp` waiting seconds for a CPU, which the worker rule above (`workers <= cores`) now forbids. And on this runner `cpp` also spends about as long sleeping or in uninterruptible waits as it runs, while it touches 0.8 to 0.93 GiB, even with one worker. That is not memory pressure: one page swapped out in total, at most 60 ms of memory pressure stall, and at least 6.3 GiB available throughout. The cause of the off-CPU time is not established. The leading hypothesis is I/O stall on the runner: at four workers the process sat in uninterruptible waits in 218 of 453 samples, and the runner's I/O pressure stall was 9.4 to 15 s against 0 to 60 ms of memory stall (dispatch run 47774791414). The native arm64 dev host shows none (0.0 s). A not-judged bomb costs the validator a retry and a reference check, which run on an idle pool, where the probe's one-worker row ends judged.
- A hostile source can still make each check spend up to about 12 s of CPU (the goto maze above) before a limit stops it. The limits bound the cost per submission; the worker pool above absorbs it, and how many submissions per hotkey a validator accepts is a question for the validator, not the checker.
- The task generator should build targets with `compile_target`, which refuses any target over 32 KiB preprocessed, so honest candidates always have 2x headroom under the 64 KiB cap.
- One test failure under load is unexplained. On the arm64 dev host, with two other jobs sharing the VM, `compile_source` once returned no object for a trivial source (`test_compare.py::test_different_sources_same_bytes[greet]`); the reject reason was not captured, and the test passed alone and in a full rerun. It did not recur in three full suites run at once (312 passed each). If a host fault caused it (a thread or process the host could not create), it is now reported as not judged and the test would raise `HostFault` instead.
- The scan child runs under rlimits, not under bubblewrap. It receives only disarmed text and opens no files, but it is not a namespace sandbox.
- `<stdio.h>` and other hosted headers are not pinned in Season 1. The task generator should use only the headers above, or put what a task needs into its context header.
