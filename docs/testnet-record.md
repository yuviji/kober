# Testnet record: Kober on NetUID 691

Every scored round on Bittensor testnet, newest first: 277, 272 and 271, then 122. File paths are from the repo root.

## Dec 21, 2026, evening: Claude Opus 5.6 miner, round 277 (times ET)

**Result: the first exact match and the first miner weight on 691.** UID 4 ran `--strategy claude`: a Ghidra draft
(radare2 with r2ghidra), then Claude Opus 5.6 through the Claude Code CLI on a subscription login, then local search.
It matched one private task byte for byte, and validator UID 2 gave it 0.2063% of its weight. Validator UID 3 judged
no paid answer from it, gave all its weight to UID 0, and paid no miner. Metered API spend: $0.00. Machine-readable record:
`docs/testnet-opus-round.json`. The match, re-checkable by anyone: `docs/testnet-match-277/`. The validators and
miners were stopped at ~21:46.

* **Round 277**: epoch start and issue block 8,713,495 (21:22), deadline block 8,713,720. Private pools `pool-v2d` and
  `pool-v3d`, fresh states. 47 answers judged (validator2's pool held 23 tasks, so UID 4 got 7 from it). UID 4's last
  answer was in at block 8,713,607, 113 blocks before the deadline.

| Miner | Validator | Tasks | Exact | m > 0.9 | Best m | Rejects | B | S | Weight |
| --- | --- | ---: | ---: | ---: | ---: | --- | ---: | ---: | ---: |
| UID 4 Claude Opus 5.6 | validator2 | 7 | **1** | 1 | **1.0** | none | 0.165078 | 0.016508 | **0.002063** |
| UID 4 Claude Opus 5.6 | validator3 | 8 | 0 | 0 | 0.8462 | none | 0 | 0 | 0 |
| UID 5 baseline | validator2 | 8 | 0 | 0 | 0.1068 | none | 0 | 0 | 0 |
| UID 5 baseline | validator3 | 8 | 0 | 0 | 0.2000 | none | 0 | 0 | 0 |
| UID 6 null | validator2 | 8 | 0 | 0 | 0 | 8 × compile_error | 0 | 0 | 0 |
| UID 6 null | validator3 | 8 | 0 | 0 | 0 | 8 × compile_error | 0 | 0 | 0 |

* **The match:** task `e2dffd6ef03faaac302f7e4a`, `-Os`, 270 instructions, answered on the model's third call after 238 s.
  `kober verify`, run again from the stored files, prints `MATCH`.
* **Most tasks never reached the model.** The provider's safety checks stopped 13 of UID 4's 15 tasks. The miner does
  not ask again; the public floor miner answered them, and none paid. The model worked on 2 tasks: 1 exact, and 1 at
  m = 0.4328. The 0.8462 in the table is a floor-miner answer.
* **Why the weight is small.** S = 0.1 × B after one round, and utilisation U = S / 8 (full utilisation needs eight miners
  at S = 1). UID 0 receives the unpaid share, 1 − U = 0.997937; no miner is paid for it.
* **Weights on chain** (timelocked commits, signed by the validators' hotkeys):

| Validator | Weights | Extrinsic | Extrinsic hash | Block hash | drand reveal round |
| --- | --- | --- | --- | --- | --- |
| UID 2 | `{0: 0.997937, 4: 0.002063}` | `8713569-0006` | `0x436f3f24489fb130e26e0a27a71e7501c0d19ea6cc5f017199c4e1c050aaa620` | `0x3e40f9f5095014318e4039006a9e09f2c8085c6c78289bc46e740a83c1ee4ee0` | 35035719 |
| UID 3 | `{0: 1.0}` | `8713608-0007` | `0xa37aba9415af8bebabccaa8c87e9fc3edca6b3f6fe0d5794aacf670a65a0fdb3` | `0x87fbb80dccff2dee40a89038b582b553f80113209894a13584f2c92f9e694191` | 35035721 |

* **Reveal (confirmed from chain events, `scripts/testnet/reveal_events.py`).** The epoch step came at block 8,713,855. The chain
  then opened both commits itself; no validator sent a reveal:
  * 8,713,860: `TimelockedWeightsRevealed(691, validator2)`; `Weights[691,2]` = `[(0, 65535), (4, 136)]`
  * 8,713,861: `TimelockedWeightsRevealed(691, validator3)`; `Weights[691,3]` = `[(0, 65535)]`

  The step at 8,713,855 ran before these weights were open, so its miner emission still went to UID 0. They first count at the
  next step (8,714,215). Whether UID 4 then receives emission was not checked.
* **Round 276**: both validators held `{0: 1.0}` (`8713266-0006`, `8713266-0007`) to become active callers again
  after the afternoon's idle time. No one was scored.
* **Round 272, checked later:** the chain revealed both commits at block 8,712,060, after the epoch step at 8,712,055.
* **Spend.** The miner process had no API key in its environment, and this strategy has no metered client.
* **Co-located caveat:** as before, the miners serve loopback axons on the validators' host, and one coldkey owns every UID
  that ran.
* **Pools:** `pool-v2d` and `pool-v3d` are used up.

## Dec 21, 2026: xAI Grok agent miner, rounds 271 and 272 (times ET)

**Result: the LLM miner did not get above the 0.9 pay line.** Two more full rounds were scored end to end on
691 with UID 4 running the xAI Grok agent miner (`--strategy agent`), UID 5 the baseline, UID 6 the null
miner, and both validators on fresh private pools. All 96 answers were judged by the pinned checker. UID 4
had 0 exact matches and 0 answers above m = 0.9. Each validator committed timelocked weights `{0: 1.0}`:
everything to UID 0, utilisation 0, no miner paid. Machine-readable record: `docs/testnet-llm-round.json`. The
validators and miners were stopped at ~15:48.

* **Season config.** F was measured at 0.0 on the full 200-task ungated set (`docs/taskgen.md`), giving the new
  config hash `11c16913…3a01`. Both validators committed it at startup (validator2 `8711282-0007`).
* **Round 271** (epoch start 8,711,335; `pool-v2b`/`pool-v3b`, last 24 tasks each). Grok
  `grok-4.20-0309-non-reasoning` ran 12 rounds per task from a floor-miner seed. UID 4's best m was 0.8995 and
  0.8969. These are the checker's length bound, not near misses: the candidates sit just outside the 10%
  instruction-count window. Baseline best 0.34; null 16 × compile_error. Weights committed at `8711408-0006`
  (v2) and `8711441-0006` (v3). **Revealed by the chain:** at block 8,711,735 nothing was pending, and
  `Weights[691,2]` = `Weights[691,3]` = `[(0, 65535)]`.
* **Round 272** (epoch start 8,711,695; new pools `pool-v2c`/`pool-v3c` from seed slots 12–14, fresh state
  `state-v2c`/`state-v3c`). The agent ranked candidates by the full edit similarity, ran 30 rounds, and handled
  only tasks of 350 instructions or fewer (larger ones went to the floor miner). UID 4's best m was 0.697.
  Weights committed at `8711753-0006` (v2) and `8711809-0006` (v3). They were still pending at block 8,711,813
  under `TimelockedWeightCommits[691][272]`, with drand `reveal_round` 35,028,520. The chain revealed both at block
  8,712,060 (checked that evening).
* **LLM spend: $9.18 of a $10 budget** (356 calls, 4.89M prompt and
  1.27M completion tokens). Round 271 cost $2.51 and round 272 $4.20. The rest went to local smoke tests and
  probes, including worst-case charges for calls that were cut or dropped. The cap was enforced in code before
  every request.
* **Ledger cap edits** (all within the $10 ceiling):
  * 9.5 → 5.5 during round 271, to save budget.
  * 5.5 → 9.5 before round 272, with `SpendLedger.set_cap`.
* **Not demonstrated:** a paid miner on 691. The honest reading is in `docs/miners.md` under "Measured".
* **Co-located caveat:** as on Dec 14, the miners serve loopback axons on the validators' host.

# Dec 13–14, 2026 PT: first scored round (round 122)

Network: Bittensor **testnet** only (`test`, `wss://test.finney.opentensor.ai:443`). Wallet: `kober-test`
(coldkey `5Chdxn6vb4PRPNjfy3g1MkdCB2pWKv3V8aomXAwZv36web4b`). Only public chain data is shown here (SS58
addresses, extrinsic ids). Keys, the pool seeds, the pools and the validator state are outside the repo;
they are never printed or committed.

**Result: one full scored round ran end to end on testnet (round 122, epoch start block 8,657,695).** Two
validators issued private pool tasks to three miners. The sandboxed checker (pinned GCC 13) judged 48
answers. Both validators committed timelocked weights, and the chain revealed them (see "Scored round").
No miner got above the 0.9 pay line (the floor miner's best was m = 0.8036), so each validator gave 100% of its
weight to UID 0, with utilisation 0, and no miner was paid. **Caveat:** the miners run on the validators' own host (loopback
axons) because no public miner host was available (see "Findings").

## Subnet 691: before and after

| | Before (block 8,657,323) | After (block 8,658,066) |
| --- | --- | --- |
| Owner coldkey | `5Chdxn6v…web4b` | same |
| Owner hotkey (UID 0, receives the unpaid share) | `5CPWXeAxPZHKTK1WfkmfsUdCnTpVTQkMoHJhV5Gc8KMij2ZD` | same |
| Start call | done: `SubtokenEnabled` true, `FirstEmissionBlockNumber` 8,614,114 | same (no tx needed) |
| Tempo | 360 | 360 (already set; no tx needed) |
| Commit-reveal | on, `RevealPeriodEpochs` 1 | same (already on; no tx needed) |
| `WeightsSetRateLimit` / `MinAllowedWeights` | 100 / 1 | same |
| `MaxAllowedUids` / `MaxAllowedValidators` | 256 / 64 | same |
| `ImmunityPeriod` / `ActivityCutoff` | 5000 / 5000 | same |
| Registration `Burn` | 0.0005 τ (= `MinBurn`); target 2 per interval | rose to 0.00115 τ with these registrations; back to 0.0005 τ by 8,658,066 |
| Neurons | 2: UID 0 `owner`, UID 1 `validator` (both stale: last weights 8,614,210 / 8,614,496) | 7 (below) |
| Validator permits | UID 0, 1 | UID 0, 1, 2, 3 (2 and 3 since the 8,657,695 epoch step) |
| Axons | none | UIDs 4, 5, 6 at `127.0.0.2:8091/8092/8093` |
| Weights (revealed) | UID 0 and 1: `[(0, 65535)]` (Dec 8) | UID 2 and 3 also `[(0, 65535)]` (round 122 reveal at 8,658,060 / 8,658,061) |
| Incentive / Dividends after the 8,658,055 step | all 0 | Incentive `[65535, 0, 0, 0, 0, 0, 0]` (all to UID 0, no miner paid); Dividends `[0, 0, 34056, 31478, 0, 0, 0]` |
| Validator alpha stake | — | `validator2` 63.38 α, `validator3` 58.58 α (30.8 / 28.5 α staked, plus dividends) |
| Coldkey free balance | 69.555786623 τ | 69.342378812 τ |

Both columns come from `scripts/testnet/snapshot.py` (read-only).

## Hotkeys and UIDs (all under `kober-test`)

| UID | Hotkey name | SS58 | Role | Registered (block-ext) |
| --- | --- | --- | --- | --- |
| 0 | (owner) | `5CPWXeAxPZHKTK1WfkmfsUdCnTpVTQkMoHJhV5Gc8KMij2ZD` | subnet owner; receives the unpaid share | 8614106 (Dec 8) |
| 1 | `validator` | `5FuvusGzqBdYfBefu4ferpjN6YC378pgt4bMPryMYMff4CP1` | old validator, not running | 8614138 (Dec 8) |
| 2 | `validator2` | `5EL3YJ71v3c86uDbW1ekyFg3KyiQbVZNig3mTGHiRwSfZRDF` | validator | 8657338-0008 |
| 3 | `validator3` | `5H6yjtZEmyPoo3FcVpc294rJR2YV7X7gHRf1hxDeZSsXgbZ4` | validator | 8657343-0007 |
| 4 | `miner-floor` | `5GnDgboHCpLc9MYYQhS6L7Myj38q3G1cW6b94h2Tjby85UBy` | public reference (floor) miner: retrieval + bounded permuter | 8657380-0009 |
| 5 | `miner-base` | `5DvrSoEUFHdnC74TCeW9vgdm441sqpumx1SX8V6apvghvGej` | baseline miner: leaf patterns + corpus retrieval | 8657384-0008 |
| 6 | `miner-null` | `5CvkexWT9M3krs7zBMB9xFexi9QSY22GascqnHBeBR6Qaph7` | contrast miner: answers text that is not C | 8657388-0008 |

## Every transaction

Coldkey-paid txs (sent and logged by `scripts/testnet/tx.py`):

| Block-ext | Call | Result | Coldkey cost (τ) |
| --- | --- | --- | --- |
| 8657338-0008 | burned_register `validator2` → UID 2 (burn 0.0005) | Success | 0.001703 |
| 8657343-0007 | burned_register `validator3` → UID 3 (burn 0.000626) | Success | 0.001827 |
| 8657347-0006 | add_stake_limit 0.1 τ → `validator2` (5% tolerance) | **Failed: slippage too high** (fee only) | 0.000869 |
| 8657350-0010 | add_stake_limit 0.1 τ → `validator3` (5% tolerance) | **Failed: slippage too high** (fee only) | 0.000869 |
| 8657354-0006 | add_stake_limit 0.1 τ → `validator2` (20% tolerance); hash `0x8f3f7e13…b89233e` | Success (the SDK lost its connection while waiting for finalization; found by scanning the blocks) | 0.100869 |
| 8657376-0007 | add_stake_limit 0.1 τ → `validator3` (20% tolerance) | Success | 0.100869 |
| 8657380-0009 | burned_register `miner-floor` → UID 4 (burn 0.000735) | Success | 0.001935 |
| 8657384-0008 | burned_register `miner-base` → UID 5 (burn 0.000919) | Success | 0.002118 |
| 8657388-0008 | burned_register `miner-null` → UID 6 (burn 0.001149) | Success | 0.002347 |

Hotkey-signed txs (no coldkey cost):

| Block-ext | Signer | Call | Result |
| --- | --- | --- | --- |
| (rejected, no fee) | UIDs 4–6 | serve_axon `127.0.0.1:809x` | Refused by the chain: "invalid IP address" (the chain rejects 127.0.0.1) |
| axon block 8657463 / 8657464 / 8657463 | UIDs 4 / 5 / 6 | serve_axon `127.0.0.2:8091/8092/8093` | Success (the `Axons` storage records these blocks) |
| 8657680-0007 / 8657680-0008 | validator2 / validator3 | `Commitments.set_commitment` `kober:cfg:aaf762f3bbd997f217e496276e6be3c75b589be054aeac04287f32bf8c715800` (Season 1 config hash with the checker pin) | Success |
| 8657683-0007 / 8657683-0008 | validator2 / validator3 | round 121 timelocked weights `{0: 1.0}`, held ("not an active validator yet": no permit before the 8657695 step) | Success; the chain revealed both just after 8657695 (`Weights[691,2]` = `Weights[691,3]` = `[(0, 65535)]` at block 8657716) |
| 8657784-0008 / 8657784-0007 | validator2 / validator3 | **round 122 scored** timelocked weights `{0: 1.0}` | Success; reveal below |
| 8658056-0006 | validator3 | round 123 held `{0: 1.0}` ("no tasks issued": its pool was drained by round 122) | Success |
| 8658064-0006 | validator2 | round 123 scored `{0: 1.0}`: its last 7 pool tasks went to UID 6 (null, 7 × compile_error, B = 0); UIDs 4 and 5 not scored (no tasks left) | Success |

**testTAO spent: 0.213408 τ** (69.555786623 → 69.342378812 free, unchanged through block 8,658,066). Of that,
0.2 τ is stake, now held as alpha on `validator2` (30.82 α) and `validator3` (28.49 α). Registration costs (`Burn`) plus fees came to
≈0.0134 τ.

## The scored round (round 122)

* Epoch start 8,657,695 (the epoch step that also granted UIDs 2 and 3 their permits). Both validators issued
  at block 8,657,695: 8 private pool tasks to each of the 3 serving miners. Answers were due by block 8,657,920.
  Each validator drew from its **own** private pool, generated from its own 32-byte seed, so 48 distinct tasks
  went out.
* The miners answered by block 8,657,743. The validators judged every answer with `--checker kober`
  (allow-list, bubblewrap sandbox, pinned GCC 13.3.0-16; checker
  `kober-checker/0.1.0+py3.13+gcc-13.3.0-16-x86_64-linux-gnu+2d48eb2fa7e9+38f770e09f5d`) and scored the round at
  00:31:37 PT.

| Miner | Validator | Tasks | Exact | Best m | Mean m | Rejects | B (batch score) |
| --- | --- | ---: | ---: | ---: | ---: | --- | ---: |
| UID 4 floor | validator2 | 8 | 0 | 0.6567 | 0.4251 | none | 0 |
| UID 4 floor | validator3 | 8 | 0 | 0.8036 | 0.3937 | none | 0 |
| UID 5 baseline | validator2 | 8 | 0 | 0.2194 | 0.0792 | none | 0 |
| UID 5 baseline | validator3 | 8 | 0 | 0.1673 | 0.0835 | none | 0 |
| UID 6 null | validator2 | 8 | 0 | 0 | 0 | 8 × compile_error | 0 |
| UID 6 null | validator3 | 8 | 0 | 0 | 0 | 8 × compile_error | 0 |

  Pay needs an exact match (1.0) or m strictly above 0.9: near-miss credit is `0.2 * ((m - 0.9) / 0.1)^2`, which is 0 at
  m = 0.9. The floor miner's best answer was
  0.8036 on an O0 task with 784 instructions. Every verdict record carries `"colocated": true`.
* Weights. Both validators computed `{0: 1.0}` (utilisation 0: no miner earned, so UID 0 received all
  the weight). Each committed with a timelocked commit at **8657784** (validator2 `8657784-0008`, validator3
  `8657784-0007`). At block 8,657,788 the chain held both under `TimelockedWeightCommits[691][epoch 122]`
  with drand `reveal_round` 34812500.
* **Reveal (confirmed by read-only chain queries after the fact).**
  The epoch step came at 8,658,055 (`IncentiveAlphaEmittedToMiners {netuid 691, emissions [147.6 α, 0, 0, 0, 0, 0, 0]}`).
  The chain then revealed the commits itself; no validator sent a reveal:
  * 8,658,060: `TimelockedWeightsRevealed(691, validator3)` and `WeightsSet(691, uid 3)`
  * 8,658,061: `TimelockedWeightsRevealed(691, validator2)` and `WeightsSet(691, uid 2)`

  `TimelockedWeightCommits[691][122]` went 2 → 1 → 0 across those two blocks. Afterwards
  `Weights[691,2]` = `Weights[691,3]` = `[(0, 65535)]` (100% to UID 0), `Incentive` = `[65535, 0, 0, 0, 0, 0, 0]`,
  `Dividends` = `[0, 0, 34056, 31478, 0, 0, 0]`, and miner emission is 0.
* **Miners who earned: none.** That outcome is honest. The floor miner reached m = 0.8036 against a 0.9 pay line;
  the baseline and null miners were far below it.

Records: each validator keeps its own `weights.jsonl` and `verdicts.jsonl` (task ids, digests, verdicts; no sources and
no secrets). The raw run logs are not in the repo. `web/data/testnet.json` is built from them by
`web/scripts/make_testnet.py`, which checks the numbers of this round against this page.

## What ran where, and how to start and stop it

Everything ran on one Linux host, in tmux sessions named `kober-*`:

| Session | Process |
| --- | --- |
| `kober-validator-v2` | `kober_subnet.validator --hotkey validator2 --task-source pool --checker kober --colocated-miner ×3` |
| `kober-validator-v3` | same with `validator3` and its own pool and state |
| `kober-miner-floor` / `kober-miner-base` / `kober-miner-null` | `kober_subnet.miner --strategy floor/baseline/null --ip 127.0.0.2 --port 8091/8092/8093` |

* Start: `scripts/testnet/start-miners.sh`, then `scripts/testnet/start-validators.sh`.
* Stop everything: `scripts/testnet/stop-all.sh` (kills only `kober-*` tmux sessions). To stop one:
  `tmux kill-session -t kober-validator-v2`.
* Miners need `KOBER_MINER_ARGS="--active-tempos 400"` when the validators have been idle for days.
* The first pools were small (validator2 31 tasks, validator3 24) so that they would be ready in time for the
  epoch at 8,657,695. Both were drained by round 123. A validator with no tasks left holds `{0: 1.0}` every round,
  which keeps it active.
* `scripts/testnet/refill-pools.sh` generates a new pool from the next slots of a validator's own seed, then restarts
  that validator on it with a fresh state dir: the ledger refuses a pool whose contents changed.
* Validator start options: `KOBER_POOL_TAG=b` selects `pool-v2b` / `state-v2b`, and `KOBER_ONLY=v2` starts a
  single validator.

## Code added for round 122

* `subnet/kober_subnet/miners/floor.py`: the public reference miner (`kober.floor`, published budget) as a neuron strategy.
* The baseline and scripted-LLM strategies, plus the strategy loader.
  The LLM strategy was **not** run, and no paid API was called.
* Validator `--colocated-miner HOTKEY` (repeatable). A named miner on the validator's own host may publish a
  loopback axon (127.0.0.0/8). Only the named hotkeys get this, and only on loopback. Verdict records get
  `colocated: true`, weights records list `colocated_miners`, and the validator warns at startup. Test:
  `tests/subnet/test_colocated.py`. `tests/subnet`: 284 passed, 40 skipped.
* `scripts/testnet/`: `snapshot.py` (read-only), `tx.py` (hotkeys with the mnemonic discarded, burned
  register, stake; every tx logged), and the start and stop scripts.

## Findings

1. **No public miner host.** The miners were co-located with the validators,
   on loopback. The round shows that the protocol, the checker and the on-chain scoring work end to end. It
   does not show third-party miners reaching a validator over the internet.
2. The chain rejects `127.0.0.1` as an axon IP but accepted `127.0.0.2`.
3. The first stake attempts failed on slippage. The pool holds only 2.44 τ, so 0.1 τ moves the price by more
   than 5%; the stakes went through at 20% tolerance.
4. HTTP 401 on one answer poll per validator. A miner busy with CPU-bound solves read the signed request after
   its freshness window. The next poll succeeded and no answer was lost.
5. The Season config committed for this round still carried the placeholder floor. F was measured later, and the new
   config was committed before round 271.
6. Round 122 had no miner over the pay line, so all miner emission went to UID 0 and no miner was paid.
   This matches the known floor quality (permuter best ≈ 0.55–0.80 against 0.9).
