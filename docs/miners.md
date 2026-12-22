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

## LLM agent miner (xAI Grok)

`--strategy agent`. A paid, iterative miner: per task the model sees the target listing (instructions,
relocations, read-only data) and `context.h`, writes C, the checker's own sandbox compiles it, and the model gets
back the edit similarity, both instruction counts and a diff of the two listings. It revises for up to
`rounds` calls (stops on an exact match, a per-task spend cap, or a time limit), then a bounded permuter climb
polishes the best answer. The submitted source is the best one, re-judged by the checker. If the budget is gone,
the model is down, or nothing compiled, the public floor miner answers the task so the neuron still answers in
time. Code: `kober/agent/` (loop, ledger, model), `subnet/kober_subnet/miners/agent.py` (strategy).

**What the agent ranks by.** The checker's m equals the edit similarity only when the two functions'
instruction counts are within 10%; outside that window it is the length bound `1 - gap/longest`. A search that
climbs m parks just outside the window (m ≈ 0.899, true similarity ≈ 0.1): the first live round on 691 did
exactly that. The agent ranks candidates by the full edit similarity (`kober.agent.miner.edit_similarity`,
the checker's own tokens and Levenshtein distance), tells the model when its count is outside the window, and
always submits under the checker's verdict.

**Hard spend cap.** Every HTTP request, retries included, first reserves its worst-case cost in a ledger file:
prompt characters / 2.5 as tokens at the input price, plus `max_tokens + max_call_seconds × 250` output tokens
(reasoning tokens may not count against `max_tokens`, so the reservation also covers what a call could
generate before it is cut). If spent + reserved + that estimate would pass the cap, nothing is sent. Replies
are streamed (server-sent events) and a call that runs past `max_call_seconds` (default 240 s) is cut and
charged its whole reservation. A finished call is charged its real cost (`usage.cost_in_usd_ticks`,
1e10 ticks = $1; if absent, the price table with reasoning tokens counted as output). A call that dies after
sending (timeout, dropped connection) is charged its worst case; a dropped connection is retried under a fresh
reservation. A call the server answered with an error is not charged. The ledger is a JSON file (default
`/tmp/kober-llm-spend.json`, `--spend-file` or `KOBER_LLM_SPEND_FILE`), locked with `flock` so threads and
processes share one cap, and it persists across restarts. No cap can exceed `HARD_CEILING_USD` ($10, the
approved budget). The constructor only tightens the cap; `SpendLedger.set_cap` (operator action, recorded in
the ledger) can restore it up to the ceiling. The ledger holds totals, a per-model split and a short per-call
list (time, model, task id, tokens, USD); no prompts and no key. A model not in the price table is refused.

Prices (USD per 1M tokens, input / cached / output, from `GET /v1/language-models`, Dec 21, 2026): grok-4.7 and
grok-4.6 2.00 / 0.50 / 6.00; grok-4.5 2.00 / 0.30 / 6.00; grok-4.3 and grok-4.20-0309 (reasoning and
non-reasoning) 1.25 / 0.20 / 2.50.

**Model choice (measured on this box).** grok-4.7 (a reasoning model) ran one call for 22 minutes at the API's
default effort, and at `reasoning_effort=low` it still passed 240–300 s on 96–100-instruction tasks, at times
spending its whole `max_tokens` on reasoning and answering with no code. `grok-4.20-0309-non-reasoning`
answers in 2–20 s for about $0.01 a call, so a task gets 10–30 compile-and-diff rounds. The live runs use it.

```sh
export XAI_API_KEY=...            # environment only; never logged, never in the ledger or results
uv run --project subnet python -m kober_subnet.miner --strategy agent \
    --model grok-4.20-0309-non-reasoning --max-usd 5 --wallet W --hotkey H --netuid N --network NET --port P
```

Flags: `--model` (default grok-4.7), `--max-usd` (required unless `KOBER_LLM_MAX_USD` or the ledger file has a
cap), `--spend-file`, `--reasoning-effort low|medium|high|xhigh` (unset: the API default). Environment:
`KOBER_AGENT_PARALLEL` (tasks on the model at once, default 2), `KOBER_AGENT_ROUNDS`, `KOBER_AGENT_USD_PER_TASK`,
`KOBER_AGENT_MAX_SECONDS`, `KOBER_AGENT_MAX_TOKENS`, `KOBER_AGENT_CALL_SECONDS`, `KOBER_AGENT_MAX_INSNS` (larger
targets go to the free floor miner only), `KOBER_AGENT_SEED_FLOOR=1` (start from the floor miner's answer; off
by default: its true similarity is about 0.1), `KOBER_SOLVE_CONCURRENCY` (the neuron's tasks at once, default 4),
`KOBER_AGENT_RESULTS` (per-task JSONL, default `/tmp/kober-agent-results.jsonl`: exact, m, stage, rounds, USD,
tokens, whether it fell back to the floor). On the testnet box: `scripts/testnet/start-miners.sh` with
`KOBER_FLOOR_STRATEGY=agent`, `KOBER_FLOOR_ARGS` and `KOBER_FLOOR_ENV` (see the script header).

Offline batch run over a task directory (same ledger and cap; `--usd-total` also bounds this run):

```sh
uv run python -m kober.agent.run --tasks corpus/sample-tasks --limit 2 --smallest \
    --model grok-4.20-0309-non-reasoning --max-usd 10 --usd-total 0.30 --usd-per-task 0.15 --report /tmp/r.json
```

### Measured (Dec 21, 2026; full record `docs/testnet-llm-round.json`)

The agent did **not** reach the 0.9 pay line, locally or on NetUID 691. Total spend $9.18 of the approved $10
(ledger total, worst-case charges for cut calls included; 356 calls, 4.89M prompt and 1.27M completion tokens).

| Run | Model, setup | Tasks | Exact | m ≥ 0.9 | Best m | USD |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Local, 2 smallest samples | grok-4.7 low effort, 6 rounds | 2 | 0 | 0 | 0.835 | 0.21 (+ cut calls) |
| Local, same 2 | grok-4.20 non-reasoning, floor seed, 8 rounds | 2 | 0 | 0 | 0.8958* | 0.15 |
| Local, task `ec6fdaa0` | grok-4.20 non-reasoning, floor seed, 12 rounds | 1 | 0 | 0 | 0.8958* | 0.16 |
| 691 round 271 (UID 4) | grok-4.20 non-reasoning, floor seed, 12 rounds, checker m objective | 16 | 0 | 0 | 0.8995* | 2.51 (14 on the model, 4 stopped by the cap) |
| 691 round 272 (UID 4) | grok-4.20 non-reasoning, 30 rounds, edit-similarity objective, ≤ 350 insns only | 16 | 0 | 0 | 0.697 | 4.20 (7 on the model, 2 stopped by the cap) |

\* the checker's length bound, not a near match: the counts differ by more than 10% (0.8958 = 1 − 10/96).

What this says about the mechanism: private mutated tasks of 150–965 instructions (mostly O2/Os) are not
solved by a general model with a compile-and-diff loop on a $10 budget, and the near-miss band is not reachable
by padding instruction counts. What it says about this miner: the first live round's m values looked close to
the line and were not; the honest objective scores 0.08–0.70 on the same kind of task.


## Claude Code CLI miner

`--strategy claude` on the subnet, `python -m kober.agent.run --backend claude` offline. The same loop as the agent above, with `claude -p` (model
`claude-opus-5-6`) on the operator's own subscription login in place of a metered API, so a call costs $0.00.
`--strategy agent` still means the metered miner. Code: `kober/agent/claude_cli.py`, `kober/agent/polish.py`,
`claude_miner` in `kober/agent/miner.py`, `subnet/kober_subnet/miners/claude.py` (strategy).

* **Start.** The model gets the target listing, `context.h`, every local function the target reaches, and Ghidra's
  decompilation of the object as a draft (`R2GhidraDecompiler`: radare2 with the r2ghidra plugin, if installed).
* **Isolation.** The CLI runs with no tools, no settings, an empty directory and a whitelisted environment: it cannot
  read a task's files, and no API key reaches it.
* **Time.** A batch is due 225 blocks (45 minutes) after the epoch starts. With two validators' eight tasks each and four at a
  time, a task has about 600 s: up to 12 model calls in 540 s, then 45 s of local search. One call may take 240 s; one
  that runs over is asked again at the next lower effort (default medium, then low).
* **Local search.** While the model works on its next answer, and after its last, spare cores try small rewrites of the
  best source (`polish.py`). If they get closer, the model is shown that version.
* **Declined tasks.** The service's safety checks stop some replies, most likely because the corpus holds cryptography. The CLI
  goes on once by itself, and an answer that follows is used. Otherwise the task is not asked again, and the public
  floor miner answers it.

```sh
uv run python -m kober.agent.run --backend claude --parallel 4 --report /tmp/r.json   # all of corpus/sample-tasks
```

On the subnet, the first task of an epoch starts a clock of `KOBER_AGENT_BATCH_SECONDS` (default 2400 of the 2700 s to
the deadline). A task that waited for a slot gets what is left, so a slow batch means shorter searches, not late answers.
Round 277 ran with:

```sh
KOBER_FLOOR_STRATEGY=claude KOBER_MINER_ARGS="--active-tempos 400" \
  KOBER_FLOOR_ENV="KOBER_SOLVE_CONCURRENCY=6 KOBER_AGENT_PARALLEL=4 KOBER_AGENT_MAX_SECONDS=480" \
  scripts/testnet/start-miners.sh
```

`start-miners.sh` removes paid API keys from this miner's environment. Other knobs: `KOBER_AGENT_ROUNDS`,
`KOBER_AGENT_POLISH_SECONDS`, `KOBER_AGENT_CALL_SECONDS`, `KOBER_AGENT_MAX_INSNS`, `KOBER_AGENT_RESULTS`.

### Measured live (NetUID 691, round 277, Dec 21, 2026; full record `docs/testnet-opus-round.json`)

**1 of 15 exact, and paid: UID 4's first weight on 691. $0.00.** The model worked on 2 tasks. The safety checks stopped
the other 13, and the floor miner that answered them was paid for none. One validator's pool was a task short, hence 15.

| Task | Judged by | Tier | Instructions | Answered by | m | Exact |
| --- | --- | --- | ---: | --- | ---: | :---: |
| `e2dffd6e` | UID 2 | Os | 270 | model, 3 calls, 238 s | 1.0000 | yes |
| `77694e29` | UID 3 | O2 | 338 | floor miner | 0.8462 | no |
| `5a296646` | UID 3 | Os | 361 | floor miner | 0.6260 | no |
| `00a23c78` | UID 3 | O1 | 639 | floor miner | 0.5822 | no |
| `40bbf972` | UID 2 | O2 | 417 | floor miner | 0.5540 | no |
| `ba9406f5` | UID 3 | Os | 248 | floor miner | 0.5484 | no |
| `a1490f6e` | UID 2 | O0 | 750 | floor miner | 0.4760 | no |
| `216a18df` | UID 3 | O1 | 134 | model, 5 calls, 480 s | 0.4328 | no |
| `ecb97343` | UID 2 | O0 | 781 | floor miner | 0.4264 | no |
| `6bb74de4` | UID 2 | O1 | 384 | floor miner | 0.3281 | no |
| `31ec10b8` | UID 3 | O2 | 883 | floor miner | 0.2978 | no |
| `12e56984` | UID 2 | O1 | 359 | floor miner | 0.2702 | no |
| `f08c8be8` | UID 3 | O1 | 965 | floor miner | 0.2663 | no |
| `eda4027e` | UID 2 | O2 | 344 | floor miner | 0.2616 | no |
| `9f5e2772` | UID 3 | Os | 403 | floor miner | 0.2184 | no |

The exact answer is in `docs/testnet-match-277/`, with the command that re-checks it. This is one round: a stop rate of 13
in 15 against 18 in 32 offline says how much the result depends on what the provider lets through.

### Measured offline (Dec 21, 2026; commit `4e14fcf`, all 32 sample tasks, four at a time, 48 minutes)

**8 of 32 exact, 10 of 32 paid (m ≥ 0.90), $0.00.** The safety checks stopped 18 tasks, and the floor miner that answered
them was paid for none. Of the 14 tasks the model could work on, 8 were exact and 10 paid. The exact matches took 64 to
534 s (median 219 s), two of them finished by the local search; no task took more than 600 s. The weighted batch
score over all 32 is B = 0.199. Every verdict was reproduced by a second run of the checker. These are
the public demo tasks run offline, and which tasks are stopped changes from run to run.

| Task | Tier | Instructions | Rounds | Finished by | m | Exact | Seconds |
| --- | --- | ---: | ---: | --- | ---: | :---: | ---: |
| `445fd1b4` | Os | 138 | 2 | model | 1.0000 | yes | 64 |
| `48d3fb46` | O0 | 555 | 1 | model | 1.0000 | yes | 165 |
| `851aaf01` | O2 | 261 | 2 | model | 1.0000 | yes | 172 |
| `e290c0ce` | O0 | 535 | 1 | model | 1.0000 | yes | 191 |
| `d7d9f94f` | O2 | 164 | 4 | local search | 1.0000 | yes | 247 |
| `7b23f0bd` | O2 | 113 | 11 | model | 1.0000 | yes | 448 |
| `a4cf431b` | O1 | 155 | 6 | model | 1.0000 | yes | 467 |
| `b9ef3ead` | Os | 145 | 9 | local search | 1.0000 | yes | 534 |
| `193d7569` | O2 | 213 | 11 | model | 0.9631 | no | 585 |
| `fcc6b1df` | O2 | 197 | 4 | model | 0.9188 | no | 540 |
| `1e5dff3a` | Os | 336 | 6 | model | 0.7679 | no | 540 |
| `9f2007a8` | O2 | 457 | 7 | model | 0.6893 | no | 540 |
| `ca3fd3b7` | O2 | 494 | 6 | model | 0.4028 | no | 596 |
| `73295fa1` | O2 | 661 | 5 | model | 0.3238 | no | 540 |

Stopped, answered by the floor miner (best m 0.8072): `0f7c21d7`, `0fc3543e`, `2c69ccf2`, `4386fed5`, `458aa635`, `5aec8c22`, `5da8c1f5`, `6b59123f`, `7031fb65`, `94b22e06`, `aa4ef407`, `ad103650`, `bca4428a`, `cce85f31`, `da34e152`, `e214f13f`, `ec6fdaa0`, `ed961b48`.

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

## Local (non-paid) miner

`--strategy local`. No model, no network, no cost. It is `kober.floor.local.LocalMiner`, a separate strategy from
the public reference miner (`--strategy floor`): the reference miner's budget and behaviour are what measure F
and were not touched. Differences from the floor miner:

1. Wider retrieval: 5 header and 8 image candidates (the floor miner takes 3 and 3).
2. Successive halving instead of one climb with restarts: the 4 best starts get 40 evaluations each, the best 2
   continue for 150 each, the rest of the 600-evaluation budget goes to the best chain.
3. Constant snapping: 30% of climb steps replace an integer literal with an immediate that appears in the target's
   machine code and not yet in the function.
4. The final checks skip candidates the checker would reject for size, and fall back to the untouched retrieved
   sources if every edited candidate is rejected.

It climbs on the exact edit similarity, as the floor miner does. Budget: `LOCAL_BUDGET` in `kober/floor/local.py`
(613 evaluations at most, against the floor miner's 312). `KOBER_LOCAL_PARALLEL` (default 2) sets how many tasks run at once.

**Benchmark, 32 `corpus/sample-tasks`, same harness** (`kober.floor.bench`; raw rows and the rejected variant in
`docs/floor/local-miner-bench.json`). `m` is the checker verdict's m; `true m` is the exact edit similarity of the
submitted source to the target. Below 0.9, `m` is the length bound whenever instruction counts differ by more than
10%, which is almost every row here, so `m` there is not a similarity. They agree wherever m can pay.

| | floor miner (published budget) | local miner |
| --- | --- | --- |
| exact matches | 0 | 0 |
| tasks with m >= 0.9 (paid) | 0 | 0 |
| tasks with m >= 0.6 | 5 | 4 |
| m mean / median / max | 0.403 / 0.339 / 0.829 | 0.397 / 0.346 / 0.802 |
| true m mean / median / max | 0.084 / 0.085 / 0.154 | 0.088 / 0.084 / 0.168 |
| B per hotkey | 0, 0, 0, 0 | 0, 0, 0, 0 |
| seconds per task (mean) / wall time, 5 workers | 17.5 / 190 s | 43.3 / 374 s |
| per task vs floor miner: better / worse / same (true m) | | 15 / 10 / 7 |

Honest reading: **no improvement worth the cost.** Neither miner matches or earns anything on these tasks; the
local miner's true m is higher by 0.004 on average, about 2.5 times the time. The m columns differ in noise
(14 tasks up, 13 down, 4 equal; a single task moves by up to 0.4 because the length bound jumps). Both miners are
far from the pay band: the best true m on any task is 0.17. Retrieval does not find a start near these fused,
rewritten targets, and a hill climb on a flat edit similarity does not make up the difference.

Two variants were tried and measured on the way:

- **Climbing on `kober.checker.similarity`** instead of the exact edit similarity. The checker's m outside the 10%
  window is the length bound, which is flat in everything but length, so the search drives every candidate to a
  length just outside the window. Result: m mean 0.870, 31 of 32 tasks at m >= 0.6, best 0.8998, all under 0.9;
  true m mean 0.040, half the floor miner's. It looks like a large improvement and is none, and it earns nothing.
  Rejected. The pay metric and the exact edit similarity are equal wherever m can reach 0.9, so the exact one is the
  better guide.
- **Final checks over 3 candidates only** (the floor miner's setting) let one task end with `candidate_too_large` and
  m = 0 (all top candidates were one oversized retrieved unit and its edits); the size filter and the fallback fix it.

Not tried: type and signature recovery from `context.h`, and anything that reads the target beyond immediates.
Tests: `tests/floor/test_local.py` (fast, plus one `realcompile` test on the pinned toolchain).
