# Testnet evidence, NetUID 691 (Dec 8, 2026)

Everything here is public chain data (ss58 addresses, extrinsic ids). Keys are in `~/.bittensor/wallets/kober-test/`,
not in the repo. Commands and design: [testnet.md](testnet.md).

| What | Value |
| --- | --- |
| NetUID | 691, name "Kober", tempo 360, commit-reveal on (reveal period 1 epoch) |
| Coldkey | `5Chdxn6vb4PRPNjfy3g1MkdCB2pWKv3V8aomXAwZv36web4b` (`kober-test`) |
| UID 0, hotkey `owner` | `5CPWXeAxPZHKTK1WfkmfsUdCnTpVTQkMoHJhV5Gc8KMij2ZD`, subnet owner, the burn UID |
| UID 1, hotkey `validator` | `5FuvusGzqBdYfBefu4ferpjN6YC378pgt4bMPryMYMff4CP1` |
| Miners | none registered (no public host to serve from; see testnet.md) |

## Steps and extrinsics

| Block / extrinsic | Step |
| --- | --- |
| 8614138-6 | `btcli subnets register` of `validator`: UID 1, balance 18.9981 -> 18.0567 TAO (burn plus fee) |
| 8614142-6 | `btcli stake add` 0.5 TAO on `validator`, netuid 691: 201.94 alpha (balance 18.0567 -> 17.5558) |
| 8614162-0006 | validator `Commitments.set_commitment`: `kober:cfg:56886209efd00f82a71b65fce691d7de058575c966b5da25a12545e92deca5d9` (the Season 1 config hash), success |
| 8614210-0006 | **probe**: `owner` (UID 0, already has a permit) `SetWeights {0: 1.0}`. Event `TimelockedWeightsCommitted(owner, 691, 0x05eaaeb3...e702e, reveal_round 34637638)`, no fee |
| 8614239-0006 | validator round 1 (it joined 29 blocks late, no permit yet): `SetWeights {0: 1.0}`, held ("not an active validator yet"), success, timelocked commit. The validator waited out the 100-block rate limit (registered at 8614138) |
| 8614496-0006 | validator round 2, epoch 2 (epoch step at 8614495, the permit had arrived): `SetWeights {0: 1.0}`, held ("no tasks issued"), success |

## Commit-reveal result

The chain **revealed** both earlier commits itself. After the epoch step at block 8614495 and before block 8614508:

```
SubtensorModule.Weights[691, uid 0] = [(0, 65535)]     # the owner probe (committed at 8614210)
SubtensorModule.Weights[691, uid 1] = [(0, 65535)]     # the validator's round-1 commit (8614239)
LastUpdate[691] = [8614210, 8614496]
ValidatorPermit[691] = [True, True]                    # the validator's permit arrived at the 8614495 step
```

At block 8614498 both rows were still empty, so the reveal landed between 8614498 and 8614508, one epoch after each
commit, as `RevealPeriodEpochs = 1` says. The validator sent no reveal transaction. The validator's round-2 commit
(8614496) reveals at the next epoch step (block 8614855); it was not awaited, so that reveal is not evidenced here.

The validator's own weights are 100% to UID 0, the burn UID, with utilisation 0: no tasks were issued, nobody was
scored, and nothing was paid. That is by design until a private pool and a real checker exist.

## Run record

* Validator: native arm64 process on the Mac (`nice -n 10`), `--task-source none --checker pending`, about 70 minutes
  of wall time, stopped afterwards. Log lines: round 1 "not an active validator yet", round 2 "no tasks issued".
* The weights log (`weights.jsonl`) stayed in `/tmp/kober-tn/state` (outside the repo) with the extrinsic ids above.
* Balance after: 17.5 TAO free in `kober-test` (plus 0.5 TAO staked as alpha on `validator`).
* Tests: `tests/subnet` in `kober-dev:arm64` (`--cpus 1`, nice): 203 passed, 5 xfailed, 2 xpassed (the new pool and no-tasks tests, 14 functions, are in
  `tests/subnet/test_pool.py`).
* Finding: while waiting out the rate limit the validator logs one line every 5 seconds (hundreds of lines). Harmless;
  worth sleeping for the stated number of blocks.
