# Kober localnet

A local subtensor chain, the Kober subnet on it, one validator and four
miners, and weights set on chain from real compile-and-compare verdicts. On
Linux x86-64 it runs natively; on an Apple Silicon Mac it runs natively in
one linux/arm64 container.

**Nothing on this localnet decompiles anything.** The task source is a
public-seed dev stand-in, and the miner earning weight (`echo_oracle`) is a
**dev oracle**: it reads that public seed and returns the source the
validator compiled. It exercises the perfect-score path end to end. Its
matches must never be shown as decompilation. The real task generator
(`kober.taskgen`) and checker (`kober.checker`) plug in through
`subnet/kober_subnet/interfaces.py`.

Measurements and logs from live runs: [localnet-evidence.md](localnet-evidence.md).
Attacks tried against this code and what held: [attacks.md](attacks.md).

## Run it

Linux x86-64 (GCC 13 at `/usr/bin/gcc-13`, `uv`):

```bash
cd subnet && uv sync && cd ..
scripts/localnet/start.sh            # fetch the pinned node binary if missing, start the node (resumes chain state)
scripts/localnet/bootstrap.sh        # wallets, funding, subnet, tempo, registrations, stake (idempotent)
scripts/localnet/run-neurons.sh      # validator and 4 miners, each under a restart loop
scripts/localnet/status.sh           # pids, RSS, chain head
scripts/localnet/stop.sh neurons     # stop the validator and miners, keep the chain
scripts/localnet/stop.sh             # stop everything
scripts/localnet/start.sh --purge    # fresh genesis
```

macOS on Apple Silicon (Docker): the same scripts inside one long-lived
container built from `scripts/dev/Dockerfile` for the host's architecture
(`kober-dev:arm64`, no emulation). The node is the official image's arm64
build, pinned by its own manifest digest. The dev task source and checker
still build x86-64 objects, with Debian's cross compiler
`x86_64-linux-gnu-gcc-13` (13.3.0-16, the same release as the pinned native
GCC) and x86-64 binutils. That is a dev-only path: the real checker's
verdicts come from the pinned x86-64 image.

```bash
scripts/localnet/container.sh up                                  # build the image if missing, start kober-localnet, uv sync
scripts/localnet/container.sh exec scripts/localnet/start.sh
scripts/localnet/container.sh exec scripts/localnet/bootstrap.sh
scripts/localnet/container.sh exec scripts/localnet/run-neurons.sh
scripts/localnet/container.sh exec scripts/localnet/status.sh
scripts/localnet/container.sh down                                # remove the container; the volumes stay
```

Chain state, logs and pids live in `~/.kober-localnet/` (in the container, the
volume `kober-localnet-state`); the throwaway wallets in `~/.bittensor/`
(`kober-localnet-wallets`); the container's venv in `kober-localnet-venv-arm64` (`kober-localnet-venv` on x86-64). RPC
is published on the Mac's `127.0.0.1:9944` only. After a reboot, run
`start.sh` (no `--purge`) and `run-neurons.sh`: the chain resumes and the
validator continues from its stored running scores.

Knobs (all in `scripts/localnet/env.sh`): `KOBER_LOCALNET_PORT` (9944),
`KOBER_LOCALNET_P2P` (30334), `KOBER_MINER_BASE_PORT` (8101),
`KOBER_LOCALNET_HOME`, `KOBER_LOCALNET_DIGEST` (the pinned node image),
`KOBER_LOCALNET_FAST=False` (12 s blocks), `KOBER_LOCALNET_SEAL_MS`,
`KOBER_LOCALNET_TEMPO` (360), `KOBER_LOCALNET_COMMIT_REVEAL`,
`KOBER_SLOW_OFFSETS` (-100,10), `KOBER_MAX_ISSUE_LAG` (120).

On a native x86-64 runner, the `localnet` workflow (`.github/workflows/localnet.yml`,
run it from the Actions tab with the number of rounds) does all of the above
in that container, waits until the validator has scored that many rounds, and
uploads the logs, verdicts, weights and `scripts/localnet/evidence.py`'s
capture: on-chain weights against the last logged set, the metagraph's
incentive, a verdict replay and the relay probe.

Tests (on a Mac, in the container):

```bash
cd subnet && uv run pytest -q ../tests/subnet
scripts/localnet/container.sh exec 'cd subnet && $UV_PROJECT_ENVIRONMENT/bin/pytest -q ../tests/subnet'
```

## What runs

| uid | wallet | role |
| --- | --- | --- |
| 0 | kober-local-owner | subnet owner hotkey = **burn UID** |
| 1 | kober-local-validator | validator, 500 TAO staked |
| 2 | kober-local-miner1 | `echo_oracle`: **dev oracle**, reads the public dev seed |
| 3 | kober-local-miner2 | `llm_stub`: reads the dev seed too, then changes one constant (near misses) |
| 4 | kober-local-miner3 | `null`: answers with text that is not C |
| 5 | kober-local-miner4 | `echo_oracle`, **slow**: releases task 1 of each batch 100 blocks before the deadline and task 2 10 blocks after it |

The node is `node-subtensor` from the official localnet image, fetched by
manifest digest (runtime spec 499, as on testnet), on the `dev` chain spec
with manual sealing every 250 ms. `bootstrap.sh` sets the tempo to 360 (90 s
here) and turns commit-reveal off, because the node's drand feed stalls on
this localnet; testnet has a live feed. `//Alice` is derived at runtime for
the sudo calls and never stored. No testnet key is used anywhere.

## How a round works

