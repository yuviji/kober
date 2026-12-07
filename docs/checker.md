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
{"checker_version":"kober-checker/0.1.0+gcc-13.3.0-16-x86_64-linux-gnu+<manifest>+<code>","exact":true,"hotkey":"","m":1.0,"reject_reason":null,"task_id":""}
```

`<manifest>` and `<code>` are 12 hex digits each (see `checker_version` below); `kober toolchain info` prints the real string.

The exit code is 0 on an exact match and 1 otherwise, 2 if the target object or the toolchain is unusable, and 3 if this machine could not judge the candidate (see "Judged and not judged"). The JSON verdict goes to stdout and the one-line summary to stderr. Add `--header ctx.h` if the task ships a context header. The first run downloads the pinned compiler (about 37 MB, about 3 seconds).

Related helpers:

- `kober compile src.c --opt O2 -o out.o` compiles a source under the same rules.
- `kober disasm out.o --symbol clamp` shows the function as the checker sees it.
- `kober toolchain info` prints the toolchain id, the manifest hash and the full `checker_version`.

## What is pinned, and why

**Compiler.** GCC 13.3.0-16 from Debian 13 (trixie), x86-64, as twelve `.deb` files pinned by version and sha256 in `toolchain/packages.lock`: the GCC driver and `cc1`, binutils `as`, and their libraries (isl, mpc, mpfr, gmp, zlib, zstd, glibc). `toolchain/fetch.sh` (or `kober toolchain fetch`) downloads them from the Debian pool, or from snapshot.debian.org by content hash if the pool has moved on. Any file whose sha256 differs is refused. The files are unpacked into a private root, and the sha256 of `cc1`, the driver and `as` is checked again at unpack time and once more the first time each process uses the root, so a corrupted or edited root is refused. The host's own `/usr` is never used, so the host's apt state cannot change a verdict. `toolchain_id` is `gcc-13.3.0-16-x86_64-linux-gnu`.

**Headers.** `toolchain/include/` is a small, committed, freestanding set: `stddef.h stdint.h stdbool.h limits.h stdarg.h string.h stdlib.h ctype.h`, with types taken from GCC's predefined macros and library functions as prototypes only. The compiler runs with `-nostdinc -isystem /kober/include`, so these are the only headers that exist.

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
| `-Werror=date-time` | `__DATE__`, `__TIME__` and `__TIMESTAMP__`, even built by token pasting, are compile errors (reject `banned_macro:date_time`), so no verdict can depend on the validator's clock. GCC does not apply the warning inside a system header, and a linemarker (`# 1 "f.h" 3`) can declare the rest of a file one, so the raw scan bans linemarkers and `#line`. Behind both, the sandbox sets `SOURCE_DATE_EPOCH=0` and dates the work files to 0. |

The **manifest hash** is a sha256 over the toolchain id, `packages.lock`, every pinned header and the flag table. The **code hash** is a sha256 over the checker's own source (`kober/checker/*.py`) and the installed versions of `libclang`, `pyelftools`, `capstone` and `rapidfuzz`. Every verdict carries `checker_version = kober-checker/<version>+<toolchain_id>+<manifest[:12]>+<code[:12]>`. Two validators whose pins, checker code or dependency versions differ in any way get different strings, so their verdicts cannot be mistaken for each other's.

**Python dependencies** are pinned exactly in `pyproject.toml` and `uv.lock`: `libclang==18.1.1` (allow-list), `pyelftools==0.33` (ELF reader), `capstone==5.0.9` (instruction boundaries) and `rapidfuzz==3.14.7` (edit distance).

## The pipeline (proposal 4.2)

