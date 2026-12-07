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

Pass `limits=Limits(...)` to override the sandbox limits (defaults: 10 s CPU, 20 s wall clock, 1 GiB address space, 16 MiB output).

## `extract(obj_bytes, symbol, max_code_bytes=None) -> FunctionImage`

Reads one function from an object. Raises `ExtractError` (with `.code`: `symbol_missing`, `symbol_not_function`, `symbol_not_in_text`, `symbol_ambiguous`, `not_x86_64_relocatable`, `bad_elf`, `no_symtab`, and `function_too_large` when the function is longer than `max_code_bytes`).

- `code: bytes`: the function's bytes with relocation sites zeroed.
- `relocs: tuple[Reloc, ...]`: `Reloc(offset, type, target, addend)`. `offset` is relative to the function start.
- `instructions: tuple[(offset, size), ...]`: instruction boundaries (Capstone).
- `binding`: `STB_GLOBAL`, `STB_LOCAL` or `STB_WEAK`.
- `align`: the `sh_addralign` of the function's section, which is the function's alignment under `-ffunction-sections`.
- `data: dict[str, bytes]`: the referenced read-only objects, keyed by content hash. Use it for display only.
- `same_as(other)`: the exact-match test.

How `Reloc.target` is normalized:

| Target | `target` | `addend` |
| --- | --- | --- |
| global or undefined symbol | `sym:<name>` (plus `#<content hash>` for a defined global in read-only data) | raw addend |
| string literal, constant table, jump table, FP constant | `ro:<content hash>` | offset inside the object |
| TU-local writable object | `rw#<n>:<content hash>`, numbered by first use | offset inside the object |
| TU-local function | `fn#<n>:<code hash>`, numbered by first use | offset inside the function |
| inside the function itself | `self` | offset from the function start |

For PC-relative relocations the addend is corrected by the distance to the end of the instruction, so a reference resolves to the byte it actually points at. Content hashes include the object's own relocations, normalized the same way, so a jump table whose entries point back into the function is compared entry by entry. There is no depth limit: each object or function is hashed once, and a reference to one that is still being hashed (a cycle) is spelled by its walk-order name (`fn#1`, `ro#0`), so a back edge to a different function is a different token.

## `similarity(a, b) -> float`

`m = 1 - edit_distance / max(len_a, len_b)` over instruction tokens. A token is the instruction's bytes (relocation sites zeroed) plus its normalized relocations. Branch displacements stay as encoded, so inserting one instruction only changes the branches that jump across it.

When the instruction counts differ by more than 10% of the longer one, m is below 0.9 whatever the edit distance, and near misses earn nothing there. The edit distance is then skipped and `m = 1 - |len_a - len_b| / max(len_a, len_b)` is returned: an upper bound on the true m, below 0.9, deterministic.

## `check(target_obj, symbol, source, flags_tier, context_header=None, task_id="", hotkey="") -> Verdict`

The whole proposal 4.2 pipeline. Raises `ExtractError` when the *target* is unusable, `ValueError` for an unknown tier and `ToolchainError` when this validator cannot compile at all (no bubblewrap, a broken toolchain root, a scan child that cannot start). Every problem with the candidate comes back as a verdict, including unexpected exceptions, which become `checker_error:<ExceptionName>` and are logged with a traceback on the `kober.checker.compare` logger.

`judge(target_image, candidate_obj, symbol) -> (exact, m, reject_reason)` in `kober.checker.compare` is the comparison step alone, for callers that already hold a compiled candidate.

`Verdict(task_id, hotkey, exact, m, reject_reason, checker_version)`. `Verdict.to_json()` is canonical: sorted keys, no whitespace, `m` rounded to 6 places, and `m == 1.0` exactly when `exact`. Two validators given the same inputs produce byte-identical JSON. `Verdict.from_json()` reads it back.

`checker_version` looks like `kober-checker/0.1.0+gcc-13.3.0-16-x86_64-linux-gnu+<manifest[:12]>+<code[:12]>`. The manifest hash covers the package pins, the pinned headers and the flags. The code hash covers the checker's own `*.py` files and the installed versions of libclang, pyelftools, capstone and rapidfuzz.

## Reject codes

| Code | Meaning |
| --- | --- |
| `source_not_utf8`, `context_header_not_utf8` | not valid UTF-8 (for example a lone surrogate) |
| `source_too_large`, `context_header_too_large` | over 64 KiB |
| `source_has_nul`, `context_header_has_nul` | NUL byte in the text |
| `banned_token:<t>` | `asm`, `__asm`, `__asm__`, `_Pragma`, `__has_include`, `__declspec`, `__seg_fs`, `__seg_gs`, `[[`, `trigraph` (also one formed by joining a line splice), `nested_line_splice` (a splice still left after joining splices once) |
| `banned_macro:date_time` | `__DATE__`, `__TIME__` or `__TIMESTAMP__`, however spelled (`-Werror=date-time`) |
| `banned_directive:<d>` | `#pragma` (also as `%:pragma` or from `_Pragma` after expansion), `#include_next`, `#import`, `#embed`, `#ident`, `#sccs`, `#assert`, `#unassert` |
| `banned_include:<spelling>` | anything except `"context.h"` (when a header is given) and the pinned headers; `banned_include:computed` for `#include MACRO` |
| `banned_attribute:<name>` | any attribute except `unused`, `aligned`, `packed`, `noinline` |
| `banned_builtin:<name>` | a `__builtin_*` outside the allow-list in `allowlist.py` |
| `preprocessed_too_large` | macro expansion over 256 KiB |
| `scan_error` | the libclang scan child crashed, hung or hit its limits |
| `preprocess_error`, `compile_error` | the compiler rejected it |
| `limit_cpu`, `limit_memory`, `limit_output`, `limit_wallclock`, `limit_killed` | a sandbox limit stopped the compiler |
| `symbol_missing`, `symbol_not_function`, `symbol_not_in_text`, `symbol_ambiguous` | the candidate object does not define the symbol as a `.text` function |
| `candidate_too_large` | the candidate function is over 64 KiB of code or has more than 8 times the target's instructions |
| `checker_error:<ExceptionName>` | an unexpected exception while checking the candidate (a checker bug; logged) |

## Toolchain

`kober toolchain fetch` downloads and verifies the pinned compiler on first use (also done automatically; set `KOBER_NO_FETCH=1` to forbid it). `KOBER_TOOLCHAIN=<dir>` relocates it. See `docs/checker.md`.
