# Kober localnet: evidence

What was measured on the localnet, newest first. How to run it:
[localnet.md](localnet.md). Every log excerpt is copied from the validator's
and miners' logs (`~/.kober-localnet/logs/`), its `verdicts.jsonl` and
`weights.jsonl`, or `btcli`. Nothing here decompiles anything: the miner
earning weight is the dev oracle (see localnet.md).

## After the upkeep fixes: public-axon filter, miner replay guard (Dec 7)

Run 47791206631 of the `localnet` workflow, on a native x86-64
runner at head 092b756: fresh genesis, bootstrap, the validator started with
`--allow-private-axons` (the runner's miners sit on a private address) and four
dev miners, 19 rounds. Green. From its artifact (`summary.json`, `replay.txt`).

```
round 2 scored weights {0: 0.987671, 2: 0.00699, 5: 0.00534}
round 19 scored weights {0: 0.8029, 2: 0.1119, 5: 0.0852} U=0.1971 -> success=True Success (59.4s)
```

- Round 1: not an active validator yet, all weight to UID 0. Rounds 2
  to 19 scored, 32 verdict lines each, 576 in all, 0 duplicate
  (round, hotkey, task_id), 0 lines naming another chain, 0 watchdog exits,
  0 supervisor restarts.
- Per round: 23 `judged`, 8 `judged:compile_error`, 1 `judged:late`. Replay
  of the stored sources: 558 re-checked identical, 18 late (source kept), 576
  signatures verified.
- Batch score, round 19: uid 2 (dev oracle) 1.0, uid 3 (near-miss stub)
  0.04567, uid 4 (null) 0.0, uid 5 (slow oracle) 0.896551. Running scores
  moved the validator's weight on UID 0 (the unpaid share) from 0.987671 to 0.802895 and uid 2 from
  0.00699 to 0.111887, uid 5 from 0.00534 to 0.085218.

## The owner hotkey as a validator

Dec 6, 11:18 to 11:40 PM PT, on a scratch chain: a second node from the same
arm64 image (`sha256:485bfb12...1c16`, the testnet tag) on port 9955 with its
own state and throwaway wallets, run by `bootstrap.sh` with `HOME` pointing
elsewhere, so the live chain on 9944 was not touched. Netuid 2, tempo 360,
miners uid 2 (`echo_oracle`), 3 (`llm_stub`) and 4 (`null`). The question:
UID 0 receives the unpaid share and is the owner hotkey, so if that hotkey runs
the Kober validator, the unpaid share is a weight on its own UID. Does the chain count it?

**The owner hotkey alone.** The validator hotkey's stake was removed, so the
owner hotkey (uid 0, 500 TAO staked) was the only validator. It ran
`kober_subnet.validator --wallet kober-local-owner`, passed its own caller
check at once, and scored every round from round 8.

| Weights set (round) | uid 0 (unpaid share) | uid 2 | Metagraph incentive (block) | uid 0 | uid 2 |
| --- | --- | --- | --- | --- | --- |
| round 10 | 0.970921 | 0.029079 | block 2474 | 0.970916 | 0.029068 |
| round 13 | 0.944926 | 0.055074 | block 3495 | 0.944915 | 0.055070 |

Incentive equals the owner's vector, the unpaid share included, to within u16
quantization. On this runtime the chain does not mask a validator's weight
on its own UID, so routing the unpaid share to UID 0 works with the owner as the validator. Had it
been masked, uid 0 would have had 0 incentive and uid 2 all of it.

**The owner hotkey and a second validator.** Both validators then ran the
new code (config hash `56886209...a5d9`, committed by both). The second
validator was first refused by the miners: its 24.6 alpha had fallen below 1%
of the eligible stake, because the owner hotkey's stake grows every tempo by
the owner cut plus nearly all validator dividends (1,494 alpha at block 2474,
3,395 at block 5545). Restaked to 146.5 alpha, it scored rounds 18 to 20. At
block 5545 the epoch had run on both validators' round 19 sets:

```
on chain (btcli query weights)   uid 0 (owner)      {0: 0.908442, 2: 0.091558}   (round 20, set after the epoch)
                                 uid 1 (validator)  {0: 0.970918, 2: 0.029082}
round 19 sets                    owner              {0: 0.912162, 2: 0.087838}
                                 validator          {0: 0.981579, 2: 0.018421}
metagraph at block 5545          consensus          {0: 0.912154, 2: 0.087831}
                                 incentive          {0: 0.915053, 2: 0.084932}
                                 dividends          owner 0.976654, validator 0.023331
```

Consensus follows the owner's set, which holds 96% of the stake. Incentive
is the stake-weighted mix of the two sets after clipping (3,395 x owner +
156 x validator gives 0.91495 and 0.08505). The second validator's lower
weight on uid 2 is its own running score warming up from 0, not a
disagreement. 384 verdict lines across both validators, all `judged`, none
needing a settle check.

**Recommendation for testnet.** Run the Kober validator on the owner hotkey
from registration. Its weight on UID 0 counts, it sets weights from
the first epoch, so it is never the silent stake that clips every miner to 0
for the first 5,000 blocks, and it is a second validator for proposal 4.7's
cross-validator checks. The cost: the owner hotkey quickly holds most of the
stake, so Yuma consensus follows it, and any other validator needs at least
1% of the eligible stake to pass the miners' caller gate. The fallback is to
register early and accept about 17 hours of zero miner incentive.

## Live run on the Mac, native arm64 (Dec 6, 10:36 to 10:53 PM PT)

The same chain as the Mac container runs below (state carried in its
volume), resumed by the official image's arm64 node (`sha256:485bfb12...1c16`)
in a native arm64 container at commit 3690480, with the dev checker on the
x86-64 cross compiler. Captured by `scripts/localnet/evidence.py 10 2700 48`.

```
round 48: block 16368 is 296 blocks into the epoch (limit 120); not scoring it
round 48: joined too late; setting weights from the running scores, scoring no one
round 48 held weights {0: 0.8117, 2: 0.1118, 5: 0.0765} U=0.1883 -> success=True Success (0.3s)
round 49: epoch start 16432, issue at block 16435, 4 miners (4 serving), burn uid 0, answers due by block 16657
round 49 scored weights {0: 0.8067, 2: 0.1137, 5: 0.0795} U=0.1933 -> success=True Success (59.8s)
...
round 58 scored weights {0: 0.7819, 2: 0.1256, 5: 0.0925} ...
```

- Round 48, joined mid-epoch, held the weights of round 47 instead of being
  skipped with no set. Rounds 49 to 58 were scored, each issued 3 to 8 blocks
  into its epoch: 320 verdict lines, 0 duplicates, every deadline
  `LastEpochBlock + 225`, no watchdog exit, no supervisor restart.
- **Weights on chain vs the log**, after round 58: chain
  `{"0": 0.781929, "2": 0.125567, "5": 0.092505}`, logged
  `{"0": 0.781926, "2": 0.125565, "5": 0.092509}`.
- **Incentive follows the weights** on this chain: at block 19925 the
  metagraph has uid 0 (unpaid share) 0.783429, uid 2 0.12462, uid 5 0.09192, against
  round 57's set of 0.783442, 0.124624, 0.091934 (the epoch at 19672 ran on
  it); the validator has dividends 1.0. The owner hotkey's `last_update` is
  543, far outside the activity cutoff of 5,000 blocks, which is the
  difference from the fresh runner chain below.