1. **Text rules.** Valid UTF-8, at most 64 KiB, no NUL, no trigraphs (also none formed by joining line splices), no splice left over after joining splices once, no `_Pragma`.
2. **Raw token scan (libclang, in a child process).** `#include` must name a pinned header or `"context.h"`. Banned directives (`#pragma`, `#include_next`, `#embed`, `#ident`, `#line`, GCC linemarkers, and so on), banned identifiers (`asm`, `__asm__`, `__has_include`, ...), builtins outside the allow-list and `[[` attributes are rejected. libclang never sees a live directive: line splices are joined first (otherwise `%\` newline `:pragma` would become a directive again after the replacement), then every `#` and `%:` becomes `@`, and trigraphs are off. Clang then defines no macros, opens no files and executes no pragmas. On top of that, both libclang scans run in a fresh child (`python -I kober/checker/tokenscan.py`, which imports nothing from the package) that sets its own limits before reading the source: 2 s CPU, 1 GiB address space, 8 MiB stack, with a 10 s wall clock. If the child crashes or hits an rlimit, the verdict is the reject `scan_error`; if it runs out of wall clock or is killed from outside, the check is not judged. Either way the validator carries on.
3. **Preprocess in the sandbox.** `gcc -E -P -MD` with the task's flags, under its own limits: 2 s CPU (legitimate preprocessing takes milliseconds) and an output cap at 64 KiB, so a macro bomb is stopped the moment its expansion passes the cap. GCC's dependency list must name only the source, the context header and pinned headers.
4. **Preprocessed token scan (libclang, in a child process).** At most 64 KiB (all eight pinned headers preprocess to 3.5 KB). Every macro has been expanded here, so token pasting cannot hide `__asm__`, and `_Pragma` has become a visible `#pragma` line. Attributes are checked here: only `unused`, `aligned`, `packed` and `noinline` are allowed.
5. **Compile in the sandbox.** The flags above. The sandbox is bubblewrap with every namespace unshared (no network), all capabilities dropped and an empty environment apart from `PATH`, `LC_ALL=C` and `SOURCE_DATE_EPOCH=0`. The pinned root is mounted read-only as `/usr` and the headers read-only, the work dir is a fresh tmpfs directory, and there is no host `/etc`, `/home` or `/proc`. Limits: 10 s CPU per process (driver, `cc1`, `as`), 1 GiB address space, 16 MiB output file size, 8 MiB stack, 64 open files, and a 60 s wall clock. Nothing produced is ever executed.
6. **Extract and compare (pyelftools, Capstone).** The symbol must be a `STT_FUNC` in an executable `.text*` section. A candidate function over 64 KiB of code (or the target's size, if larger), or with more than 8 times the target's instructions, is the reject `candidate_too_large` (decided from its size before it is disassembled where possible). So is a candidate whose walk over the TU-local functions and data it reaches passes 8 times what the target's walk took, in bytes, relocations or nodes (floors 4 KiB, 64, 16). The budget is checked before each node is read, and it counts, it does not time, so every validator stops at the same point. A `.bss` object is never allocated: it is identified by its size and alignment and counts against the budget at its declared size, so neither the time nor the memory a verdict needs depends on it. It matches when the bytes (relocation sites masked), the binding, the alignment (its section's `sh_addralign`) and the normalized relocation list are all identical. Relocations into read-only data are compared by the content of the object they point at, not by label: GCC's `.LC0` and `.rodata.CSWTCH.5` names and the order of strings inside a merged section do not matter, but one changed byte in a string does. TU-local `static` objects are numbered by first use, so consistent renaming still matches and merging two variables does not. TU-local functions and objects the target references are compared by content however long the chain of references is: each is hashed once, and a reference into a cycle (mutual recursion) names which function it points at. `kober/checker/README.md` has the full normalization table.
7. **Fuzzy score.** `m = 1 - edit_distance / max(len_target, len_candidate)` over instruction tokens, as decomp.me and objdiff show. `m` is exactly 1.0 only for an exact match. Near misses earn credit only from `m = 0.9` (proposal 4.4), and the edit distance is at least the length gap, so when the instruction counts differ by more than 10% of the longer one, the checker skips the edit distance and reports `m = 1 - |len_target - len_candidate| / max(len_target, len_candidate)`. That is an upper bound on the true score, always below 0.9, and identical on every validator. It is fine for payment, but it is not a score: reports (the floor and attacker numbers, the judge page) must aggregate the task score `s`, or the share of tasks with `m >= 0.9`, never the raw mean of `m`, and should show out-of-band values as "below 0.9".
8. **Verdict.** `(task_id, hotkey, exact, m, reject_reason, checker_version)` as canonical JSON, or a `not_judged` result (below).

## Judged and not judged

A verdict has to be a fact about the candidate, never about the validator's machine, or two honest validators disagree. So `check()` returns one of two kinds of result, and `Verdict.judged` says which:

- **Judged.** Every reject, near miss and match. That includes the rlimit-based limits (`limit_cpu`, `limit_memory`, `limit_output`, `preprocessed_too_large`), compiler and scan-child crashes (`limit_killed`, `scan_error`) and `checker_error:<Name>` for an unexpected exception in the checker's own code: each is decided by the input and the pinned binaries and code, so every validator with the same `checker_version` reproduces it. A deterministic checker bug stays a scored reject on purpose. The batch score is a weighted mean (proposal 4.4), so if a miner could turn a task it cannot solve into an unscored one, it would gain by dodging.
- **Not judged** (`"status":"not_judged"` in the JSON, which a judged record never carries). The host stopped the check: a wall clock ran out (`host_wallclock`; every wall clock is well above the CPU limits it waits on, and a source cannot make GCC or libclang block), a process was SIGKILLed from outside (`host_killed`), the scan child's Python ran out of memory (`host_memory`), a fork or tmpfs write failed (`host_os_error`), or the validator process raised `MemoryError`, `OSError` or `RecursionError` (`checker_error:<Name>`). It is never scored or published as a record. The validator retries it once on an idle worker. If it still is not judged, the validator leaves that miner's whole batch unscored for the tempo, not just the one task, so nobody gains by causing it.

`kober/checker/README.md` has the full list.

## What a match does not cover

A match proves the function's own bytes, relocations, binding and alignment, and the content of the TU-local code and read-only data it reaches. It deliberately does not cover:

- **Writable or external globals, beyond their name.** A relocation to a global symbol is compared by symbol name and addend (proposal 4.1 item 3), because the linker resolves it by name. So `int t[4] = {1,2,3,4};` matches `int t[4] = {9,9,9,9};` and `extern int t[4];`. A global's contents belong to the TU that defines it, not to the function. Defined read-only globals are the exception: they also carry a content hash, because their values are constants the function relies on. TU-local (`static`) writable data has no meaningful name, so it is compared by content.
- **Other functions in the candidate's file.** Extra functions, variables and types that the target never references are ignored.
- **What the code does at run time.** Equal bytes mean equal behaviour, but the checker never runs anything, so it says nothing about a non-matching candidate's behaviour.

Function alignment *is* covered: `__attribute__((aligned(64)))` on the function changes its section's `sh_addralign`, which changes where a linker places it, so it is a mismatch (m = 0.999999). `aligned` stays on the attribute allow-list because it is legitimate, and codegen-relevant, on types and variables.

## Measured

On the build box (8 cores, Debian 13, shared with other jobs at a load average of 5 to 16), one `check()` of a 9-line CRC loop at `-O2` that matches its target takes a median of 125 ms (minimum 114 ms, 15 runs, after one warm-up). That covers the text rules, the raw scan child, a sandboxed preprocess, the preprocessed scan child, a sandboxed compile, the extraction and the comparison; each scan child costs about 30 ms.

**Hostile sources**, measured in the same session (whole `check()` unless noted):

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

**Worst case per check.** By the limits alone: 2 s for each of the two scan children, 2 s for `cc1 -E`, 10 s each for `cc1` and `as`, so about 26 s of CPU. In practice `as` sees at most 16 MiB of assembly and the goto maze above is the slowest input found, so the measured ceiling is about 12 s of CPU: 10 s in `cc1` plus about 2 s for everything else. Judging the compiled object is bounded by the walk budget and takes milliseconds.

**Throughput.** A validator checks 10 tasks per miner per tempo (8 short plus up to 2 long-horizon), and a tempo is 4,320 s. Run checks in a pool of worker processes, one per core, sized so 10 x N checks at the 12 s ceiling fit in a tempo: N = 30 needs 1 core (3,600 core-seconds), N = 256 needs 8 cores (30,720 core-seconds) even if every miner submits a worst-case source. Honest submissions take about 0.1 s each.

`uv run pytest` runs the full suite (175 tests) in about 80 s on the same box.

## Limits and open points

- The Containerfile (`toolchain/Containerfile`, `debian:trixie-slim` pinned by digest) has not been built or run: the build box has no container runtime. It uses the same pinned `.deb` files and the same bubblewrap sandbox, which needs `--security-opt seccomp=unconfined` under Docker's default profile.
- The CPU limits are counted in CPU seconds, so a submission sitting right at a limit could be rejected on a slow validator and accepted on a fast one. Legitimate single functions compile in well under a second, about 1% of the CPU limit. Wall-clock timeouts are never verdicts.
- A hostile source can still make each check spend up to about 12 s of CPU (the goto maze above) before a limit stops it. The limits bound the cost per submission; the worker pool above absorbs it, and how many submissions per hotkey a validator accepts is a question for the validator, not the checker.
- The task generator should build targets with `compile_target`, which refuses any target over 32 KiB preprocessed, so honest candidates always have 2x headroom under the 64 KiB cap.
- The scan child runs under rlimits, not under bubblewrap. It receives only disarmed text and opens no files, but it is not a namespace sandbox.
- `<stdio.h>` and other hosted headers are not pinned in Season 1. The task generator should use only the headers above, or put what a task needs into its context header.
