# Kober localnet

A local subtensor chain, the Kober subnet on it, one validator and four
miners, and weights set on chain from real compile-and-compare verdicts. On
Linux x86-64 it runs natively, no Docker; on an Apple Silicon Mac it runs in one
linux/amd64 container under Rosetta (see "On macOS" below).

**Read this first: nothing on this localnet decompiles anything.** The task
source is a public-seed dev stand-in, and the miner earning weight
(`echo_oracle`) is a **dev oracle**: it reads that public seed and returns
the source the validator compiled. It exercises the perfect-score path end to
end. It is not a decompiler, and its matches must never be shown as one. The
real task generator (`kober.taskgen`) and checker (`kober.checker`) plug in
through `interfaces.py`.

## Shortest path to a chain (what we found, Dec 6, 2026)

- The chain repo moved from `opentensor/subtensor` to `RaoFoundation/subtensor`.
  Its GitHub releases (latest `v498`, pre-release `v499`) ship only the runtime
  wasm and manifests, **no node binary**.
- The official route is the Docker image
  `ghcr.io/raofoundation/subtensor-localnet:<tag>`. It contains prebuilt
  `node-subtensor` binaries for both the fast-blocks and normal runtimes.
- With no Docker, `scripts/localnet/fetch_node.py` reads the image straight
  from the ghcr.io registry API (anonymous pull token). It fetches the
  linux/amd64 image manifest **by digest** (`KOBER_LOCALNET_DIGEST`), checks
  that the manifest bytes hash to that digest and every layer to its manifest
  digest, and extracts only `target/` (the two binaries and their wasm). About
  70 MB, 4 to 14 s. No Rust build: a multi-GB build is the wrong trade with
  ~6 GB of free RAM.
- Pinned: manifest
  `sha256:2f52022563f13a0e3912dc0c1b7f4588e353923e029e89acbaf3fcbd889faed6`
  (read from the `testnet` tag), node `4.0.0-dev-3efc1d78cd9`, runtime spec
  **499**, the same spec testnet runs. A fresh fetch by digest gives a
  fast-runtime `node-subtensor` with sha256 `24c7eda6...71056281`, identical
  to the running one. A wrong digest fails (HTTP 404), and so does a tag
  passed where a digest belongs.

### Single node, manual seal

`start.sh` runs one node on the built-in `dev` chain spec (one Aura/GRANDPA
authority `//One`; `//Alice` is sudo and holds 1,000,000 TAO) with
`--sealing 250`: a block every 250 ms, finalized instantly.

Why not the upstream 3-node Aura setup or a single Aura node:

1. A single Aura node runs, but GRANDPA lags (`Backing off claiming new slot
   for block authorship: finality is lagging`) and, worse, **MEV-shielded
   extrinsics never land**. This SDK forces `burned_register` and stake
   swaps through the MEV shield; in single-authority Aura the shield keystore
   rotates on every own block and runs ahead of the on-chain key
   (`node/src/dev_keystore.rs` upstream explains it), so the encrypted inner
   call is never decrypted (`shielded inner expiration is not yet finalized`).
2. The node's manual-seal path uses a fixed dev shield keystore, so shielded
   registrations and stakes work. Verified: all 4 registrations and the stake
   went through.
3. Three nodes would cost ~3x the memory.

Node memory: 0.6 to 1.0 GB RSS with the caches capped (`--db-cache 128
--trie-cache-size 64MiB`); before the cap it grew past 1.2 GB within an hour.

## Commands

All scripts read `scripts/localnet/env.sh`. Everything they start runs in its
own session (`setsid nohup`) and survives the shell that started it; the
validator and miners also run under a restart loop (`kober_supervise`: 5 s
after any exit). State, logs and pid files live in `~/.kober-localnet/`.

```bash
scripts/localnet/start.sh            # fetch binary if missing, start node (resumes chain state)
scripts/localnet/start.sh --purge    # fresh genesis
scripts/localnet/bootstrap.sh        # wallets, funding, subnet, tempo, registrations, stake (idempotent)
scripts/localnet/run-neurons.sh      # validator + 3 miners, supervised
scripts/localnet/status.sh           # pids, RSS, chain head
scripts/localnet/stop.sh neurons     # stop validator and miners only (whole process groups)
scripts/localnet/stop.sh             # stop everything
```