- **Replay** of rounds 47 to 58 (352 lines): 310 re-checked identical, 11
  late, 352 signatures verified, and 31 lines flagged: every one is a round
  47 line judged by the native x86-64 GCC, and the only difference is the
  `checker_version` string (`gcc-13` vs `x86_64-linux-gnu-gcc-13`, both
  Debian 13.3.0-16). `exact`, `m`, the reject reason and every hash agree: the
  cross compiler reproduces the native verdicts.
- **Relay probe**: miner1 (a permit and 748 alpha from its incentive, serving
  an axon) gets 403 on tasks and answers. The gate trusts only the validator;
  it would trust miner1 too if it dropped its axon and set weights, which is
  the second-hotkey relay in [attacks.md](attacks.md).

## Live run on a native x86-64 runner (Dec 6, 10:05 to 10:24 PM PT)

The `localnet` workflow, run 47761075780 at commit 8cb6527: fresh genesis,
bootstrap, the validator and four dev miners, until 10 rounds were scored.
From its artifact (`summary.json`, `chain.json`, `replay.txt`, `relay.txt`,
the logs, and the validator's state directory `0x2c747cf1-2-166/`).

```
round 2: not an active validator yet (miners would refuse its tasks); setting weights from the running scores, scoring no one
round 2 held weights {0: 1.0} U=0.0000 -> success=False abandoned (0.2s)
round 3: epoch start 545, issue at block 553, 4 miners (4 serving), burn uid 0, answers due by block 770
round 3 scored weights {0: 0.9888, 2: 0.0075, 5: 0.0037} U=0.0112 -> success=True Success (59.2s)
...
round 12: epoch start 3785, issue at block 3791, 4 miners (4 serving), burn uid 0, answers due by block 4010
round 12 scored weights {0: 0.8518, 2: 0.0841, 5: 0.064} U=0.1482 -> success=True Success
```

- Round 2: the new validator had no permit yet, so it scored no one instead
  of issuing batches miners would refuse. Its set of all weight on UID 0 failed (the log
  then dropped the chain's reason; it now keeps it). It got its permit at the
  next epoch and scored rounds 3 to 12, every one issued 6 to 8 blocks into
  its epoch, with no watchdog exit and no supervisor restart.
- 320 verdict lines (32 per round), **0 duplicate (round, hotkey, task_id)**,
  every line naming the chain directory, every round's deadline
  `LastEpochBlock + 225`.
- Per round: the dev oracle 8 exact, the near-miss stub 8 judged misses, the
  null miner 8 `compile_error`, the slow miner 7 exact and 1 `late` (round
  12: task `64face186dbec` released at block 3910 and held at 3911, deadline
  4010, exact; task `cec510245c42c` released at 4020, `late`).
- **Weights on chain vs the log**, after round 12's set: `btcli query weights`
  `{"1": {"0": 0.851845, "2": 0.084112, "5": 0.064043}}`; logged
  `{"0": 0.851838, "2": 0.084115, "5": 0.064046}` (u16 quantization).
- **Replay** of rounds 3 to 12: 320 lines, 310 re-checked identical, 10 late
  with their source kept, 320 miner signatures verified, 0 mismatches.
- **Relay probe**: miner1, serving an axon, gets 403 on tasks and on answers;
  the gate trusts only the validator (`5GrwStrz`).
- **Incentive was 0 for every uid** at block 4044. The owner hotkey (uid 0,
  which receives the unpaid share) holds a validator permit and 2,629 alpha against the
  validator's 1,248, and has set no weights; its `last_update` is its
  registration block 166, still inside the subnet's activity cutoff, so it
  counts as an active validator voting 0 for every miner, and Yuma's
  consensus clips every miner to 0 (an explanation the second run bears out).
  On testnet this means: right after registration the owner hotkey must set
  weights too (or hold less stake than the validators), or miners earn
  nothing until the cutoff passes, which is 5,000 blocks (about 17 hours at
  12 s).

**Second runner run, 18 rounds** (run 47763540429 at commit b1c85d7, Dec 6,
10:24 to 10:53 PM PT): round 2 held; its set of all weight on UID 0 failed with the
chain's reason now logged, `The caller is setting non-self weights or a
service without being a permitted validator.` Rounds 3 to 20 were scored,
each issued 5 to 14 blocks into its epoch: 576 verdict lines, 0 duplicates,
every deadline `LastEpochBlock + 225`, no watchdog exit or restart. Replay:
558 re-checked identical, 18 late, 576 signatures verified, 0 mismatches.
After round 20's set, chain `{"0": 0.807151, "2": 0.113938, "5": 0.078911}`
vs logged `{"0": 0.807159, "2": 0.113934, "5": 0.078907}`. At block 6953,
past the owner's registration block 181 plus the 5,000-block activity
cutoff, the metagraph's incentive is uid 0 0.810346, uid 2 0.111162, uid 5
0.078477, matching round 19's set (0.810351, 0.111165, 0.078484), and the
validator has dividends 1.0.

**Restart of a stalled validator on the Mac container (Dec 6, 9:55 PM PT).**
The validator stalled by the stuck compile child (below) was stopped and
restarted on the fixed code against the same chain. It moved its state into
the chain directory `0x2c747cf1-2-543/`, committed the new config hash
(`kober:cfg:3e12b15f...28ab`, extrinsic `15531-0002`), found itself outside
the miners' active window (last weight set 6,800 blocks earlier), and held:

```
moved this chain's state from /home/dev/.kober-localnet/validator into /home/dev/.kober-localnet/validator/0x2c747cf1-2-543
round 46: not an active validator yet (miners would refuse its tasks); setting weights from the running scores, scoring no one
round 46 held weights {0: 0.8155, 2: 0.1088, 5: 0.0757} U=0.1845 -> success=True Success (0.2s)
round 47: epoch start 15712, issue at block 15786, 4 miners (4 serving), burn uid 0, answers due by block 15937
round 47 scored weights {0: 0.8117, 2: 0.1118, 5: 0.0765} U=0.1883 -> success=True Success (58.3s)
```

Round 46 set the same weights as round 27, the last before the stall, so no
miner lost its running score to the outage; round 47 scored as usual. (The
Mac container was then shut down; later runs are on the x86-64 runner.)

## A stuck compile child hung a round (Dec 6, late evening PT)

At round 28 the validator stopped: no rounds and no weight sets for six
epochs, while the restart loop saw a live process. A child it had forked to
run gcc was asleep in `futex_wait_queue` as a copy of the validator, two
gcc-13 zombies beside it; it never reached exec. The dev checker set compile
rlimits with `preexec_fn`, which runs Python in the child between fork and
exec, and the validator compiles from a thread pool: a lock another thread
held at fork time is never released in the child. `subprocess.Popen` waits for
the exec status before any timeout applies, so the round never returned.

Fixed three ways: the limits now come from `prlimit` in the child's argv
(`dev/gcc.py`; no Python runs between fork and exec); a watchdog exits the
validator when the chain is two epochs past the last round started or
finished, and a thread exits it if the event loop stops; and `stop.sh` now
kills whatever is left in a neuron's process group (the stuck child had its
signals blocked and survived TERM). `test_200_checks_across_8_threads_never_hang`
runs 200 dev checks on 8 threads with a per-check time limit.

## The answer window, live on the Mac container (Dec 6, 8:54 to 9:13 PM PT)

Fresh genesis in the container (`container.sh up`, `start.sh`,
`bootstrap.sh`, `run-neurons.sh`). Validator log lines (`round 9` is the
fresh validator's first round, refused by every miner until its first weight
set; rounds 6 to 8 and 13 were joined mid-epoch and skipped):

```
round 9: epoch start 2032, issue at block 2059, 4 miners (4 serving), burn uid 0, answers due by block 2257
5EnALk2p refused the batch: HTTP 403            (104 refusals: 4 miners, the batch re-sent every tick)
round 9 weights {0: 1.0} U=0.0000 -> success=True Success (57.6s)
round 10: epoch start 2392, issue at block 2416, 4 miners (4 serving), burn uid 0, answers due by block 2617
round 10 weights {0: 0.989, 2: 0.0076, 5: 0.0035} U=0.0110 -> success=True Success (61.2s)
round 14: epoch start 3832, issue at block 3872, 4 miners (4 serving), burn uid 0, answers due by block 4057
5GNARLg6 unreachable for the batch: ClientConnectorError      (miner4 restarting; re-sent each tick until the deadline)
round 14 weights {0: 0.9583, 2: 0.0351, 5: 0.0066} U=0.0417 -> success=True Success (57.8s)
round 15: epoch start 4192, issue at block 4236, 4 miners (4 serving), burn uid 0, answers due by block 4417
round 15 weights {0: 0.9389, 2: 0.0457, 5: 0.0154} U=0.0611 -> success=True Success (59.1s)
round 16: epoch start 4552, issue at block 4593, 4 miners (4 serving), burn uid 0, answers due by block 4777
round 16 weights {0: 0.9213, 2: 0.0546, 5: 0.0241} U=0.0787 -> success=True Success (59.2s)
```

(A first round like round 9 now holds the weights instead of issuing; see
the live stretch above.)

**The slow miner, round 15** (miner4, `--answer-offsets=-100,10`):

```
miner4: task da6e23994c0ff held until block 4317 (deadline 4417) ... released at block 4317
miner4: task f1fe5b654f21f held until block 4427 (deadline 4417) ... released at block 4427
```

Its verdict lines (abridged):

```
{"answer_block":4324,"deadline_block":4417,"exact":true,"reject_reason":null,"status":"judged","s":1.0,
 "task_id":"da6e23994c0ff","uid":5,"w":6.928203,"response_sha256":"27717110...b7","source_sha256":"f9cbe3ba...ea",...}
{"answer_block":4433,"deadline_block":4417,"exact":false,"reject_reason":"late","status":"judged","s":0.0,
 "task_id":"f1fe5b654f21f","uid":5,"w":4.0,"response_sha256":"84a56819...2d","source_sha256":"32932e27...0f",...}
```

The answer released 100 blocks before the deadline was held by the validator
at 4324 and scored a match; the one released 10 blocks after it was received
at 4433 and logged `late`, with its source and signed response stored. The
other six tasks were answered at block 4244. B = 0.894534 for uid 5 that
round. The weights were set at block 4434 (extrinsic `4434-0002`), after the
deadline:

```
{"round":15,"epoch_start_block":4192,"block":4236,"deadline_block":4417,"verdict_lines":32,"errors":{},
 "batch":{"2":1.0,"3":0.023718,"4":0.0,"5":0.894534},"running":{"2":0.3439,"3":0.008514,"4":0.0,"5":0.220701},
 "weights":{"0":0.938868,"2":0.045711,"5":0.01542},"extrinsic":"4434-0002"}
```

On chain after round 16's set (`btcli query weights --netuid 2 --json`):
`{"1":{"0":0.921315,"2":0.054631,"5":0.024054}}`; the log has
`{"0":0.921306,"2":0.054636,"5":0.024058}` (u16 quantization).

Over rounds 9 to 25 that run wrote 480 verdict lines with no duplicate
(round, hotkey, task_id), and every round's `deadline_block` equalled
`LastEpochBlock + 225`. A replay of rounds 10 to 27 (512 lines) re-checked
489 answers identically, accepted 13 late and 10 `no_answer` lines without a
compile, and verified 502 miner signatures, with 0 mismatches.

## Weights on chain from real verdicts (Linux host, Dec 6, 8:58 to 9:05 PM PT)

An earlier run on a Linux x86-64 host (that chain no longer exists; its
verdict lines predate `status` and `response_sha256`).

Config hash committed at validator startup (`Commitments.set_commitment`,
signed by the validator hotkey, extrinsic `15013-0002`), equal to that
revision's `SEASON_1.commitment_payload()`:

```
$ btcli query commitment --netuid 2 --hotkey 5DsiRWjXMCjzNSbapEcyaNnC1rAVvhF6X9yFaEPFhCmd4rx4 --json
{ "block": 15013,
  "data": "kober:cfg:09928be96a585d44c1931be3d39e1173cd982852d5b62f8d631409db34a411c4", ... }
```

Rounds as the validator logged them (each issued at the epoch block, all
three miners answered within 2 blocks):

```
round 44 at block 15271: 3 miners, burn uid 0, answers due by block 15496
round 44 weights {0: 0.9816, 2: 0.0184} U=0.0184 -> success=True Success (0.8s)
round 45 at block 15632: 3 miners, burn uid 0, answers due by block 15857
round 45 weights {0: 0.9709, 2: 0.0291} U=0.0291 -> success=True Success (3.1s)
round 46 at block 15994: 3 miners, burn uid 0, answers due by block 16219
round 46 weights {0: 0.9613, 2: 0.0387} U=0.0387 -> success=True Success (0.9s)
round 47 at block 16351: 3 miners, burn uid 0, answers due by block 16576
round 47 weights {0: 0.9527, 2: 0.0473} U=0.0473 -> success=True Success (0.8s)
```

Verdict lines, round 46, one per miner:

```
{"answer_block":15996,"checker_version":"dev-gcc-exact/0.1 (gcc-13 (Debian 13.3.0-16) 13.3.0)","deadline_block":16219,
 "exact":true,"flags":["-std=c11","-nostdinc","-fno-asynchronous-unwind-tables","-fno-stack-protector","-c","-O1"],
 "hotkey":"5F1ao9oV...","instruction_count":12,"m":1.0,"object_sha256":"fba09306...f8ef998d","reject_reason":null,
 "round":46,"s":1.0,"source_sha256":"49ece755...c0198874c","task_id":"58bd7c2056a02e","tier":"O1","uid":2,"w":3.464102,...}
{"answer_block":15996,...,"exact":false,"hotkey":"5Hj6arpx...","instruction_count":15,"m":0.933333,
 "object_sha256":"6b1253b7...6f65ae7f","reject_reason":null,"round":46,"s":0.022222,
 "source_sha256":"ea6618bd...4edcef1","task_id":"486c9f36be362e","tier":"O2","uid":3,"w":5.809475,...}
{"answer_block":15996,...,"exact":false,"hotkey":"5FTwNEqT...","instruction_count":16,"m":0.0,
 "object_sha256":"5895cc9d...232aba95","reject_reason":"compile_error","round":46,"s":0.0,
 "source_sha256":"86fee1cc...bf87fcb","task_id":"9615dd1428c02e","tier":"O1","uid":4,"w":4.0,...}
```

The weight vector the validator set, round 46:

```
{"batch":{"2":1.0,"3":0.041551,"4":0.0},"block":15994,"burn_uid":0,"config_hash":"09928be9...","deadline_block":16219,
 "event":"set_weights","extrinsic":"15998-0002","q":{"2":0.2939,"3":0.0,"4":0.0},"round":46,
 "running":{"2":0.3439,"3":0.011286,"4":0.0},"success":true,"utilisation":0.038671,
 "weights":{"0":0.961329,"2":0.038671}}
```

Check: S = 0.3439 (= 1 - 0.9^4, four rounds since the reset), q = S - 0.05 =
0.2939, U = q / 7.6 = 0.038671. The one miner above the floor gets all of U;
UID 0 receives the unpaid share, 1 - U. The near-miss stub (S = 0.011) stays under
the floor and earns nothing.

On chain, after round 46's set and before round 47's:

```
$ btcli query weights --netuid 2 --json
{ "1": { "0": 0.96133253142832, "2": 0.03866746857168004 } }
```

Metagraph after the epoch at block 16351 (which ran on round 46's weights):

```
uid 0  incentive 0.961318   (owner hotkey: unpaid share)
uid 1  dividends 1.0        (validator)
uid 2  incentive 0.038666   (echo_oracle, dev oracle)
uid 3  incentive 0          (llm_stub)
uid 4  incentive 0          (null)
```

Yuma turned the validator's vector into incentive one for one (to u16
precision).

**UID 0 is not paid for its weight.** The metagraph lists an "emission" for uid 0, which reads
as if the owner were paid for that weight. On this localnet it was not. Across the epoch at
block 16351 (stake read at blocks 16350 and 16352):

| uid | listed emission | alpha stake change |
| --- | ---: | ---: |
| 0 (owner) | 141.89 | **+64.80** = the 18% owner cut of 360, nothing for the unpaid share |
| 1 (validator) | 147.60 | +147.60 |
| 2 (echo_oracle) | 5.71 | +5.71 |

Miner incentive routed to the subnet owner's own hotkey is recycled by the
chain (proposal 4.5 step 4).

Also on that host: with the validator and miners running, the node was killed
and restarted 21 s later (same chain state). The validator logged
`Connection to ws://127.0.0.1:9944 lost ... reconnecting`, retried every 2 to
10 s, reconnected, and ran round 45 at block 15632 on the same process.

## The chain

- The chain repo moved from `opentensor/subtensor` to `RaoFoundation/subtensor`.
  Its GitHub releases ship only the runtime wasm and manifests, no node
  binary. The official route is the Docker image
  `ghcr.io/raofoundation/subtensor-localnet:<tag>`, which contains prebuilt
  `node-subtensor` binaries for the fast-blocks and normal runtimes.
- `scripts/localnet/fetch_node.py` reads that image straight from the ghcr.io
  registry API (anonymous pull token), fetches the linux/amd64 manifest **by
  digest**, checks that the manifest bytes hash to that digest and every layer
  to its manifest digest, and extracts only `target/`. About 70 MB, 4 to 14 s.
- Pinned: manifest
  `sha256:2f52022563f13a0e3912dc0c1b7f4588e353923e029e89acbaf3fcbd889faed6`
  (read from the `testnet` tag), node `4.0.0-dev-3efc1d78cd9`, runtime spec
  **499**, the spec testnet runs. A fresh fetch by digest gave a fast-runtime
  `node-subtensor` with sha256 `24c7eda6...71056281`, identical to the running
  one. A wrong digest fails (HTTP 404), and so does a tag passed as a digest.
- **One node, manual seal every 250 ms.** A single Aura node runs, but GRANDPA
  lags and MEV-shielded extrinsics never land: this SDK sends
  `burned_register` and stake swaps through the MEV shield, and in
  single-authority Aura the shield keystore runs ahead of the on-chain key
  (`node/src/dev_keystore.rs` upstream). The manual-seal path uses a fixed dev
  shield keystore, so shielded registrations and stakes work. Three nodes
  would cost about 3x the memory.
- Node memory: 0.6 to 1.0 GB RSS with the caches capped (`--db-cache 128
  --trie-cache-size 64MiB`); uncapped it grew past 1.2 GB within an hour.
- A fresh subnet gets tempo 10, which sits permanently inside the 10-block
  admin freeze window, so `alice.py sudo` opens the window, sets tempo 360 and
  closes it again. The subnet's display name `omron` is a default assigned by
  the dev chain.
- Epochs on runtime 499 are stateful (`next_epoch_start_block =
  LastEpochBlock + tempo`): successive `LastEpochBlock` values 8071, 8431,
  8791, 9151, 9511, 9871, 10231, a 360-block spacing, not the 361 of the older
  `(block + netuid + 1) % (tempo + 1)` formula. Reading the epoch from the
  chain makes either schedule right.
- From a clean `start.sh --purge` to a bootstrapped subnet: 208 s on the Linux
  host, 3 min 46 s in the Mac container.

**Under Rosetta** (an earlier amd64 container on the Mac; it now runs as a native arm64 container) (Docker VM: 8 GB, 10 CPUs) the fast-runtime node seals a
block every 250 ms as on Linux (40 blocks in 10 s), MEV-shielded
registrations and stakes land, and the node sits at 0.75 to 0.95 GB RSS. It
logs `Failed to lookup metadata for block` once per sealed block; blocks
import and finalize normally. Each round's 32 dev task compiles take longer
than on Linux, so the validator issues 24 to 80 blocks into the epoch;
`run-neurons.sh` passes `--max-issue-lag 120`. `--init` is required on the
container: with `sleep` as PID 1 the neurons' exited children stay zombies.

## Commit-reveal on localnet

Commit-reveal is on by default for a new subnet (`commit_reveal_weights_enabled:
true`, `commit_reveal_period: 1`), and the SDK's `SetWeights` then submits a
drand-timelocked commit. On this localnet the commits were accepted but never
revealed: the reveal needs drand pulses on chain, and the node's drand
offchain worker stalls (`Drand: HTTP Deadline Reached` 3,600+ times in under
two hours; its worker has a 1 s budget and fetches up to 50 rounds per block).

```
$ btcli query timelocked-weight-commits --netuid 2 --json
{'12': [{'hotkey': '5DsiRWjX...', 'commit_block': 3968, 'reveal_round': 34601749, 'reveals_at': '2026-12-07T01:56:51+00:00'}],
 '13': [{'hotkey': '5DsiRWjX...', 'commit_block': 4327, 'reveal_round': 34601779, 'reveals_at': '2026-12-07T01:58:21+00:00'}]}
$ btcli query weights --netuid 2 --json
{}
Drand.LastStoredRound 34599628 at block 4340   (2,100+ rounds behind the reveal rounds)
```

So `bootstrap.sh` turns commit-reveal off on the localnet
(`KOBER_LOCALNET_COMMIT_REVEAL=true` keeps it on). Testnet has a live drand
feed; commit-reveal stays on there and must be verified there, including when
`LastUpdate` moves (localnet.md, "Open items").

## Testnet facts (read-only, no wallet, no transaction)

**Weight limits.** The design sometimes puts all weight on one UID (UID 0, when no miner is paid),
so the subnet's `max_weights_limit` and `min_allowed_weights` must allow
`{0: 1.0}`. Read from testnet Dec 6, 2026, about 8:30 PM PT, block
8,605,657, spec 499, across all 682 subnets:

| (`MaxWeightsLimit`, `MinAllowedWeights`) | subnets |
| --- | ---: |
| (65535, 1) | 669 |
| (1000, 1024) | 7 |
| (65535, 8) | 2 |
| (511, 64), (65535, 5), (65535, 100), (65535, 2) | 1 each |

The 8 newest subnets (netuids 674 to 681) all have (65535, 1): no single
weight is capped and a one-UID vector is allowed. Re-read both right after
registering; if either differs, pad the vector with zero-weight UIDs or ask
for the limits to be changed before the first set.

**Registration.** Queried Dec 6, 2026, 5:55 PM PT:

| Fact | Value | Source |
| --- | --- | --- |
| Subnet lock cost | **1.0 testTAO** (1,000,000,000 rao) | `btcli query subnet-registration-cost --network test`; RPC `subnetInfo_getLockCost` |
| `NetworkMinLockCost` | 1.0 testTAO | storage |
| `NetworkLastLockCost` | 1.0 testTAO | storage |
| `NetworkLockReductionInterval` | 100 blocks | storage |
| `NetworkRateLimit` | **720 blocks (~2.4 h at 12 s)** | storage |
| Last subnet registration | block 8,604,777 (746 blocks before the query block, so the window was open) | `LastRateLimitedBlock(NetworkLastRegistered)` |
| Subnets | 682 registered, limit 1,024 | `TotalNetworks`, `SubnetLimit` |
| Runtime spec | 499 | `state_getRuntimeVersion` |

Re-query right before registering.

**Genesis hashes** the dev-chain guard refuses (read from each chain):
testnet `0x8f9cf856...263105`, finney `0x2f0555cc...b36c03`.

## Adversarial sources

`tests/subnet/adversarial_sources/` holds checker bypasses as data files:
top-level asm spelled by token pasting and emitting the target bytes,
`%:pragma` (digraph), `??=pragma` (trigraph), `__attribute((optimize))`, a
`_Pragma` assembled by token pasting, a computed `#include`, and a ~200-byte
macro bomb that expands to 100,000 statements. `test_adversarial_sources.py`
runs each against every configured `Checker` and expects no exact match, an
outright reject (all but the bomb), and under 8 s per check.

- Dev checker: marked xfail. Five of the seven score `exact=True` on it, and
  the bomb runs into the 10 s compile limit. This is why the dev checker
  refuses anything but a dev chain.
- kober.checker (branch `lead/checker` at 3d0307b, through
  `KOBER_ADVERSARIAL_CHECKER=module:factory`): 7 of 7 pass; the rejects are
  `banned_token:__asm__`, `banned_directive:pragma` (both),
  `banned_token:trigraph`, `banned_attribute:optimize`,
  `banned_include:computed`, and `preprocessed_too_large` for the bomb in
  0.11 s.

## The floor has to be measured with near-miss credit

`floor = 0.05` in the Season config is a placeholder. A miner with m = 0.99 on
every task and no exact match converges to S = 0.2 x 0.9^2 = 0.162 and clears
it (alone it would take 0.112 / 7.6 = 1.47% of emission;
`test_near_miss_only_miner_earns_nothing_at_measured_floor`). So F has to be
the higher of the reference (floor) miner's and the retrieval attacker's
converged running score, measured with this same `task_score`, near-miss
credit included.