`subnet/kober_subnet/`: `config.py` (the Season config and its hash),
`scoring.py` (pure scoring functions), `protocol.py`, `link.py`, `miner.py`,
`validator.py`, `interfaces.py`, `dev/` (dev task source and checker, dev
chain only), `miners/`.

1. **Round = epoch.** The round number is the chain's `SubnetEpochIndex`,
   and the deadline is `LastEpochBlock + 225`, both read from the chain, so
   every validator and every retry agree. A round that would be issued more
   than `--max-issue-lag` blocks into its epoch is not scored.
2. **Am I a validator miners accept?** Before scoring, the validator runs the
   miners' caller gate on itself (below). If miners would refuse it (a fresh
   validator, or one back after an outage longer than three tempos), or the
   round is joined too late, it sets weights from the running scores as they
   stand and scores no one. Its absence never turns into every miner's zero,
   and its `last_update` stays fresh.
3. **Issue.** Each miner's private batch is generated (a retry of the round
   reuses it), the checker must judge one task's own source exact, then every
   batch goes out signed by the validator hotkey (`POST /kober/v1/tasks`). The
   miner answers 202 and solves in the background.
4. **Poll.** The validator polls (`POST /kober/v1/answers`) every
   `--poll-blocks` blocks, with one poll on the deadline block itself. The
   miner signs each response body with its own hotkey. An answer is on time
   if the block read just before its poll went out is `<= deadline_block`; a
   miner can stall a reply by at most the 30 s request timeout. After the
   deadline, polling continues for `--late-grace-blocks` only to record
   `late` answers.
5. **Check.** Answers are checked as they arrive. A check the checker could
   not judge (`not_judged`, a validator-side fault) is settled after all of
   that miner's checks finish, one check at a time across the validator: a
   retry; then, if still not judged, the task's own source. If the own source
   is exact, the fault follows the submission and it scores 0. Only if the
   checker fails its own source too is the task left out of B, at most
   `max_unjudged_tasks` (1) per miner per round; past that it scores 0. If a
   check of the task's own source failed during the round, the validator
   self-checks again on an idle pool, and a failure voids the round.
6. **Score and set weights.** Batch score B, running score S (EMA), floor,
   utilisation, squared weights, the remainder to the burn UID
   (proposal 4.4 and 4.5). Weights go on chain with `SetWeights`, waiting out
   the weights rate limit.

**Who may send tasks** (`miner.trusted_validators`): a hotkey with a
validator permit, **no published axon** (a miner needs one to receive its
own tasks), a weight set within the last 3 tempos, and a place among the
`MaxAllowedValidators` largest such stakes (read from chain), holding at
least 1% of their total and at least `--min-validator-stake` alpha (default
10; set it below your network's real validators, on the miners and on the
validator, which runs the same check on itself). Each validator gets **one
batch per epoch**, of at most `batch_size + long_horizon_max_tasks` (10)
tasks, carrying this epoch's deadline; a re-send of the same batch is a
no-op, anything else that epoch gets 409, and jobs are kept and dropped per
validator.

**Failures do not stop the validator.** Chain calls retry, the chain session
reconnects with backoff, scoring and weight setting retry until the epoch
ends, one miner's failure never voids the round, and a retried round writes
no verdict line twice. Compiles get their rlimits from `prlimit` in the
child's argv, never from a Python hook between fork and exec. A watchdog
exits the validator when the chain is two epochs past the last round started
or finished, and a thread exits it if the event loop stops running; the
restart loop brings it back.

**State per chain.** Scores, verdicts, sources and the weights log live in
`~/.kober-localnet/validator/<genesis>-<netuid>-<subnet registration block>/`,
and every verdict line carries that `chain` id. A purged localnet keeps its
genesis hash but gets a new registration block, so it never shares a verdict
log with the old chain.

**Reproducible verdicts.** Each line carries `status`, `settled`,
`source_sha256`, `object_sha256`, `flags`, `checker_version`,
`deadline_block`, `answer_block` and `response_sha256`. Every answer's source
and the miner-signed response it came in are stored per round for
`--keep-source-rounds` rounds (24). `scripts/localnet/replay_verdicts.py`
re-checks every stored answer, rebuilds each record, and verifies each
response signature.

## Open items

- The dev task source and checker are stand-ins: wire `kober.taskgen` and
  `kober.checker` through `load_components` in `validator.py`, set the
  Season's `checker_version`, and add the real checker to `CHECKERS` in
  `tests/subnet/test_adversarial_sources.py`.
- F = 0.05 is a placeholder until the floor miner and the retrieval attacker
  are measured with this same `task_score`, near-miss credit included.
- **Testnet check: commit-reveal and `last_update`.** Measure whether
  `LastUpdate` moves at the timelocked commit or only at the reveal. If only
  at the reveal, the caller gate's `active_tempos` must cover
  `3 + commit_reveal_period`, and a stalled drand feed would lock every
  validator out of the miners.
- **Testnet check: the owner hotkey.** Right after registration the owner
  hotkey holds a validator permit and most of the stake; until its
  registration falls outside the 5,000-block activity cutoff it counts as a
  validator voting 0 for every miner, and miners earn nothing (measured on a
  fresh localnet, localnet-evidence.md). Have the owner hotkey set weights
  from the start, or keep its stake below the validators'.
- One validator only. Proposal 4.7's rank-correlation and clipping checks
  need a second; the shared epoch deadline is in place for it.
- A second staked hotkey with no axon can pass the caller gate and relay its
  own tasks to other miners (bounded, not prevented; see attacks.md).
- A miner's axon is read once per round: one that moves mid-round is reached
  again next round.
- The long-horizon tier (2 tasks, 3-tempo deadline) is config only.
- `llm_stub` calls no model; it imitates a near-miss answer from the dev seed.
