# Miner strategies

Two reference miners the subnet neuron can run with `--strategy`.
Both implement `solve(task, hotkey) -> str` (see `kober_subnet.miners.strategy`).
The hotkey is not an input: the same task gets the same answer from either miner.
Neither reads `secret.c` or the dev-task seed.

## baseline

Deterministic, no model.

1. Leaf patterns. A short function with no relocations that GCC 13 compiles
   from a single integer operation (a constant, a parameter, or one add,
   subtract, xor, and, or, shift, or negation) is rewritten as that C.
   `match_leaf` in `kober_subnet.miners.baseline` is the list of shapes.
2. Retrieval. Otherwise the public corpus (`corpus/units`, 1,290 functions)
   is ranked by the header attack's IDF containment of each unit's stripped
   header in the task's `context.h`. The best unit's function is renamed to
   the task symbol and submitted as its own translation unit, without
   including `context.h` (the unit already has its types).
3. A signature-correct `return 0` is always a candidate.

When this host can compile, each candidate goes through `kober.checker.check`
and the best verdict is the answer. The header index is built once per process.

## llm

A model proposes a translation unit, the same checker scores it, and the
model gets the verdict back, for up to 4 rounds. The best verdict
is kept. An exact match stops the loop, and so does a source the model
has already returned.

The provider is `KOBER_LLM_PROVIDER`: `scripted` (the default, no network
and no key), `openai` (chat completions, `KOBER_LLM_API_KEY`,
`KOBER_LLM_BASE_URL`, `KOBER_LLM_MODEL`), or `anthropic` (messages API,
the same variables). The key is read from the environment and is not stored.
The scripted provider returns a function with the task's signature that
`return`s the first immediate in the disassembly, then, after a clean
compile, replaces that constant with the next immediate.

## Benchmark

32 public sample tasks in `corpus/sample-tasks` (demo seed, four hotkeys,
eight tasks each). s is the Season task score: 1 for an exact byte match,
the near-miss curve when m is at least 0.9, otherwise 0. B is that score
weighted across one demo hotkey's eight tasks. m is the checker's similarity.
When the two functions differ in length by more than a tenth, the checker
reports the length-gap bound instead of the edit distance; that bound is
below 0.9, so it does not pay.

The LLM row is the scripted provider. This command does not call a paid endpoint.

```sh
uv run --project subnet python -m kober_subnet.miners.bench --out docs/miners.md
```

Host: x86_64, Intel(R) Xeon(R) Processor, Python 3.13.18.
Toolchain: `gcc-13.3.0-16-x86_64-linux-gnu`. Checker: `kober-checker/0.1.0+py3.13+gcc-13.3.0-16-x86_64-linux-gnu+2d48eb2fa7e9+38f770e09f5d`.
Header index build: 53.3s, not included in the solve times.
Solve time includes the strategy's own compiles.

| strategy | tasks | exact | partial (0 < s < 1) | mean s | mean m | compiled | rejected | not judged | seconds |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| baseline | 32 | 0 | 0 | 0.0000 | 0.2172 | 32 | 0 | 0 | 7.5 |
| llm | 32 | 0 | 0 | 0.0000 | 0.0086 | 32 | 0 | 0 | 11.3 |

Batch score B = sum(w s) / sum(w), w = sqrt(instructions) * opt factor.

| strategy | hotkey | tasks | B | exact | seconds |
| --- | --- | ---: | ---: | ---: | ---: |
| baseline | demo-hotkey-0 | 8 | 0.0000 | 0 | 2.0 |
| baseline | demo-hotkey-1 | 8 | 0.0000 | 0 | 2.0 |
| baseline | demo-hotkey-2 | 8 | 0.0000 | 0 | 1.7 |
| baseline | demo-hotkey-3 | 8 | 0.0000 | 0 | 1.9 |
| llm | demo-hotkey-0 | 8 | 0.0000 | 0 | 2.1 |
| llm | demo-hotkey-1 | 8 | 0.0000 | 0 | 3.0 |
| llm | demo-hotkey-2 | 8 | 0.0000 | 0 | 2.2 |
| llm | demo-hotkey-3 | 8 | 0.0000 | 0 | 4.1 |

Per task:

