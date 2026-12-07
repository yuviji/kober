# The Kober checker

The checker is the product. Anyone with the repo can reproduce any verdict, byte for byte. It never runs miner code: it compiles a candidate in a sandbox and compares bytes.

## Verify a match yourself

```sh
uv run kober verify target.o candidate.c --symbol clamp --opt O2
```

```
MATCH     clamp  -O2  identical bytes, relocations and rodata
{"checker_version":"kober-checker/0.1.0+gcc-13.3.0-16-x86_64-linux-gnu+f34abc68c3ee","exact":true,"hotkey":"","m":1.0,"reject_reason":null,"task_id":""}
```

The exit code is 0 on an exact match and 1 otherwise (2 if the target object is unusable). The JSON verdict goes to stdout and the one-line summary to stderr. Add `--header ctx.h` if the task ships a context header. The first run downloads the pinned compiler (about 37 MB, about 3 seconds).

Related helpers:

- `kober compile src.c --opt O2 -o out.o` compiles a source under the same rules.
- `kober disasm out.o --symbol clamp` shows the function as the checker sees it.
- `kober toolchain info` prints the toolchain id and manifest hash.

## What is pinned, and why

**Compiler.** GCC 13.3.0-16 from Debian 13 (trixie), x86-64, as twelve `.deb` files pinned by version and sha256 in `toolchain/packages.lock`: the GCC driver and `cc1`, binutils `as`, and their libraries (isl, mpc, mpfr, gmp, zlib, zstd, glibc). `toolchain/fetch.sh` (or `kober toolchain fetch`) downloads them from the Debian pool, or from snapshot.debian.org by content hash if the pool has moved on. Any file whose sha256 differs is refused. The files are unpacked into a private root, and the sha256 of `cc1`, the driver and `as` is checked again. The host's own `/usr` is never used, so the host's apt state cannot change a verdict. `toolchain_id` is `gcc-13.3.0-16-x86_64-linux-gnu`.

**Headers.** `toolchain/include/` is a small, committed, freestanding set: `stddef.h stdint.h stdbool.h limits.h stdarg.h string.h stdlib.h ctype.h`, with types taken from GCC's predefined macros and library functions as prototypes only. The compiler runs with `-nostdinc -isystem /kober/include`, so these are the only headers that exist.

**Flags.** Each task uses one tier (`-O0`, `-O1`, `-O2`, `-Os`) plus these fixed flags (`kober/checker/flags.py`):

| Flag | Why |
| --- | --- |
| `-c -std=c11` | One relocatable object, one language version. |
| `-nostdinc -isystem /kober/include` | Only the pinned headers exist. |
| `-march=x86-64 -mtune=generic` | Spelled out rather than taken from the distro spec file. |
| `-fno-pic -fno-pie` | Debian's GCC defaults to PIE. Non-PIC code gives plain absolute and PC32 relocations, the shape of a classic linked executable. |
| `-ffunction-sections -fdata-sections` | Each function and each data object gets its own section, so a symbol's bytes are its whole section and each referenced object can be found exactly. |
| `-fno-reorder-blocks-and-partition` | At `-O2` GCC would split cold paths into `fn.cold` in `.text.unlikely`, outside the compared bytes. This keeps one contiguous body. |
| `-fmerge-constants` | String literals and FP constants go into mergeable sections at every tier (by default only from `-O1`), so they can be compared one by one even at `-O0`. |
| `-fno-stack-protector -fno-stack-clash-protection -fcf-protection=none` | Hardening some distros switch on by default; off and explicit. |
| `-fno-asynchronous-unwind-tables -fno-unwind-tables -g0 -fno-ident` | No `.eh_frame`, no debug info, no `.comment`: nothing in the object depends on paths or versions. |

The **manifest hash** is a sha256 over the toolchain id, `packages.lock`, every pinned header and the flag table. A prefix of it is part of `checker_version` in every verdict, so a verdict made under different pins cannot be confused with one made under Season 1's.

