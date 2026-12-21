# Kober on Bittensor testnet (NetUID 691)

Kober is registered on Bittensor testnet as **NetUID 691** (name "Kober"), created from the test coldkey wallet
`kober-test` (`~/.bittensor/wallets/kober-test/`; coldkey `5Chdxn6vb4PRPNjfy3g1MkdCB2pWKv3V8aomXAwZv36web4b`,
subnet owner hotkey `owner`, `5CPWXeAxPZHKTK1WfkmfsUdCnTpVTQkMoHJhV5Gc8KMij2ZD`, UID 0). Keys stay in
`~/.bittensor/wallets`, never in the repo. What was run and what it printed: [testnet-evidence.md](testnet-evidence.md).

Read from the chain on Dec 8, 2026 (block 8,614,132 and after):

| Parameter | Value |
| --- | --- |
| tempo | 360 blocks (12 s blocks, about 72 minutes) |
| commit-reveal weights | on, `RevealPeriodEpochs` 1 |
| `WeightsSetRateLimit` | 100 blocks, per hotkey |
| immunity period | 5000 blocks |
| `MinAllowedWeights` | 1 |
| `StakeThreshold` | 0 |
| `MaxAllowedValidators` | 64 |
| `MaxAllowedUids` | 256 |
| `MinBurn` / `MaxBurn` | 0.0005 / 100 TAO |
| registration burn (`Burn`) | 0.951 TAO at block 8,614,132; registering `validator` cost 0.9414 TAO including the fee |
| `RegistrationsThisInterval` / target | 0 / 2 (the burn rises with each registration and decays between them) |
| alpha price | 0.000523 TAO per alpha; pool of 1 TAO and 1,912 alpha |

## Register a hotkey

```bash
B=btcli          # btcli 9.23.2
$B wallet new-hotkey --wallet-name kober-test --hotkey validator --n-words 12 --no-use-password
$B subnets register --wallet-name kober-test --hotkey validator --netuid 691 --network test --no-prompt
```

Each registration burns the current `Burn` (about 0.95 TAO and rising per registration). `btcli subnet show` fails
on this chain (`RootClaimType` is missing from its metadata); read hyperparameters with
`btcli subnet hyperparameters` or the SDK (`client.query(("SubtensorModule", "Burn"), [691])`).

## What a hotkey needs to set weights

1. A registered UID.
2. A **validator permit**. The chain grants permits at each epoch step to the top `MaxAllowedValidators` (64) neurons
   by stake at or above `StakeThreshold` (0 here, so any stake). New stake does not give a permit until the next
   epoch step (up to one tempo).
3. The SDK's own preflight: the weights rate limit (100 blocks since this hotkey's last set, counted from its
   registration or last set), `MinAllowedWeights` (1) and a version key at least the subnet's.

The subnet owner hotkey (UID 0) received a permit at the subnet's first epoch step (none at block 8,614,106 or
8,614,132, one by 8,614,140) with 13.25 alpha (0 at creation, read at block 8,614,200), so it can set weights. Kober does not use it as the validator: UID 0 is the **burn UID** that the
scoring code routes the unspent share to (that the chain then burns this share is not yet confirmed; see the evidence), and a validator that scores must be a separate hotkey. The owner hotkey
was used once, as a probe, to exercise commit-reveal immediately (see the evidence).

The validator also checks that miners would accept it as a caller (`CallerPolicy`: a permit, at least 10 alpha of
its own stake, no published axon, a weight set in the last three tempos). 0.5 TAO staked on `validator` bought 201.9
alpha at the current pool price, far above 10:

```bash
$B stake add --wallet-name kober-test --hotkey validator --netuid 691 --amount 0.5 --network test --no-prompt --unsafe
```

Until the permit arrives the validator holds its weights ("not an active validator yet") rather than scoring.

## Commit-reveal in bittensor 11.3.8