| strategy | task | hotkey | tier | insns | exact | m | s | reject | seconds |
| --- | --- | --- | --- | ---: | --- | ---: | ---: | --- | ---: |
| baseline | `aa4ef407570eaac4b220b244` | demo-hotkey-0 | O0 | 832 | no | 0.3341 | 0.0000 |  | 0.32 |
| baseline | `193d7569fe11bfacb44a12e2` | demo-hotkey-0 | O2 | 213 | no | 0.1361 | 0.0000 |  | 0.33 |
| baseline | `4386fed5c9ac9dbae4e7d801` | demo-hotkey-0 | O2 | 204 | no | 0.6415 | 0.0000 |  | 0.22 |
| baseline | `ec6fdaa0ff8cfcd7d0ea0353` | demo-hotkey-0 | Os | 96 | no | 0.1979 | 0.0000 |  | 0.19 |
| baseline | `e214f13f4d56e34a85131cb8` | demo-hotkey-0 | O2 | 177 | no | 0.0960 | 0.0000 |  | 0.20 |
| baseline | `0f7c21d78a40dd3bbc18d7a2` | demo-hotkey-0 | O1 | 278 | no | 0.2194 | 0.0000 |  | 0.32 |
| baseline | `fcc6b1df36ab6da5f059f23a` | demo-hotkey-0 | O2 | 197 | no | 0.1168 | 0.0000 |  | 0.19 |
| baseline | `2c69ccf21673584abd0ec0b7` | demo-hotkey-0 | O2 | 306 | no | 0.3856 | 0.0000 |  | 0.21 |
| baseline | `e290c0cec0a672f8283708d9` | demo-hotkey-1 | O0 | 535 | no | 0.0318 | 0.0000 |  | 0.19 |
| baseline | `5da8c1f58633722bf2ccdad9` | demo-hotkey-1 | O2 | 143 | no | 0.2448 | 0.0000 |  | 0.34 |
| baseline | `5aec8c22b008dd93869d8fcb` | demo-hotkey-1 | Os | 279 | no | 0.0824 | 0.0000 |  | 0.20 |
| baseline | `d7d9f94ff2b78d135a2f3ee9` | demo-hotkey-1 | O2 | 164 | no | 0.0732 | 0.0000 |  | 0.19 |
| baseline | `73295fa1705be01c3f11b64e` | demo-hotkey-1 | O2 | 661 | no | 0.1921 | 0.0000 |  | 0.21 |
| baseline | `0fc3543e492ada81156a9525` | demo-hotkey-1 | O2 | 401 | no | 0.0773 | 0.0000 |  | 0.35 |
| baseline | `48d3fb46e320e3826fefa0f4` | demo-hotkey-1 | O0 | 555 | no | 0.1495 | 0.0000 |  | 0.32 |
| baseline | `bca4428a540f19781574de3c` | demo-hotkey-1 | O1 | 234 | no | 0.2393 | 0.0000 |  | 0.19 |
| baseline | `458aa63539ebc29506284728` | demo-hotkey-2 | O2 | 369 | no | 0.0650 | 0.0000 |  | 0.20 |
| baseline | `6b59123f860682dc7e71f9c9` | demo-hotkey-2 | Os | 270 | no | 0.1407 | 0.0000 |  | 0.21 |
| baseline | `ca3fd3b732a8766c0e3afeeb` | demo-hotkey-2 | O2 | 494 | no | 0.2854 | 0.0000 |  | 0.23 |
| baseline | `da34e1526a4043631ba818dd` | demo-hotkey-2 | O2 | 212 | no | 0.4717 | 0.0000 |  | 0.20 |
| baseline | `7031fb6511196323edf4c000` | demo-hotkey-2 | O1 | 150 | no | 0.0867 | 0.0000 |  | 0.22 |
| baseline | `ad1036500469037cbd0520d0` | demo-hotkey-2 | O0 | 528 | no | 0.0530 | 0.0000 |  | 0.21 |
| baseline | `9f2007a8dd0539dbefc0db53` | demo-hotkey-2 | O2 | 457 | no | 0.2801 | 0.0000 |  | 0.22 |
| baseline | `1e5dff3a4fc014549b80bc11` | demo-hotkey-2 | Os | 336 | no | 0.2411 | 0.0000 |  | 0.21 |
| baseline | `cce85f319f4377ed0eb96fb6` | demo-hotkey-3 | O0 | 579 | no | 0.2729 | 0.0000 |  | 0.35 |
| baseline | `851aaf013fa4b8ada0da6b7b` | demo-hotkey-3 | O2 | 261 | no | 0.1073 | 0.0000 |  | 0.20 |
| baseline | `7b23f0bd2bac874ad8646f56` | demo-hotkey-3 | O2 | 113 | no | 0.2832 | 0.0000 |  | 0.31 |
| baseline | `445fd1b4132ceafd4d759d95` | demo-hotkey-3 | Os | 138 | no | 0.0797 | 0.0000 |  | 0.20 |
| baseline | `94b22e06a1ba81d3d604f158` | demo-hotkey-3 | O2 | 544 | no | 0.0349 | 0.0000 |  | 0.20 |
| baseline | `ed961b483f6221a51012d828` | demo-hotkey-3 | Os | 100 | no | 0.6600 | 0.0000 |  | 0.20 |
| baseline | `a4cf431b658f55a0f51980c7` | demo-hotkey-3 | O1 | 155 | no | 0.3935 | 0.0000 |  | 0.21 |
| baseline | `b9ef3ead78bc6ba7c5de5a10` | demo-hotkey-3 | Os | 145 | no | 0.2759 | 0.0000 |  | 0.20 |
| llm | `aa4ef407570eaac4b220b244` | demo-hotkey-0 | O0 | 832 | no | 0.0132 | 0.0000 |  | 0.40 |
| llm | `193d7569fe11bfacb44a12e2` | demo-hotkey-0 | O2 | 213 | no | 0.0094 | 0.0000 |  | 0.51 |
| llm | `4386fed5c9ac9dbae4e7d801` | demo-hotkey-0 | O2 | 204 | no | 0.0049 | 0.0000 |  | 0.09 |
| llm | `ec6fdaa0ff8cfcd7d0ea0353` | demo-hotkey-0 | Os | 96 | no | 0.0208 | 0.0000 |  | 0.37 |
| llm | `e214f13f4d56e34a85131cb8` | demo-hotkey-0 | O2 | 177 | no | 0.0056 | 0.0000 |  | 0.10 |
| llm | `0f7c21d78a40dd3bbc18d7a2` | demo-hotkey-0 | O1 | 278 | no | 0.0036 | 0.0000 |  | 0.17 |
| llm | `fcc6b1df36ab6da5f059f23a` | demo-hotkey-0 | O2 | 197 | no | 0.0102 | 0.0000 |  | 0.37 |
| llm | `2c69ccf21673584abd0ec0b7` | demo-hotkey-0 | O2 | 306 | no | 0.0033 | 0.0000 |  | 0.10 |
| llm | `e290c0cec0a672f8283708d9` | demo-hotkey-1 | O0 | 535 | no | 0.0131 | 0.0000 |  | 0.38 |
| llm | `5da8c1f58633722bf2ccdad9` | demo-hotkey-1 | O2 | 143 | no | 0.0140 | 0.0000 |  | 0.56 |
| llm | `5aec8c22b008dd93869d8fcb` | demo-hotkey-1 | Os | 279 | no | 0.0036 | 0.0000 |  | 0.10 |
| llm | `d7d9f94ff2b78d135a2f3ee9` | demo-hotkey-1 | O2 | 164 | no | 0.0061 | 0.0000 |  | 0.10 |
| llm | `73295fa1705be01c3f11b64e` | demo-hotkey-1 | O2 | 661 | no | 0.0030 | 0.0000 |  | 0.37 |
| llm | `0fc3543e492ada81156a9525` | demo-hotkey-1 | O2 | 401 | no | 0.0050 | 0.0000 |  | 0.54 |
| llm | `48d3fb46e320e3826fefa0f4` | demo-hotkey-1 | O0 | 555 | no | 0.0144 | 0.0000 |  | 0.55 |
| llm | `bca4428a540f19781574de3c` | demo-hotkey-1 | O1 | 234 | no | 0.0085 | 0.0000 |  | 0.37 |
| llm | `458aa63539ebc29506284728` | demo-hotkey-2 | O2 | 369 | no | 0.0054 | 0.0000 |  | 0.37 |
| llm | `6b59123f860682dc7e71f9c9` | demo-hotkey-2 | Os | 270 | no | 0.0074 | 0.0000 |  | 0.38 |
| llm | `ca3fd3b732a8766c0e3afeeb` | demo-hotkey-2 | O2 | 494 | no | 0.0040 | 0.0000 |  | 0.39 |
| llm | `da34e1526a4043631ba818dd` | demo-hotkey-2 | O2 | 212 | no | 0.0047 | 0.0000 |  | 0.09 |
| llm | `7031fb6511196323edf4c000` | demo-hotkey-2 | O1 | 150 | no | 0.0067 | 0.0000 |  | 0.10 |
| llm | `ad1036500469037cbd0520d0` | demo-hotkey-2 | O0 | 528 | no | 0.0114 | 0.0000 |  | 0.10 |
| llm | `9f2007a8dd0539dbefc0db53` | demo-hotkey-2 | O2 | 457 | no | 0.0044 | 0.0000 |  | 0.38 |
| llm | `1e5dff3a4fc014549b80bc11` | demo-hotkey-2 | Os | 336 | no | 0.0060 | 0.0000 |  | 0.37 |
| llm | `cce85f319f4377ed0eb96fb6` | demo-hotkey-3 | O0 | 579 | no | 0.0138 | 0.0000 |  | 1.82 |
| llm | `851aaf013fa4b8ada0da6b7b` | demo-hotkey-3 | O2 | 261 | no | 0.0077 | 0.0000 |  | 0.37 |
| llm | `7b23f0bd2bac874ad8646f56` | demo-hotkey-3 | O2 | 113 | no | 0.0177 | 0.0000 |  | 0.54 |
| llm | `445fd1b4132ceafd4d759d95` | demo-hotkey-3 | Os | 138 | no | 0.0145 | 0.0000 |  | 0.37 |
| llm | `94b22e06a1ba81d3d604f158` | demo-hotkey-3 | O2 | 544 | no | 0.0037 | 0.0000 |  | 0.38 |
| llm | `ed961b483f6221a51012d828` | demo-hotkey-3 | Os | 100 | no | 0.0100 | 0.0000 |  | 0.09 |
| llm | `a4cf431b658f55a0f51980c7` | demo-hotkey-3 | O1 | 155 | no | 0.0065 | 0.0000 |  | 0.10 |
| llm | `b9ef3ead78bc6ba7c5de5a10` | demo-hotkey-3 | Os | 145 | no | 0.0138 | 0.0000 |  | 0.38 |

Answers equal to `secret.c`: 0.
A rejected submission scores s = 0 and is left out of mean m.
mean m is over compiled comparisons only.
