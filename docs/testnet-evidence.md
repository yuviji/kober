# Testnet evidence, NetUID 691 (Dec 8, 2026)

Everything here is public chain data (ss58 addresses, extrinsic ids). Keys are in `~/.bittensor/wallets/kober-test/`,
not in the repo. Commands and design: [testnet.md](testnet.md).

| What | Value |
| --- | --- |
| NetUID | 691, name "Kober", tempo 360, commit-reveal on (reveal period 1 epoch) |
| Coldkey | `5Chdxn6vb4PRPNjfy3g1MkdCB2pWKv3V8aomXAwZv36web4b` (`kober-test`) |
| UID 0, hotkey `owner` | `5CPWXeAxPZHKTK1WfkmfsUdCnTpVTQkMoHJhV5Gc8KMij2ZD`, subnet owner; receives the unpaid share |
| UID 1, hotkey `validator` | `5FuvusGzqBdYfBefu4ferpjN6YC378pgt4bMPryMYMff4CP1` |
| Miners | none registered (no public host to serve from; see testnet.md) |

## Steps and extrinsics

| Block-extrinsic index (as the SDK prints it; btcli drops the zero padding) | Step |
| --- | --- |
| 8614138-0006 | `btcli subnets register` of `validator`: UID 1, balance 18.9981 -> 18.0567 TAO (registration cost plus fee) |
| 8614142-0006 | `btcli stake add` 0.5 TAO on `validator`, netuid 691: 201.94 alpha (balance 18.0567 -> 17.5558) |
| 8614162-0006 | validator `Commitments.set_commitment`: `kober:cfg:56886209efd00f82a71b65fce691d7de058575c966b5da25a12545e92deca5d9` (the Season 1 config as it stands, success. Its canonical JSON pins `checker_version` "unpinned-placeholder" and `floor` 0.05, both placeholders; a new hash is committed once the checker pin and the measured floor F exist) |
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

The validator's own weights are 100% to UID 0, with utilisation 0: no tasks were issued and no miner
was scored or paid (`Incentive[691] = [0, 0]`, `Dividends[691] = [0, 0]` after the 8614495 step). That is by design
until a private pool and a real checker exist.

What the chain did with UID 0's share at the 8614495 epoch step (read-only queries, network `test`):

* `Emission[691] = [295.2016 alpha, 0]`: all of the subnet's epoch emission went to UID 0.
* The owner hotkey's staked alpha on 691 went from 13.2537 (block 8614200 to 8614494) to 213.1428.
* `RecycleOrBurn[691] = Burn`.

The first two reads show UID 0's hotkey accumulating stake; they do not show what the chain does with the unpaid share, and this document
does not explain the roughly 200 alpha increase (the subnet owner cut, `SubnetOwnerCut` 11796/65535, is one source
of owner-side alpha). The scoring code routes the unpaid share to UID 0 on the assumption that the chain does not
pay out the owner UID's miner emission (`RecycleOrBurn`); confirming that against the pallet's epoch code and a later epoch
is open work. Until then, claim only "no miner was paid".

## Run record

* Validator: a native process (`nice -n 10`), `--task-source none --checker pending`, about 70 minutes of wall time,
  stopped afterwards. Log lines: round 1 "not an active validator yet", round 2 "no tasks issued". The run used the
  code of `c69d000`, which held the round when no miner served; the current code scores such a round with no miners
  (every running score decays), which gives the same weights here (no miner is registered).
* The weights log (`weights.jsonl`) stayed in `/tmp/kober-tn/state` (outside the repo) with the extrinsic ids above.
* Balance after: 17.5 TAO free in `kober-test` (plus 0.5 TAO staked as alpha on `validator`).
* Tests: `tests/subnet` in `kober-dev:arm64` (`--cpus 1`, nice) at the time of the run: 203 passed, 5 xfailed, 2 xpassed (the new pool and no-tasks tests are in
  `tests/subnet/test_pool.py`; `tests/subnet` now runs 209 passed, 6 xfailed, 1 xpassed in the same container; the
  split between xfail and xpass shifts by one between runs because one xfail-marked adversarial case passes
  intermittently).
* Finding: while waiting out the rate limit the validator logs one line every 5 seconds (hundreds of lines). Harmless;
  worth sleeping for the stated number of blocks.
