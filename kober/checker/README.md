# kober.checker

The checker compiles a candidate C source with the pinned toolchain and compares one function, byte for byte, against a target object. The validator, the reference miner, the task generator and the web app all call it through the API below. Treat these signatures as stable.

```python
from kober.checker import compile_source, compile_flags, extract, check, similarity
```

## `compile_flags(tier) -> list[str]`

The Season 1 compiler arguments for a tier (`-c`, the tier flag and the fixed flags). `docs/checker.md` lists them with the reason for each. Anything that compiles targets outside `compile_source` must use exactly these.

## `compile_source(source, flags_tier, context_header=None) -> CompileResult`

Runs the allow-list, then compiles in the sandbox. `flags_tier` is `"O0"`, `"O1"`, `"O2"` or `"Os"` (a leading `-` is fine).

- `CompileResult.obj: bytes | None`: the ELF relocatable object.
- `CompileResult.reject_reason: str | None`: a stable code (see below).
- `CompileResult.stderr: str`: compiler output, for humans only. Never put it in a verdict.
- `CompileResult.ok`: `obj is not None`.

The candidate may `#include "context.h"` (the `context_header` text) and the pinned headers in `toolchain/include/`: `<stddef.h> <stdint.h> <stdbool.h> <limits.h> <stdarg.h> <string.h> <stdlib.h> <ctype.h>`. Nothing else.

Pass `limits=Limits(...)` to override the compile-stage limits (defaults: 10 s CPU per process, 60 s wall clock, 1 GiB address space, 16 MiB output, 8 MiB stack) and `preprocess_limits=` for the preprocess stage (2 s CPU, 10 s wall clock, output capped at the 64 KiB preprocessed limit).

- `CompileResult.preprocessed_bytes: int`: the size of GCC's `-E -P` output, when preprocessing succeeded.

Raises `HostFault` (with `.reason`) when the host, not the source, stopped the run: see "Judged and not judged" below.

## `compile_target(source, flags_tier, context_header=None) -> CompileResult`

`compile_source` for task targets. The task generator should build every target through it: a target that preprocesses to more than 32 KiB (`MAX_TARGET_PREPROCESSED_BYTES`) comes back as `target_too_large`, so an honest candidate always has 2x headroom under the 64 KiB candidate cap.

## `extract(obj_bytes, symbol, max_code_bytes=None, budget=None) -> FunctionImage`

Reads one function from an object. Raises `ExtractError` (with `.code`: `symbol_missing`, `symbol_not_function`, `symbol_not_in_text`, `symbol_ambiguous`, `not_x86_64_relocatable`, `bad_elf`, `no_symtab`, `function_too_large` when the function is longer than `max_code_bytes`, and `walk_too_large` when the walk would pass `budget`).

`Budget(max_bytes, max_relocs, max_nodes)` caps the walk over the function and every TU-local function and object it reaches. It is checked before a node's bytes are read and before its relocations are normalized, and every limit is a count, so every validator stops at the same point. `judge()` uses `Budget.relative_to(target.walk)`: 8 times what the target's own extraction walked, with floors of 4 KiB, 64 relocations and 16 nodes.

- `code: bytes`: the function's bytes with relocation sites zeroed.
- `relocs: tuple[Reloc, ...]`: `Reloc(offset, type, target, addend)`. `offset` is relative to the function start.
- `instructions: tuple[(offset, size), ...]`: instruction boundaries (Capstone).
- `binding`: `STB_GLOBAL`, `STB_LOCAL` or `STB_WEAK`.
- `align`: the `sh_addralign` of the function's section, which is the function's alignment under `-ffunction-sections`.
- `data: dict[str, bytes]`: the referenced read-only objects, keyed by content hash. Use it for display only.
- `walk: WalkSize(bytes, relocs, nodes)`: what the extraction walked. A `.bss` object counts at its declared size.
- `same_as(other)`: the exact-match test.

How `Reloc.target` is normalized:

| Target | `target` | `addend` |
| --- | --- | --- |
| global or undefined symbol | `sym:<name>` (plus `#<content hash>` for a defined global in read-only data) | raw addend |
| string literal, constant table, jump table, FP constant | `ro:<content hash>` | offset inside the object |
| TU-local writable object | `rw#<n>:<content hash>`, numbered by first use; a `.bss` object hashes its size and its section's alignment, and its zero bytes are never allocated | offset inside the object |
| TU-local function | `fn#<n>:<code hash>`, numbered by first use | offset inside the function |
| inside the function itself | `self` | offset from the function start |

For PC-relative relocations the addend is corrected by the distance to the end of the instruction, so a reference resolves to the byte it actually points at. Content hashes include the object's own relocations, normalized the same way, so a jump table whose entries point back into the function is compared entry by entry. There is no depth limit: each object or function is hashed once, and a reference to one that is still being hashed (a cycle) is spelled by its walk-order name (`fn#1`, `ro#0`), so a back edge to a different function is a different token.

## `similarity(a, b) -> float`

