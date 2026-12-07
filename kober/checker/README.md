# kober.checker

The checker compiles a candidate C source with the pinned toolchain and compares one function, byte for byte, against a target object. The validator, the reference miner, the task generator and the web app all call it through the API below. Treat these signatures as stable.

```python
from kober.checker import compile_source, extract, check, similarity
```

## `compile_source(source, flags_tier, context_header=None) -> CompileResult`

Runs the allow-list, then compiles in the sandbox. `flags_tier` is `"O0"`, `"O1"`, `"O2"` or `"Os"` (a leading `-` is fine).

- `CompileResult.obj: bytes | None`: the ELF relocatable object.
- `CompileResult.reject_reason: str | None`: a stable code (see below).
- `CompileResult.stderr: str`: compiler output, for humans only. Never put it in a verdict.
- `CompileResult.ok`: `obj is not None`.

The candidate may `#include "context.h"` (the `context_header` text) and the pinned headers in `toolchain/include/`: `<stddef.h> <stdint.h> <stdbool.h> <limits.h> <stdarg.h> <string.h> <stdlib.h> <ctype.h>`. Nothing else.

Pass `limits=Limits(...)` to override the sandbox limits (defaults: 10 s CPU, 20 s wall clock, 1 GiB address space, 16 MiB output).

## `extract(obj_bytes, symbol) -> FunctionImage`

Reads one function from an object. Raises `ExtractError` (with `.code`: `symbol_missing`, `symbol_not_function`, `symbol_not_in_text`, `symbol_ambiguous`, `not_x86_64_relocatable`, `bad_elf`, `no_symtab`).

- `code: bytes`: the function's bytes with relocation sites zeroed.
- `relocs: tuple[Reloc, ...]`: `Reloc(offset, type, target, addend)`. `offset` is relative to the function start.
- `instructions: tuple[(offset, size), ...]`: instruction boundaries (Capstone).
- `binding`: `STB_GLOBAL`, `STB_LOCAL` or `STB_WEAK`.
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

For PC-relative relocations the addend is corrected by the distance to the end of the instruction, so a reference resolves to the byte it actually points at. Content hashes include the object's own relocations, normalized the same way, so a jump table whose entries point back into the function is compared entry by entry.

## `similarity(a, b) -> float`

`m = 1 - edit_distance / max(len_a, len_b)` over instruction tokens. A token is the instruction's bytes (relocation sites zeroed) plus its normalized relocations. Branch displacements stay as encoded, so inserting one instruction only changes the branches that jump across it.

## `check(target_obj, symbol, source, flags_tier, context_header=None, task_id="", hotkey="") -> Verdict`

The whole proposal 4.2 pipeline. Raises `ExtractError` only when the *target* is unusable. Every problem with the candidate comes back as a verdict.

`Verdict(task_id, hotkey, exact, m, reject_reason, checker_version)`. `Verdict.to_json()` is canonical: sorted keys, no whitespace, `m` rounded to 6 places, and `m == 1.0` exactly when `exact`. Two validators given the same inputs produce byte-identical JSON. `Verdict.from_json()` reads it back.

`checker_version` looks like `kober-checker/0.1.0+gcc-13.3.0-16-x86_64-linux-gnu+f34abc68c3ee`. The last part is a prefix of the manifest hash, which covers the package pins, the pinned headers and the flags.

## Reject codes

| Code | Meaning |
| --- | --- |
| `source_too_large`, `context_header_too_large` | over 64 KiB |
| `source_has_nul` | NUL byte in the source |
| `banned_token:<t>` | `asm`, `__asm`, `__asm__`, `_Pragma`, `__has_include`, `__declspec`, `__seg_fs`, `__seg_gs`, `[[`, trigraphs, identifiers split by a line splice |
| `banned_directive:<d>` | `#pragma` (also as `%:pragma` or from `_Pragma` after expansion), `#include_next`, `#import`, `#embed`, `#ident`, `#sccs`, `#assert`, `#unassert` |
| `banned_include:<spelling>` | anything except `"context.h"` (when a header is given) and the pinned headers; `banned_include:computed` for `#include MACRO` |
| `banned_attribute:<name>` | any attribute except `unused`, `aligned`, `packed`, `noinline` |
| `banned_builtin:<name>` | a `__builtin_*` outside the allow-list in `allowlist.py` |
| `preprocessed_too_large` | macro expansion over 256 KiB |
| `preprocess_error`, `compile_error` | the compiler rejected it |
| `limit_cpu`, `limit_memory`, `limit_output`, `limit_wallclock`, `limit_killed` | a sandbox limit stopped the compiler |
| `symbol_missing`, `symbol_not_function`, `symbol_not_in_text`, `symbol_ambiguous` | the candidate object does not define the symbol as a `.text` function |

## Toolchain

`kober toolchain fetch` downloads and verifies the pinned compiler on first use (also done automatically; set `KOBER_NO_FETCH=1` to forbid it). `KOBER_TOOLCHAIN=<dir>` relocates it. See `docs/checker.md`.