`SetWeights` is the one entry point. It reads the subnet's hyperparameters; with commit-reveal on it
timelock-encrypts the weights to a drand round (`reveal_round`) and submits
`SubtensorModule.commit_timelocked_mechanism_weights`. The chain emits `TimelockedWeightsCommitted(who, netuid,
commit_hash, reveal_round)` and **reveals the weights itself** once the drand round passes and the reveal epoch
arrives; the validator sends no reveal. The extrinsic pays no fee. The result's `data` carries `reveal_round`. The
validator needs nothing beyond the SDK for this; it already retried through the rate-limit error. On localnet
commit-reveal is off (the node's drand feed stalls there), so testnet is the only place this path runs.

## Reaching miners

A validator sends only to miners whose published axon is a public IP literal. The machines this was run on are behind
NAT, so no miner run there is reachable from outside, and a validator on any other machine cannot reach them. No
tunnel service is added (each needs a signup). `--allow-private-axons` stays localnet-only (it refuses a non-loopback
endpoint and any chain that is not a dev chain). Consequences for testnet today:

* No miner hotkeys are registered on 691: a registration (about 0.95 TAO) would buy a UID nobody can serve.
* The loopback opt-in for co-located demo miners (an allow-list of specific hotkeys, logged in every verdict
  record) is **not built**: it only matters once a real checker and a private pool exist on the same machine as the
  miners, and the miners' evidence is the localnet run ([localnet-evidence.md](localnet-evidence.md)).
* To get real miners on 691 someone needs a host with a public IPv4 and an open port (a VPS, or a port-forward on
  a box with a public address) and the miner's `--axon-port` open. That needs a decision by the project owner.

## Tasks on testnet: the pool

`--task-source pool --pool-dir DIR` loads a directory of pre-generated private tasks: what
`python -m kober.taskgen.measure --emit DIR --seed-file SEED` writes (one folder per task with `target.o`,
`context.h`, `task.json`, `secret.c`, `secret.json`, plus `index.json`). With `--seed-file` the index says
`"private": true` and never records the seed or the public `demo-hotkey-N` labels (it uses `slot-N`).

* A new (hotkey, tempo) takes the `batch_size` unassigned tasks that rank first under
  `sha256(pool_id | hotkey | tempo | task_id)`, and writes the choice to `pool-ledger.json` in the state directory
  before issuing it. A restarted validator regenerates the same batch; no task is ever issued to a second hotkey or a
  later round. When fewer than `batch_size` are left the batch is what remains; an empty batch means the miner is
  not scored that round (the validator's shortfall, not a zero: its running score is kept) and, if miners were
  serving and none got tasks, the round holds. With a finite pool the validator issues one hotkey at a time in
  the order of `sha256(round | hotkey)`, so when the pool runs short the same hotkeys are served first on every
  validator run, not whichever thread got there first. A round with no serving miner at all is scored as usual
  (every miner B = 0 and decays), pool or not.
* The pool directory is as secret as the seed. `index.json` lists each task's host and donors and every task folder
  holds `secret.c`: anyone who can read the directory can answer every task by lookup. Never commit, publish or
  share it, and give **each validator its own pool, generated from its own seed**: the ledger is per validator, so
  two validators on copies of one pool would issue the same task to two miners.
* Sizing. A serving miner takes `batch_size` (8) tasks per tempo, 20 tempos a day: 160 tasks per miner per day.
  A pool of `T` tasks lasts `T / (160 * miners)` days. The validator logs a warning when fewer than three more
  rounds remain at the current number of serving miners, records `pool_remaining` in every weights record, and
  refuses a pool at load if any listed task folder lacks `task.json`, `target.o`, `context.h` or `secret.c`. When
  the pool is empty every round holds and miners keep their last running scores, so refill before it drains.
* On any chain that is not a dev chain the validator refuses a pool whose index names `kober-public-demo-seed-v1`,
  lists `demo-hotkey-*`, lacks `"private": true`, or that is the repo's `corpus/sample-tasks` directory.
* The pool needs a real checker. `--checker pending` (the checker slot with no checker behind it) is refused with
  `--task-source pool`; use `--checker kober` (below). The pool is generated on an x86-64 box, from a seed kept out
  of the repo.

### Generate a private pool (x86-64 host only)

```bash
head -c 32 /dev/urandom > ~/kober-seed.bin          # keep outside the repo; never commit or share it
nice -n 10 uv run python -m kober.taskgen.measure --seed-file ~/kober-seed.bin --hotkeys 16 --emit ~/kober-pool
```

The output directory is the pool: one folder per task plus `index.json` marked `"private": true`. Give each validator
its own pool from its own seed.

### The real checker

`--checker kober` runs `kober.checker` (allow-list, bubblewrap sandbox, pinned GCC 13) on the validator host. It
needs the pinned x86-64 toolchain (`uv run kober toolchain fetch`) and refuses to start anywhere else (a Mac, an
emulated x86 process): at startup it fetches and verifies the toolchain and checks a probe function exact against
itself. Season hosts run Python 3.13 on native x86-64 Linux (`subnet/.python-version`); `uv run --project subnet kober
checker-version` must print exactly `SEASON_1.checker_version`. The sandbox needs unprivileged user namespaces: on Ubuntu 24.04 set `sysctl kernel.apparmor_restrict_unprivileged_userns=0` (the probe refuses to start otherwise). `--task-source dev` goes only with `--checker dev`. Target objects and symbols come from the pool task; a missing toolchain or an
unusable target object is a validator fault and the check is recorded as not judged, never as a miner's zero.

`SEASON_1.checker_version` in `subnet/kober_subnet/config.py` is the exact string `kober checker-version` prints on
a Season host. It includes a hash of `kober/checker/*.py` and the pinned dependency versions, so any later edit to
the checker (or a dependency bump) changes it and the pin must be updated; a test in the x86 CI job fails with the
computed value. The pin is part of the committed Season config hash, so a re-pin changes the hash and every
validator must re-commit it on chain before it sets weights again.

Until a private pool exists the validator runs `--task-source none --checker pending`: it issues nothing, so all
weight goes to the burn UID (utilisation 0), and it commits the Season config hash on chain and keeps
its `last_update` fresh. That is the honest state of the subnet: there is nothing to pay for yet.

## Run the validator

```bash
cd subnet
nice -n 10 uv run python -m kober_subnet.validator --wallet kober-test --hotkey validator \
  --netuid 691 --network test --task-source none --checker pending --state-dir /tmp/kober-tn/state
```

With a private pool, on the x86-64 Season host only:

```bash
cd subnet
nice -n 10 uv run python -m kober_subnet.validator --wallet kober-test --hotkey validator \
  --netuid 691 --network test --task-source pool --pool-dir ~/kober-pool --checker kober \
  --state-dir ~/kober-tn/state
```

Run it natively or in the dev image, on one CPU, and stop it when done. The state
directory holds the verdict log, the weights log (`weights.jsonl`, with extrinsic ids) and the running scores.

## What is left

* A private pool generated on an x86-64 box (`measure --emit POOL --seed-file SEED`), copied to the validator host.
* A public host for real miners; then register miners and watch the pool tasks flow.
* The floor `F` from the reference miner's measurement (measured 0.0, now in the Season config; the config hash is `11c16913c51b52bc5d877d4792fd30c2fa909a01824378e1e801603bf3348a01`, so re-commit it).