`m = 1 - edit_distance / max(len_a, len_b)` over instruction tokens. A token is the instruction's bytes (relocation sites zeroed) plus its normalized relocations. Branch displacements stay as encoded, so inserting one instruction only changes the branches that jump across it.

When the instruction counts differ by more than 10% of the longer one, m is below 0.9 whatever the edit distance, and near misses earn nothing there (credit is 0 at m = 0.9 and positive only above it). The edit distance is then skipped and `m = 1 - |len_a - len_b| / max(len_a, len_b)` is returned: an upper bound on the true m, below 0.9, deterministic. Because of that, never average raw `m` in a report: an unrelated function 85% of the target's length reports 0.85. Report the task score `s` (near-miss credit, zero up to and including 0.9) or the share of tasks with `m > 0.9`, and show out-of-band values as "below 0.9".

## `check(target_obj, symbol, source, flags_tier, context_header=None, task_id="", hotkey="") -> Verdict`

The whole proposal 4.2 pipeline. Raises `ExtractError` when the *target* is unusable, `ValueError` for an unknown tier and `ToolchainError` when this validator cannot compile at all (no bubblewrap or `prlimit`, a broken toolchain root, a scan child that cannot start, or an x86-64 process running under Rosetta or qemu, which `checker_version()` also refuses). Everything else comes back as a `Verdict`, judged or not judged (below). It is safe to call from several threads at once. The target's extraction is cached per (sha256 of the object, symbol), up to 256 entries.

`judge(target_image, candidate_obj, symbol) -> (exact, m, reject_reason)` in `kober.checker.compare` is the comparison step alone, for callers that already hold a compiled candidate.

`Verdict(task_id, hotkey, exact, m, reject_reason, checker_version, status="judged")`. `Verdict.to_json()` is canonical: sorted keys, no whitespace, `m` rounded to 6 places, and `m == 1.0` exactly when `exact`. Two validators given the same inputs produce byte-identical JSON. A judged verdict serializes as the six-field record; `"status":"not_judged"` appears only on a not-judged result, so one can never pass for a record. `Verdict.from_json()` reads both back.

## Judged and not judged

A verdict must be a fact about the candidate (and the checker version), never about the machine that produced it, or two honest validators disagree. `Verdict.judged` says which kind of result you hold.

**Judged** (`status == "judged"`): score it, publish it. This covers every reject code in the table below, including:

- the sandbox limits that are rlimits (`limit_cpu`, `limit_memory`, `limit_output`, `preprocessed_too_large` from the preprocess output cap) and GCC crashes (`limit_killed` for a signal other than SIGKILL). The point where an rlimit stops a process depends only on the input and the pinned binaries. CPU seconds still vary with the CPU's speed; legitimate functions use about 1% of the limits. These codes come from bubblewrap's exit status and from whole stderr lines only the driver or `cc1` print (`x86_64-linux-gnu-gcc-13: internal compiler error: CPU time limit exceeded signal terminated program cc1`, `virtual memory exhausted: Cannot allocate memory`), never from a phrase anywhere on stderr, so `#error out of memory` is a `preprocess_error`.
- `scan_error`: the libclang scan child hit its CPU rlimit, raised a Python exception or replied with nonsense.
- `checker_error:<Name>` for any exception other than those below, raised while judging the candidate. Such an exception is a deterministic property of the candidate and the checker code, so every validator with the same `checker_version` reproduces it. It stays a scored reject because the batch score is a weighted mean (proposal 4.4): if a miner could turn a task it cannot solve into an unscored one, it could raise its mean by dodging. It is logged with a traceback on the `kober.checker.compare` logger so it can be fixed in the next checker version.

**Not judged** (`status == "not_judged"`, `exact=False`, `m=0.0`): the host stopped the check. It is decided from exit statuses (bubblewrap's, the scan child's) and whole lines only the driver, `cc1`, `as` or the sandbox tools print (a SIGKILLed `cc1` or `as`, a tool the driver could not start, a full tmpfs), never from text a candidate can print. Never publish it as a record. A validator retries it once; if it is still not judged, it checks the task's own reference source with the same checker. If the reference is judged normally, the fault follows the submission and the task scores 0, recorded as judged with the host reason. Only if the reference fails too is the task left out of the batch, at most once per miner per round, and within a per-miner settle budget of check time. `docs/checker.md` ("Judged and not judged") gives the reasoning and the RAM sizing rule for the worker pool. `reject_reason` is one of:

