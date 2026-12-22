# Kober

Kober is a Bittensor subnet for verifiable decompilation. A miner gets a compiled x86-64 function and returns C. Validators compile that C in a sandbox with the pinned compiler and compare the bytes with the target. An exact match pays in full. Live on Bittensor testnet as NetUID 691, where a miner has matched a private 270-instruction function byte for byte and earned weight for it.

Bittensor Global Hackathon 2026, Track 1 (Build a Subnet). Team: Kober.

<p align="center"><img src="docs/readme/demo.gif" width="100%" alt="A 15 second loop. The Kober judge page headline: Different C. The same bytes. Then 51 / 51 bytes match, the round 277 weights revealed on chain for validators UID 2 and UID 3, and a terminal where kober verify prints MATCH."></p>

## Check the live match

This is the answer that earned weight in round 277, stored byte for byte. After [setup](#run-locally), re-check it offline:

```sh
D=docs/testnet-match-277
uv run kober verify $D/target.o $D/recovered.c --symbol fn_82cd43acb6 --opt Os --header $D/context.h
# MATCH     fn_82cd43acb6  -Os  identical bytes, relocations and rodata
```

<p align="center"><img src="docs/readme/verify-match.png" width="100%" alt="A terminal running uv run kober verify on the round 277 target and the miner's recovered C. The verdict JSON says exact true and m 1.0, and the last line reads MATCH, identical bytes, relocations and rodata."></p>

## How a round works

1. **Task.** Each validator sends each miner its own private functions, generated from a public C corpus by fusing, mutating and renaming code. Miners can't copy each other's answers.
2. **Answer.** The miner returns C source before the deadline block. How it gets there is up to the miner.
3. **Allow-list.** The checker refuses source constructs that aren't on its list, before anything is compiled.
4. **Compile.** GCC 13.3.0, pinned by sha256, compiles the answer with fixed flags in a bubblewrap sandbox with no network. Validators never run miner code.
5. **Compare.** The checker compares the function's bytes, relocations and read-only data with the target's. Season validators must all run the same checker build, so anyone can reproduce a verdict.
6. **Score.** Exact answers score 1. Everything else gets a similarity `m`, and `m` has to clear the pay line.
7. **Weights.** The validator commits timelocked weights, and the chain reveals them itself. The unpaid share goes to UID 0, and no miner is paid for it.

| Answer | Score |
| --- | --- |
| Exact match, `m = 1.0` | 1.0 |
| Near miss, `m > 0.9` | `0.2 * ((m - 0.9) / 0.1)^2`, never more than 0.2 |
| `m = 0.90` or below | 0 |

<p align="center"><img src="docs/readme/judge-page.png" width="100%" alt="The Kober judge page. Two different C versions of hash31 sit side by side, target.c and recovered.c. Below them, 51 / 51 bytes match, with both disassemblies lined up instruction by instruction."></p>

The judge page example was written by hand to show the check. The miner's own match is the one from round 277.

## Live on testnet: round 277

NetUID 691, `wss://test.finney.opentensor.ai`, Dec 21, 2026. Two validators judged 47 answers from three miners. One matched.

| Miner | Best m | Exact | Weight from UID 2 | Weight from UID 3 |
| --- | --- | --- | --- | --- |
| UID 4, r2ghidra draft + Claude Opus 5.6 | 1.0000 | 1 of 15 | 0.002063 | 0 |
| UID 5, baseline | 0.2000 | 0 of 16 | 0 | 0 |
| UID 6, null | 0 | 0 of 16 | 0 | 0 |

- **The match.** Task `e2dffd6ef03faaac302f7e4a`: `fn_82cd43acb6`, 270 instructions at `-Os`, solved in 238 seconds. Files in [docs/testnet-match-277](docs/testnet-match-277/README.md).
- **Validator UID 2** committed `{0: 0.997937, 4: 0.002063}` in extrinsic `8713569-0006`. Revealed at block 8,713,860: `Weights[691,2] = [(0, 65535), (4, 136)]`.
- **Validator UID 3** saw no exact match. UID 4's best there was 0.8462, from the public floor miner it falls back to. Revealed at block 8,713,861: `Weights[691,3] = [(0, 65535)]`.

<p align="center"><img src="docs/readme/round-277-weights.png" width="100%" alt="Round 277 on the judge page. UID 2 gave 0.002063 (0.21%) to UID 4 and 0.997937 to UID 0. UID 3 gave 100% to UID 0. Below, both commits, reveal blocks 8,713,860 and 8,713,861, the weights as stored, and the extrinsic hashes."></p>

The share is small by design. One round adds only a tenth of its batch score to a miner's running score, and full payout needs eight strong miners.

| Earlier round | UID 4 ran | Best m | Paid |
| --- | --- | --- | --- |
| 272 | xAI Grok agent | 0.697 | 0 |
| 271 | xAI Grok agent | 0.8995 | 0 |
| 122 | public floor miner | 0.8036 | 0 |

The 0.8995 is below the line, so it paid nothing. It isn't a near miss either: it is a length bound, and the code itself was about 0.1 similar. Every round, with extrinsics and reveals, is in the [testnet record](docs/testnet-record.md).

## Attacks

We attacked our own subnet code. [docs/attacks.md](docs/attacks.md) lists 11 attacks, with what each one gained, the fix, and the test that keeps it fixed.

| | Attack | Result |
| --- | --- | --- |
| Held | Flood a miner's job table to evict other validators' answers | 1 of 64 batches accepted, honest answers intact |
| Held | Overload the checker so unsolved tasks aren't counted | Score 0.125 with or without the bombs (0.333 before the fix) |
| Held | Load the checker to hurt a neighbour's score | Honest miner keeps 1.0 in every run |
| Held | Refuse the hard batches | A refused batch scores 0 |
| Open | Relay private tasks through a second staked hotkey | Bounded by permit, stake and batch quota, not prevented |
| Open | Many hotkeys each send one slow answer | Can leave an honest miner unscored for a round, not zeroed |

Attacks on the tasks themselves, such as tracing one back to the corpus, are measured in [docs/taskgen.md](docs/taskgen.md).

## Run locally

You need x86-64 Linux, [uv](https://docs.astral.sh/uv/), `bubblewrap` and `util-linux`, and Node 20 or newer for the judge page. On Ubuntu, if the sandbox can't start, run `sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=0`. For other hosts, see [docs/dev.md](docs/dev.md).

```sh
git clone https://github.com/yuviji/kober.git && cd kober
uv sync
./toolchain/fetch.sh                      # the pinned compiler, about 37 MB
(cd web && npm ci && npm run build && npx next start -p 3000)   # judge page, http://localhost:3000
```

No keys needed. To run a chain, a validator and four miners on one machine, see [docs/localnet.md](docs/localnet.md). To validate or mine on NetUID 691, see [docs/testnet.md](docs/testnet.md) and [docs/miners.md](docs/miners.md). The `agent` miner calls a paid API and stops at the cap you set with `--max-usd`.

## Tests

```sh
uv run pytest -q tests/checker tests/floor tests/agent
uv run pytest -q tests/taskgen -m "not slow"
(cd subnet && uv sync && uv run pytest -q ../tests/subnet)
```

The tests make no paid calls.

## Status at Checkpoint 2

**Works.** The checker, the task generator, the validator and miners, commit-reveal weights, four scored rounds on testnet, and the judge page.

**Known limits.**
- One exact match in one round is the only paid answer so far. Whether UID 4 then received emission was not checked.
- The miners run on the validators' own host, and one coldkey owns every UID. A public miner host is still to do.
- The model provider's safety checks stopped 13 of UID 4's 15 tasks. The floor miner answered those, and none paid.
- Below about 0.9, `m` is mostly a length bound, not a true similarity.
- An attacker handed a task's inserted code fragments got 2 of 32 sample tasks above the pay line, none exact. The generator has been hardened since, and that hasn't been re-measured.
- The validators and miners run in sessions, not around the clock.

Final submission: January 19, 2027.

## Where AI is used

- **Round 277 miner.** Claude Opus 5.6 through the Claude Code CLI, starting from an r2ghidra draft. No metered API cost.
- **Rounds 271 and 272 miner.** An xAI Grok agent in a compile-and-diff loop. $9.18 of API spend, tests included.
- **Building Kober.** AI coding agents, including Claude Code, helped write the code, the docs and this README.
- **Not in the verdict.** Validators and the checker use no model. They compile and compare bytes.

## Docs

| | |
| --- | --- |
| Mechanism | [Checker](docs/checker.md), [tasks](docs/taskgen.md), [floor miner](docs/floor.md), [miners](docs/miners.md), [attacks](docs/attacks.md) |
| Testnet | [Record](docs/testnet-record.md), [setup](docs/testnet.md), [evidence](docs/testnet-evidence.md), [round 277 JSON](docs/testnet-opus-round.json), [rounds 271 and 272 JSON](docs/testnet-llm-round.json) |
| Development | [Dev container](docs/dev.md), [localnet](docs/localnet.md), [toolchain parity](docs/toolchain-parity.md), [judge page](web/README.md), [environment variables](.env.example) |

## Licence

MIT, see [LICENSE](LICENSE). Corpus code keeps its upstream licences, listed in [corpus/NOTICES.txt](corpus/NOTICES.txt).