Ports: RPC `KOBER_LOCALNET_PORT` (default 9944), p2p `KOBER_LOCALNET_P2P`
(30334), miners `KOBER_MINER_BASE_PORT`.. (8101-8103). `start.sh` refuses to
start if a port is taken and tells you which variable to change. Other knobs:
`KOBER_LOCALNET_HOME`, `KOBER_LOCALNET_DIGEST`, `KOBER_LOCALNET_TAG` (only
names the install directory), `KOBER_LOCALNET_FAST=False` (normal runtime
constants, 12 s blocks), `KOBER_LOCALNET_SEAL_MS`, `KOBER_LOCALNET_TEMPO`
(default 360), `KOBER_LOCALNET_COMMIT_REVEAL`.

### On macOS (Apple Silicon): one long-lived container

The node binary is linux/amd64 and GCC 13 is pinned, so on a Mac everything
(node, validator, miners) runs in one `linux/amd64` Debian trixie container
under Rosetta, built from `scripts/localnet/container/Dockerfile` (gcc-13
13.3.0-16, bubblewrap 0.8, uv). `scripts/localnet/container.sh` wraps it:

```bash
scripts/localnet/container.sh up                                  # build image if missing, start container kober-localnet, uv sync
scripts/localnet/container.sh exec scripts/localnet/start.sh      # node (resumes the chain in the state volume)
scripts/localnet/container.sh exec scripts/localnet/bootstrap.sh
scripts/localnet/container.sh exec scripts/localnet/run-neurons.sh
scripts/localnet/container.sh exec scripts/localnet/status.sh
scripts/localnet/container.sh exec scripts/localnet/stop.sh       # stop neurons and node
scripts/localnet/container.sh down                                # remove the container; volumes stay
```

- The repo is mounted at its real path. State, logs and pids live in the
  volume `kober-localnet-state` (`/home/dev/.kober-localnet`), the throwaway
  wallets in `kober-localnet-wallets` (`/home/dev/.bittensor`) and the venv in
  `kober-localnet-venv` (`UV_PROJECT_ENVIRONMENT`; the scripts read it, so no
  Linux `.venv` is ever written into the worktree). Removing and recreating
  the container resumed the same chain at the same height.
- RPC is published on the Mac's `127.0.0.1:9944` only; inside the container
  the node listens on all interfaces (`KOBER_LOCALNET_RPC_EXTERNAL=1`).
- `--init` is required: with `sleep` as PID 1 the neurons' exited children
  stay zombies and `stop.sh` waits on them forever (seen once, fixed).
- Under Rosetta (Docker VM: 8 GB, 10 CPUs) the fast-runtime node seals a block
  every 250 ms as on Linux (40 blocks in 10 s measured), MEV-shielded
  registrations and stakes land, and the node sits at 0.75 to 0.95 GB RSS
  with the same capped caches. It logs `Failed to lookup metadata for block`
  once per sealed block (5,088 of 5,088); blocks import and finalize normally.
  Bootstrap from a fresh genesis took 3 min 46 s. Each round's 32 dev task
  compiles take longer than on Linux, so the validator issues 24 to 50 blocks
  into the epoch (6 to 12 s); `run-neurons.sh` passes `--max-issue-lag 120`.

**After a reboot or a killed session:** `scripts/localnet/start.sh` (no
`--purge`) resumes the chain, then `scripts/localnet/run-neurons.sh`. The
validator keeps running scores in `~/.kober-localnet/validator/scores.json`
and resumes after the last round it scored.

Timing from a clean `start.sh --purge` to a bootstrapped subnet: **208 s**
(each btcli call is ~1.5 s; registrations wait for the shield).

## Wallets and SDK

- `subnet/` is its own uv project: `bittensor==11.3.8` (it ships `btcli`;
  the separate `bittensor-cli` package is marked superseded), `aiohttp`.
  `cd subnet && uv sync`. The scripts use `$UV_PROJECT_ENVIRONMENT` if set,
  else `subnet/.venv`.
- Throwaway localnet wallets, no password, in `~/.bittensor/wallets/`:
  `kober-local-owner`, `kober-local-validator`, `kober-local-miner1..4`. No
  testnet key is used anywhere on the localnet.