**Python dependencies** are pinned exactly in `pyproject.toml` and `uv.lock`: `libclang==18.1.1` (allow-list), `pyelftools==0.33` (ELF reader), `capstone==5.0.9` (instruction boundaries) and `rapidfuzz==3.14.7` (edit distance).

## The pipeline (proposal 4.2)

1. **Text rules.** Size at most 64 KiB, no NUL, no trigraphs, no `_Pragma`.
2. **Raw token scan (libclang).** `#include` must name a pinned header or `"context.h"`. Banned directives (`#pragma`, `#include_next`, `#embed`, `#ident`, and so on), banned identifiers (`asm`, `__asm__`, `__has_include`, ...), builtins outside the allow-list and `[[` attributes are rejected. libclang runs in the validator process, so before parsing every `#` and `%:` is replaced by `@`. Clang then defines no macros, opens no files and executes no pragmas, and the parse is linear in the input size.
3. **Preprocess in the sandbox.** `gcc -E -P -MD` with the task's flags. GCC's dependency list must name only the source, the context header and pinned headers.
4. **Preprocessed token scan (libclang).** Every macro has been expanded here, so token pasting cannot hide `__asm__`, and `_Pragma` has become a visible `#pragma` line. Attributes are checked here: only `unused`, `aligned`, `packed` and `noinline` are allowed.
5. **Compile in the sandbox.** The flags above. The sandbox is bubblewrap with every namespace unshared (no network), all capabilities dropped and an empty environment. The pinned root is mounted read-only as `/usr` and the headers read-only, the work dir is a fresh tmpfs directory, and there is no host `/etc`, `/home` or `/proc`. Limits: 10 s CPU, 20 s wall clock, 1 GiB address space, 16 MiB output file size, 64 open files. Nothing produced is ever executed.
6. **Extract and compare (pyelftools, Capstone).** The symbol must be a `STT_FUNC` in an executable `.text*` section. It matches when the bytes (relocation sites masked), the binding and the normalized relocation list are all identical. Relocations into read-only data are compared by the content of the object they point at, not by label: GCC's `.LC0` and `.rodata.CSWTCH.5` names and the order of strings inside a merged section do not matter, but one changed byte in a string does. TU-local `static` objects are numbered by first use, so consistent renaming still matches and merging two variables does not. `kober/checker/README.md` has the full normalization table.
7. **Fuzzy score.** `m = 1 - edit_distance / max(len_target, len_candidate)` over instruction tokens, as decomp.me and objdiff show. `m` is exactly 1.0 only for an exact match.
8. **Verdict.** `(task_id, hotkey, exact, m, reject_reason, checker_version)` as canonical JSON.

## Measured

On the build box (8 cores, Debian 13, shared with other jobs), `uv run pytest tests/checker` runs 56 tests in about 14 s. The median single-function check (compile a 9-line CRC loop at `-O2`, extract and compare) is 65 ms over 9 runs, with a minimum of 59 ms. That covers the raw scan, a sandboxed preprocess, the preprocessed scan, a sandboxed compile and the comparison. Compile bombs come back as rejects within the limits: an exponential macro hits `limit_output` in about 3 s, a 256 MiB array `limit_output` in under 0.2 s, a 400,000-element initializer `preprocessed_too_large` in about 0.2 s, and a 4,000-statement function under a 2 s CPU limit `limit_cpu`.

## Limits and open points

- The Containerfile (`toolchain/Containerfile`, `debian:trixie-slim` pinned by digest) has not been built or run: the build box has no container runtime. It uses the same pinned `.deb` files and the same bubblewrap sandbox, which needs `--security-opt seccomp=unconfined` under Docker's default profile.
- Resource limits are wall-clock and CPU based, so a submission sitting right at a limit could be rejected on a slow validator and accepted on a fast one. Legitimate single functions compile in well under a second, about 1% of the CPU limit.
- TU-local functions called by the target are compared by a hash of their code. Global symbols are compared by name only, except that defined globals in read-only data also carry a content hash.
- `<stdio.h>` and other hosted headers are not pinned in Season 1. The task generator should use only the headers above, or put what a task needs into its context header.