| Reason | Cause |
| --- | --- |
| `host_wallclock` | a compiler stage or a scan child ran out of wall clock. The wall clocks (60 s compile, 10 s preprocess, 30 s per scan) are well above the CPU limits of the processes they wait for, so a source that only burns CPU reaches them only on an overloaded host (`docs/checker.md`, "Limits and open points"). |
| `host_killed` | bubblewrap, the driver, `cc1`, `as` or a scan child was SIGKILLed from outside (the kernel OOM killer). No sandbox limit sends SIGKILL first. |
| `host_scan_crash` | the scan child died of SIGABRT, SIGSEGV or SIGBUS. The scan only lexes and no known input comes near its limits; the crash seen in practice was libclang aborting when the host could not start a thread (the child now runs with `LIBCLANG_NOTHREADS=1`). A submission that really crashes it still scores 0 through the reference check. |
| `host_memory` | the scan child exited with status 75: its Python allocator failed. The scan only lexes a 64 KiB input and stays far below its 1 GiB limit, so this is the host. |
| `host_os_error` | a fork or a tmpfs write failed in the sandbox runner, `prlimit` could not set an rlimit or bubblewrap could not set up the sandbox (`prlimit: ...` or `bwrap: ...` and exit status 1), bubblewrap itself died of a signal other than SIGKILL, the driver could not start `cc1` or `as` (`x86_64-linux-gnu-gcc-13: fatal error: cannot execute '...': vfork: ...`), or `cpp`, `cc1` or `as` reported `No space left on device` (no source can cause that: the output rlimit stops a tool with SIGXFSZ first). |
| `checker_error:MemoryError`, `checker_error:OSError`, `checker_error:RecursionError` | raised in the validator process itself; they depend on its free memory, file descriptors, disk and recursion limit. |

`checker_version` looks like `kober-checker/0.1.0+py3.13+gcc-13.3.0-16-x86_64-linux-gnu+<manifest[:12]>+<code[:12]>`, where `py3.13` is the Python minor version running the checker. The manifest hash covers the package pins, the pinned headers and the flags. The code hash covers the checker's own `*.py` files and the installed versions of libclang, pyelftools, capstone and rapidfuzz.

## Reject codes

| Code | Meaning |
| --- | --- |
| `source_not_utf8`, `context_header_not_utf8` | not valid UTF-8 (for example a lone surrogate) |
| `source_too_large`, `context_header_too_large` | over 64 KiB |
| `source_has_nul`, `context_header_has_nul` | NUL byte in the text |
| `banned_token:<t>` | `asm`, `__asm`, `__asm__`, `_Pragma`, `__has_include`, `__declspec`, `__seg_fs`, `__seg_gs`, `[[`, `trigraph` (also one formed by joining a line splice), `nested_line_splice` (a splice still left after joining splices once) |
| `banned_macro:date_time` | `__DATE__`, `__TIME__` or `__TIMESTAMP__`, also built by token pasting (`-Werror=date-time`; linemarkers, the one way to silence it without a pragma, are banned) |
| `banned_define:<name>` | `#define` or `#undef` of a reserved name (`__x`, `_X`), for example `__SIZE_TYPE__`, which the pinned headers expand where GCC's warnings are silent |
| `banned_directive:<d>` | `#pragma` (also as `%:pragma` or from `_Pragma` after expansion), `#include_next`, `#import`, `#embed`, `#ident`, `#sccs`, `#assert`, `#unassert`, `#line` (`line`) and GCC linemarkers such as `# 1 "f.h" 3` (`linemarker`), which could switch on system-header mode and silence `-Werror=date-time` |
| `banned_include:<spelling>` | anything except `"context.h"` (when a header is given) and the pinned headers; `banned_include:computed` for `#include MACRO` |
| `banned_attribute:<name>` | any attribute except `unused`, `aligned`, `packed`, `noinline` |
| `banned_builtin:<name>` | a `__builtin_*` outside the allow-list in `allowlist.py` |
| `preprocessed_too_large` | macro expansion over 64 KiB (cpp is stopped at the cap) |
| `scan_error` | the libclang scan child hit its CPU rlimit, raised a Python exception, or replied with nonsense (a crash is `host_scan_crash`, not judged) |
| `preprocess_error`, `compile_error` | the compiler rejected it |
| `limit_cpu`, `limit_memory`, `limit_output`, `limit_killed` | an rlimit stopped the compiler, or it crashed |
| `symbol_missing`, `symbol_not_function`, `symbol_not_in_text`, `symbol_ambiguous` | the candidate object does not define the symbol as a `.text` function |
| `candidate_too_large` | the candidate function is over 64 KiB of code (or the target's size, if larger) or has more than 8 times the target's instructions, or the walk over the functions and data it reaches passes 8 times the target's (bytes, relocations or nodes) |
| `checker_error:<ExceptionName>` | an unexpected exception while checking the candidate (a checker bug; logged) |
| `target_too_large` | `compile_target` only: the target preprocesses to more than 32 KiB |

Text echoed from the candidate (an include spelling, a builtin or attribute name) is cut to 64 characters: the first 40, `~`, and 12 hex digits of its sha256.

## Toolchain

`kober toolchain fetch` downloads and verifies the pinned compiler on first use (also done automatically; set `KOBER_NO_FETCH=1` to forbid it). `KOBER_TOOLCHAIN=<dir>` relocates it. It takes the package set for the host's architecture: amd64 is the Season toolchain (`SEASON_TOOLCHAIN_ID`), arm64 a development cross compiler with its own `TOOLCHAIN_ID` and so its own `checker_version`. See `docs/checker.md` and `docs/toolchain-parity.md`.