- `//Alice` is never stored. `scripts/localnet/alice.py` derives it from the
  URI at runtime (`Keypair.create_from_uri("//Alice")`) for the sudo calls and
  the funding transfers, and refuses anything but a loopback `ws://` to a dev
  chain (the same check as the validator's, below).
- bittensor 11 has **no axon/dendrite**. Miners publish `ip:port` with
  `ServeAxon`; the validator calls them over plain HTTP with requests signed
  by its hotkey (`bittensor.http_auth`, btauth/1). The chain rejects
  `127.0.0.1` in `serve_axon` (`An invalid IP address is passed to the serve
  function`), so miners bind the host's private address.

Bootstrap result (netuid 2):

| uid | wallet | role |
| --- | --- | --- |
| 0 | kober-local-owner | subnet owner hotkey = **burn UID** |
| 1 | kober-local-validator | validator, 500 TAO staked |
| 2 | kober-local-miner1 | `echo_oracle`: **dev oracle**, reads the public dev seed |
| 3 | kober-local-miner2 | `llm_stub`: reads the dev seed too, then changes one constant (near misses) |
| 4 | kober-local-miner3 | `null`: answers with text that is not C |
| 5 | kober-local-miner4 | `echo_oracle`, **slow**: releases task 1 of each batch 100 blocks before the deadline and task 2 10 blocks after it |

Localnet-only chain changes, all in `bootstrap.sh`: a fresh subnet gets tempo
10, which sits permanently inside the 10-block admin freeze window, so
`alice.py sudo` opens the window, sets tempo 360 and closes it again. At
250 ms blocks a 360-block tempo is 90 s. The subnet's display name `omron` is
a default assigned by the dev chain, not ours.

## The subnet code

`subnet/kober_subnet/`:

- `config.py`: Season 1 as a frozen dataclass. Canonical JSON (sorted keys,
  compact, ASCII) -> sha256 = the config hash every validator commits.
  `Q_target = target_miners * (1 - F) = 8 * 0.95 = 7.6`: the sum of `q` when
  8 miners each match every task (B = 1 every tempo, so S converges to 1 and
  q = 1 - F). The config includes `checker_version` (placeholder
  `unpinned-placeholder` until kober.checker is wired), so a validator cannot
  swap checkers without changing its commitment. Off localnet the validator
  refuses to start when its checker's version differs from the Season pin.
- `scoring.py`: task score, task weight, batch score, EMA, floor, utilisation,
  squared weights, burn remainder. Pure functions.
- `protocol.py`, `link.py`, `miner.py`: the asynchronous protocol below.
- `interfaces.py`: `TaskSource.batch(hotkey, tempo) -> list[Task]` and
  `Checker.check(task, source) -> Verdict`, the seams for kober.taskgen and
  kober.checker.
- `dev/`: `DevTaskSource` (8 hand-written C templates, constants drawn from
  H(seed, hotkey, tempo, index), compiled with GCC 13, gated at 12
  instructions) and `GccExactChecker` (compile the answer the same way, mask
  relocation sites, compare bytes and relocations; instruction edit distance
  for m). **Both run on a dev chain only**, checked twice: they refuse to
  be built for any endpoint that is not a loopback `ws://`
  (`require_local`), and once connected the validator refuses to start unless
  the chain's `Sudo.Key` is //Alice (`5GrwvaEF...utQY`, derived at runtime)
  and its genesis hash is neither testnet's (`0x8f9cf856...263105`) nor
  finney's (`0x2f0555cc...b36c03`), both read from those chains on Dec 6
  (`require_dev_chain`). Loopback alone proves nothing: the usual validator
  setup is a local lite node of testnet or finney on `ws://127.0.0.1:9944`.
  The same check covers a checker whose version differs from the Season pin.
  The validator takes the dev parts only by explicit `--task-source dev
  --checker dev`. The dev checker screens
  raw text with a token blacklist and is known to be bypassable (see
  "Adversarial sources" below); the dev grammar is tiny and its seed public,
  so it is trivially invertible.
- `validator.py`, `miners/`.

### Protocol: issue, then poll until the deadline block

The answer window is 225 blocks (45 min on testnet at 12 s, 56 s here at
250 ms), so no answer rides on one open HTTP request:

1. `POST /kober/v1/tasks` (signed by the validator, bound to the miner's
   hotkey) carries the miner's private batch with `deadline_block` = **the
   epoch's start block + 225** (`LastEpochBlock` from `epoch_status`), the same
   for every validator and every retry of the round. The miner replies 202 at
   once and solves in the background. A batch that is refused or unreachable
   is sent again on every tick until it is accepted or the deadline passes
   (the miner keys jobs by (validator, task_id), so a re-send is idempotent).
2. `POST /kober/v1/answers` (signed) asks for the issued task ids. The miner
   replies with whatever is ready and **signs the response body with its own
   hotkey** (btauth method `RESPONSE`); the validator drops an answer set that
   is unsigned, signed by another key, or larger than the cap.
3. Ticks are chain blocks, not wall-clock sleeps: every `--poll-blocks`
   (default 8: 2 s here, 96 s on testnet), with **one tick on the deadline
   block itself**, so an answer ready at `deadline - 1` is still polled in
   time. An answer counts only if the validator holds it at a block
   `<= deadline_block`. After the deadline the validator keeps polling for
   `--late-grace-blocks` (default 25) only to record answers as `late` (their
   source is stored); a missing one is `no_answer`. Weights are set after
   that. Each on-time answer is checked as it arrives.

The validator's HTTP pool has no overall connection limit and 4 connections
per miner address, with split timeouts (connect 5 s, read gap 15 s, total
30 s), so axons that accept and hang cannot hold the slots an honest miner
needs (the r2 run had the default pool of 100: 100 hanging axons pushed an
honest miner's batch out after 20.5 s).

Picked over miners POSTing answers to the validator: polling needs no
validator endpoint or published validator address, and the miner already
verifies signed requests.

Size caps: an answer set is read for at most `n * (64 KiB + 4 KiB) + 4 KiB`
bytes and dropped past that without buffering the rest; any source over
64 KiB is `too_large` before the checker sees it.

### Who may send tasks: active validators only

A miner serves a caller only if it is an **active validator**
(`miner.trusted_validators`, `CallerPolicy`):

1. it holds a validator permit,
2. it **serves no axon** on the subnet: a miner must publish one to receive
   its own tasks, so a relaying miner is refused whatever its stake,
3. it **set weights within the last 3 tempos** (`last_update`,
   `--active-tempos`; three, not two, so one round skipped after a restart
   does not cut our own validator off: with two, the r3 run did, 919 blocks
   after its last set),
4. it is among the 16 largest such stakes (`--top-validators`) and holds at
   least 1% of their total (`--min-validator-share`) and at least the
   absolute floor `--min-validator-stake` (default 10 alpha; set it below
   the network's real validators).

The bar is relative, so a miner's accumulating stake never outgrows it; the
r2 gate was a fixed 1000 alpha, which the oracle miner would have passed
within about 50 minutes here and which could lock out a validator staked
from 1 test TAO. A fresh validator is refused until its first weight set:
its first round scores every miner `no_answer` (seen on localnet, round 9
below) and ends with a set of all weight to the burn uid, after which it is
active. On testnet, check the validator's real alpha after staking and keep
`--min-validator-stake` under it.

Live, with the oracle miner (uid 2) holding a permit and 112.8 alpha (2.7 %
of the eligible stake, well over the 1% bar) and serving an axon:

```
$ python relay.py            # signs a batch and a poll as kober-local-miner1, sends them to miner2
2 5EnALk2p permit True alpha 112.77 axon 172.17.0.2:8101 last_update 734
miner1 -> /kober/v1/tasks 403 {"error": "caller is not an active validator: needs a permit, no axon, a recent weight set and a top stake"}
miner1 -> /kober/v1/answers 403 {"error": "caller is not an active validator: ..."}
trusted as on chain: ['5C52zv83']                                   # the validator; the owner has not set weights since block 543
miner1 if it had set weights just now (axon kept): ['5C52zv83']     # still refused: it serves an axon
miner1 if it also dropped its axon: ['5C52zv83', '5EnALk2p']        # only then would its stake qualify
```

### Rounds follow the chain's epochs

A round is the chain's own epoch counter (`SubnetEpochIndex`, read with
`epoch_status`), so every validator agrees on the round number, and a round
starts as soon as the chain records a new epoch. On runtime 499 the schedule is
stateful (`next_epoch_start_block = LastEpochBlock + tempo`). Measured here:
successive `LastEpochBlock` values 8071, 8431, 8791, 9151, 9511, 9871, 10231,
a **360-block** spacing, not the 361 of the older `(block + netuid + 1) %
(tempo + 1)` formula. Reading the counter from the chain makes either
schedule right. Round 44 was issued at block 15271 and round 47 at 16351,
both exactly the chain's `LastEpochBlock`.

The deadline is `LastEpochBlock + 225`, read from the chain, so a second
validator, a restarted one or a retry all use the same deadline. Every
miner's batch is generated first, then the checker judges one task's own
source (a self-check: a broken toolchain stops the round before anything is
issued), then all batches go out together. A round that would be issued more
than `--max-issue-lag` blocks into its epoch (default 50, 10 min on testnet;
120 on the localnet) is skipped rather than given a shortened window, which
is what a validator started mid-epoch does with its first round.

Timing inside a tempo: issue at the epoch, answers due 225 blocks later,
weights set after the late grace. That leaves at least 135 blocks before the next
epoch and keeps each set ~360 blocks after the previous one, above the
100-block `weights_rate_limit`. If a set still hits the rate limit (after a
restart, say), the validator waits it out, up to the chain's limit plus 5
blocks.

### Failures do not stop the validator

- Chain calls run over a client with `retry_forever`, and the whole chain
  session reconnects with backoff (1 s doubling to 60 s) if it ever fails.
- Scoring and weight setting are each retried with backoff until they succeed
  or the chain moves to the next epoch. A retried round keeps its deadline
  and writes no verdict line twice: lines are buffered per round and
  appended once, de-duplicated by (round, hotkey, task_id) against what is
  already in `verdicts.jsonl` (also across a restart). Running scores are
  committed to disk last, so a retry never applies the EMA step twice.
- One miner cannot void a round: miners are gathered with
  `return_exceptions=True`, and a miner whose scoring fails keeps its running
  score and is listed under `errors` in the weights record.
- **A checker fault is not a miner's zero.** An exception from
  `checker.check` becomes a verdict with `status: "not_judged"` and reason
  `checker_error:<Exception>`; it is retried once. If it persists while the
  checker still judges the task's own source an exact match, the fault
  follows the submission and it is scored as a reject (`status: "judged"`,
  s = 0). Otherwise it stays `not_judged`: its line has `s: null`, it is left
  out of the batch score (not counted as 0), and a miner with no judged task
  that round keeps its running score. A checker that returns
  `status = not_judged` itself (the real checker's contract for host-side
  failures) is treated the same way.
- The neurons run under a restart loop.

Verified: with the validator and miners running, the node was killed and
restarted 21 s later (`start.sh`, same chain state). The validator logged
`Connection to ws://127.0.0.1:9944 lost ... reconnecting`, retried every 2 to
10 s, reconnected, and ran round 45 at block 15632 on the same process (no
supervisor restart, no traceback).

### Running scores are tied to one chain, subnet and registration

`scores.json` records the genesis hash, the netuid and the block the subnet
was registered at. If any of them differs (a purged dev chain keeps its
genesis hash, so the registration block catches that), the book starts from
zero. Per uid it keeps the hotkey and the neuron's `block_at_registration`, so
a new hotkey or a re-registration starts at S = 0, and uids that left the
miner set are dropped. The first start of this code found the old,
identity-free file and reset it (`scores in .../scores.json are for chain None
... starting from zero`), which is why S restarts at 0.1 in round 43 below.

### Reproducible verdicts

Each verdict line carries `status`, `source_sha256`, `object_sha256` (the
task object), `flags`, `checker_version`, the `deadline_block`, the
`answer_block` and `response_sha256`. The validator stores, per round:

- `sources/r<round>/<sha256>.c`: every answer within the 64 KiB cap,
  on-time or late (a `too_large` answer logs only its hash),
- `sources/r<round>/resp-<sha256>.json`: the exact body and btauth headers of
  each miner-signed poll response, so anyone can check with
  `link.audit_response` that the hotkey on a line really sent that source.

Rounds older than `--keep-source-rounds` (default 24: a day at testnet's
72-minute tempo) are deleted after each round; at 255 miners x 8 x 64 KiB
that caps the store near 3 GB in the worst case. The replay script takes the
same window: with no arguments it replays every round still stored. It
accepts the pre-checker reasons (`no_answer`, `too_large`, `late`) without
recompiling, re-checks everything else, and verifies every signature:

```
$ cd subnet && python ../scripts/localnet/replay_verdicts.py
rounds [10, 11, 14, 15, 16]: 128 lines
  late (source kept): 1
  no_answer: 10
  re-checked, identical: 117
  signature verified: 118
```

### Adversarial sources

`tests/subnet/adversarial_sources/` holds checker bypasses as data files:
top-level asm spelled by token pasting and emitting the target bytes,
`%:pragma` (digraph), `??=pragma` (trigraph), `__attribute((optimize))`, a
`_Pragma` assembled by token pasting, a computed `#include`, and a
~200-byte macro bomb that expands to 100,000 statements.
`test_adversarial_sources.py` runs each against every configured `Checker`
and expects no exact match, an outright reject (all but the bomb), and under
8 s per check. The target is compiled at -O0 but issued as an O2 task, so only
a source that changes codegen or emits raw bytes can match it.

- Dev checker: marked xfail. Five of the seven score `exact=True` on it (the
  token-pasted asm, both pragma spellings, `__attribute`, the pasted
  `_Pragma`), and the bomb runs into the 10 s compile limit. This is why the
  dev checker refuses non-local endpoints.
- kober.checker (branch `lead/checker` at 3d0307b, run through
  `KOBER_ADVERSARIAL_CHECKER=module:factory`): 7 of 7 pass; the rejects are
  `banned_token:__asm__`, `banned_directive:pragma` (both),
  `banned_token:trigraph`, `banned_attribute:optimize`,
  `banned_include:computed`, and `preprocessed_too_large` for the bomb in
  0.11 s. Add it to `CHECKERS` in the test when it is wired in.

### The floor has to be measured with near-miss credit

`floor = 0.05` in the Season config is a placeholder. A miner with m = 0.99 on
every task and no exact match converges to S = 0.2 x 0.9^2 = 0.162 and clears
it (alone it would take 0.112 / 7.6 = 1.47% of emission;
`test_near_miss_only_miner_earns_nothing_at_measured_floor`). So F has to be
the higher of the reference (floor) miner's and the retrieval attacker's
converged running score, **measured with this same `task_score`, near-miss
credit included**. That measurement is the floor-miner work; whatever F it
yields goes into the Season config and so into the committed hash.

Tests: `cd subnet && .venv/bin/pytest` (on a Mac, in the container:
`scripts/localnet/container.sh exec 'cd subnet && $UV_PROJECT_ENVIRONMENT/bin/pytest -q ../tests/subnet'`)
-> **118 passed, 6 xfailed, 1 xpassed** (one container run, with the neurons
busy, gave 5 xfailed and 2 xpassed: a dev-checker case whose outcome depends
on its compile time limit under emulation; the dev checker's cases are
non-strict xfails)
(the dev checker on the adversarial sources; the xpass is the computed
include, which the dev compile rejects). Covered: scoring edge cases, sybil
split, near-miss farming, ScoreBook identity, the async protocol, stake gate,
signed answers and size caps against an in-process miner, lateness by block,
the dev-only guard on real endpoints, relocation masking, two checkers
producing identical verdict records, real GCC 13 compiles. Added in r3
(`test_rounds.py` and `test_transport.py`): the dev-chain guard against a
lite node of testnet or finney and a non-Alice sudo, a checker that raises
for one miner, not-judged verdicts left out of B, one line per task across a
retry and a restart, the epoch deadline, a round joined too late, source
pruning, the caller gate (axon, stale weights, relative stake), 100 hanging
axons, a re-sent batch, a poll on the deadline block, a slow miner with one
on-time and one late answer, and the signed-response audit.

## Evidence (r3): the answer window run live, on the Mac container

Fresh genesis in the container (`container.sh up`, `start.sh`,
`bootstrap.sh`, `run-neurons.sh`), captured Sun Dec 6, 2026, 8:54 to 9:13 PM
PT. Validator log lines (`round 9` is the fresh validator's first round,
refused by every miner until its first weight set; rounds 6 to 8 and 13 were
joined mid-epoch and skipped):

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

**The slow miner, round 15** (miner4, `--answer-offsets=-100,10`):

```
miner4: task da6e23994c0ff held until block 4317 (deadline 4417) ... released at block 4317
miner4: task f1fe5b654f21f held until block 4427 (deadline 4417) ... released at block 4427
```

Its verdict lines (`verdicts.jsonl`, abridged):

```
{"answer_block":4324,"deadline_block":4417,"exact":true,"reject_reason":null,"status":"judged","s":1.0,
 "task_id":"da6e23994c0ff","uid":5,"w":6.928203,"response_sha256":"27717110...b7","source_sha256":"f9cbe3ba...ea",...}
{"answer_block":4433,"deadline_block":4417,"exact":false,"reject_reason":"late","status":"judged","s":0.0,
 "task_id":"f1fe5b654f21f","uid":5,"w":4.0,"response_sha256":"84a56819...2d","source_sha256":"32932e27...0f",...}
```

The answer released 100 blocks before the deadline was held by the validator
at 4324 and scored a match; the one released 10 blocks after it was received
at 4433 and logged `late`, with its source and signed response stored. The other six tasks were answered at block 4244. B = 0.894534 for
uid 5 that round. The weights were set at block 4434 (extrinsic
`4434-0002`), after the deadline:

```
{"round":15,"epoch_start_block":4192,"block":4236,"deadline_block":4417,"verdict_lines":32,"errors":{},
 "batch":{"2":1.0,"3":0.023718,"4":0.0,"5":0.894534},"running":{"2":0.3439,"3":0.008514,"4":0.0,"5":0.220701},
 "weights":{"0":0.938868,"2":0.045711,"5":0.01542},"extrinsic":"4434-0002"}
```

On chain after round 16's set (`btcli query weights --netuid 2 --json`):
`{"1":{"0":0.921315,"2":0.054631,"5":0.024054}}`; the log has
`{"0":0.921306,"2":0.054636,"5":0.024058}` (u16 quantization).

In earlier rounds 10 and 11 the slow miner held its second task 230 blocks
after the batch arrived, which landed past the 25-block grace and was logged
`no_answer`; the offsets are now taken from the task's `deadline_block`.

**Fault isolation, the r2 review scenarios re-run** (in-process, real
Miner apps):

- `retry_dup.py` (a checker that raises on miner B's tasks for its first
  three calls, then the round run a second time as a retry): every
  (uid, task) has exactly 1 line, all `judged` (the raising check was
  retried once and judged), one deadline `[1225]` for the round and its
  retry, and the retry wrote 0 lines. In r2 the same script gave 2 lines per
  task for miner A and deadlines 1226 and 1233.
- `pool.py` (100 axons that accept and hang, then one honest miner, on the
  validator's session): `honest miner issue accepted: True after 0.2 s`. In
  r2: refused after 20.5 s.
- `relay.py`: see "Who may send tasks" above.

## Evidence (r2, Linux host): weights set on chain from real verdicts

From the previous revision on the Linux host (that chain no longer exists;
its verdict lines predate `status` and `response_sha256`).
Run: `start.sh`, `bootstrap.sh`, `run-neurons.sh`; validator log
`~/.kober-localnet/logs/validator.log`. Captured Sun Dec 6, 2026, 8:58 to
9:05 PM PT.

Config hash committed at validator startup (`Commitments.set_commitment`,
signed by the validator hotkey, extrinsic `15013-0002`). It equals
`SEASON_1.commitment_payload()` now that `checker_version` is in the config:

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

Verdict lines, round 46 (`verdicts.jsonl`), one per miner:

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

The weight vector the validator set (`weights.jsonl`), round 46:

```
{"batch":{"2":1.0,"3":0.041551,"4":0.0},"block":15994,"burn_uid":0,"config_hash":"09928be9...","deadline_block":16219,
 "event":"set_weights","extrinsic":"15998-0002","q":{"2":0.2939,"3":0.0,"4":0.0},"round":46,
 "running":{"2":0.3439,"3":0.011286,"4":0.0},"success":true,"utilisation":0.038671,
 "weights":{"0":0.961329,"2":0.038671}}
```

Check: S = 0.3439 (= 1 - 0.9^4, four rounds since the reset), q = S - 0.05 =
0.2939, U = q / 7.6 = 0.038671. The one miner above the floor gets all of U;
the owner burn UID 0 gets 1 - U. The near-miss stub (S = 0.011) stays under
the floor and earns nothing.

On chain, after round 46's set and before round 47's:

```
$ btcli query weights --netuid 2 --json
{ "1": { "0": 0.96133253142832, "2": 0.03866746857168004 } }
```

Metagraph after the epoch at block 16351 (which ran on round 46's weights):

```
uid 0  incentive 0.961318   (owner hotkey: burn UID)
uid 1  dividends 1.0        (validator)
uid 2  incentive 0.038666   (echo_oracle, dev oracle)
uid 3  incentive 0          (llm_stub)
uid 4  incentive 0          (null)
```

Yuma turned the validator's vector into incentive one for one (to u16
precision).

**The burn is real.** The metagraph lists an "emission" for uid 0, which reads
as if the owner were paid for the burn weight. It is not. Across the epoch at
block 16351 (stake read at blocks 16350 and 16352):

| uid | listed emission | alpha stake change |
| --- | ---: | ---: |
| 0 (owner, burn UID) | 141.89 | **+64.80** = the 18% owner cut of 360, nothing for the burn weight |
| 1 (validator) | 147.60 | +147.60 |
| 2 (echo_oracle) | 5.71 | +5.71 |

Miner incentive routed to the subnet owner's own hotkey is recycled by the
chain (proposal 4.5 step 4).

Earlier run (rounds 9 to 41, synchronous protocol, before these fixes): two
bugs showed up and were fixed. A validator restart re-scored round 14 (rounds
are now the chain's epoch index, with the last scored round in
`scores.json`), and round 15 crashed on the chain's 100-block weights rate
limit (the validator now waits it out and retries within the epoch).

## Testnet weight limits (read-only)

The design sometimes puts 100% of the weight on one UID (the burn) and often
sets a single nonzero miner weight, so the subnet's `max_weights_limit` and
`min_allowed_weights` must allow `{burn: 1.0}`. Read from testnet (no wallet,
no transaction) Sun Dec 6, 2026, about 8:30 PM PT, block 8,605,657, spec 499,
across all 682 subnets:

| (`MaxWeightsLimit`, `MinAllowedWeights`) | subnets |
| --- | ---: |
| (65535, 1) | 669 |
| (1000, 1024) | 7 |
| (65535, 8) | 2 |
| (511, 64), (65535, 5), (65535, 100), (65535, 2) | 1 each |

The 8 newest subnets (netuids 674 to 681) all have (65535, 1). 65535 means no
single weight is capped (`max_weight_limit / 65535` of the normalised total),
and a minimum of 1 entry allows a one-UID vector. So a freshly registered
Kober subnet accepts `{burn: 1.0}` as it is. Re-read both right after
registering; if either differs, pad the vector with zero-weight UIDs or ask
for the limits to be changed before the first set.

## Commit-reveal on localnet

Commit-reveal is **on** by default for a new subnet (`commit_reveal_weights_enabled:
true`, `commit_reveal_period: 1`). The SDK's `SetWeights` then submits a
drand-timelocked commit instead of plain weights. On this localnet the commits
were accepted but **never revealed**: the reveal needs drand pulses on chain,
and the node's drand offchain worker stalls (`Drand: HTTP Deadline Reached`
3,600+ times in under two hours; one endpoint,
`api.drand.secureweb3.com:6875`, is unreachable from here, the others answer
curl in 0.06-1 s but the worker has a 1 s budget and fetches up to 50 rounds
per block). Captured before switching it off:

```
$ btcli query timelocked-weight-commits --netuid 2 --json
{'12': [{'hotkey': '5DsiRWjX...', 'commit_block': 3968, 'reveal_round': 34601749, 'reveals_at': '2026-12-07T01:56:51+00:00'}],
 '13': [{'hotkey': '5DsiRWjX...', 'commit_block': 4327, 'reveal_round': 34601779, 'reveals_at': '2026-12-07T01:58:21+00:00'}]}
$ btcli query weights --netuid 2 --json
{}
Drand.LastStoredRound 34599628 at block 4340   (2,100+ rounds behind the reveal rounds)
```

The epoch-11 commit vanished unrevealed. So `bootstrap.sh` turns commit-reveal
off on the localnet (`KOBER_LOCALNET_COMMIT_REVEAL=true` keeps it on). Testnet
has a live drand feed; the proposal's "commit-reveal on" stands for testnet and
must be re-verified there.

## Testnet registration facts (read-only)

Queried Sun Dec 6, 2026, 5:55 PM PT (2026-12-07T01:55Z), no wallet, no transaction:

| Fact | Value | Source |
| --- | --- | --- |
| Subnet lock cost | **1.0 testTAO** (1,000,000,000 rao) | `btcli query subnet-registration-cost --network test`; RPC `subnetInfo_getLockCost` |
| `NetworkMinLockCost` | 1.0 testTAO | storage |
| `NetworkLastLockCost` | 1.0 testTAO | storage |
| `NetworkLockReductionInterval` | 100 blocks | storage |
| `NetworkRateLimit` | **720 blocks (~2.4 h at 12 s)** | storage |
| Last subnet registration | block 8,604,777 (746 blocks before the query block 8,605,523, so the window was open) | `LastRateLimitedBlock(NetworkLastRegistered)` |
| Subnets | 682 registered, limit 1,024 | `TotalNetworks`, `SubnetLimit` |
| Runtime spec | 499 | `state_getRuntimeVersion` |

Testnet's rate limit (720 blocks) is much shorter than the mainnet docs'
7,200, and the lock sits at its 1 testTAO floor. Re-query right before
registering.

## Open issues

- The dev task source and checker are placeholders for kober.taskgen and
  kober.checker; wire them in through `load_components` in `validator.py`,
  set the Season's `checker_version` to the real checker's version, and add
  the real checker to `CHECKERS` in `test_adversarial_sources.py`. The
  validator already skips `status = not_judged` verdicts.
- F = 0.05 is a placeholder until the floor miner and the attacker are
  measured with the same task score (see above).
- Commit-reveal is unproven until testnet.
- One validator only. Section 6 of the proposal asks for several before any
  testnet transaction, and the rank-correlation and Yuma-clipping checks of
  4.7 need at least two. The shared epoch deadline is in place for that.
- A fresh validator's first round scores every miner `no_answer` (miners
  refuse it until its first weight set), which costs each miner one EMA step
  at that validator.
- A miner's axon is read once per round: one that moves its axon mid-round
  is reached again only next round (round 14 above).
- Source pruning is covered by tests; the live run has not yet reached 24
  rounds.
- The long-horizon tier (2 tasks, 3-tempo deadline) is config only.
- `llm_stub` calls no model; it imitates a near-miss answer from the dev seed.
