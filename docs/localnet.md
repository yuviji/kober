# Kober localnet

A local subtensor chain on this box, the Kober subnet on it, one validator and
three miners, and weights set on chain from real compile-and-compare verdicts.
No Docker.

## Shortest path to a chain (what we found, Dec 6, 2026)

- The chain repo moved from `opentensor/subtensor` to `RaoFoundation/subtensor`.
  Its GitHub releases (latest `v498`, pre-release `v499`) ship only the runtime
  wasm and manifests, **no node binary**.
- The official route is the Docker image
  `ghcr.io/raofoundation/subtensor-localnet:<tag>`. It contains prebuilt
  `node-subtensor` binaries for both the fast-blocks and normal runtimes.
- With no Docker, `scripts/localnet/fetch_node.py` reads the image straight
  from the ghcr.io registry API (anonymous pull token), checks every layer's
  sha256 against the manifest, and extracts only `target/` (the two binaries
  and their wasm). About 70 MB, **14 s**. No Rust build (a multi-GB build is
  the wrong trade on a box with ~6 GB free RAM).
- Pinned: tag `testnet`, manifest
  `sha256:2f52022563f13a0e3912dc0c1b7f4588e353923e029e89acbaf3fcbd889faed6`,
  node `4.0.0-dev-3efc1d78cd9`, runtime spec **499**, the same spec testnet
  ran when queried (Dec 6, 2026, 5:56 PM PT).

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
3. Three nodes would cost ~3x the memory on a shared box.

Node memory: ~0.6 GB RSS after the caches were capped (`--db-cache 128
--trie-cache-size 64MiB`); before the cap it grew past 1.2 GB within an hour.

## Commands

All scripts read `scripts/localnet/env.sh`. Everything they start runs in its
own session (`setsid nohup`) and survives the shell that started it. State,
logs and pid files live in `~/.kober-localnet/`.

```bash
scripts/localnet/start.sh            # fetch binary if missing, start node (resumes chain state)
scripts/localnet/start.sh --purge    # fresh genesis
scripts/localnet/bootstrap.sh        # wallets, funding, subnet, tempo, registrations, stake (idempotent)
scripts/localnet/run-neurons.sh      # validator + 3 miners
scripts/localnet/status.sh           # pids, RSS, chain head
scripts/localnet/stop.sh neurons     # stop validator and miners only
scripts/localnet/stop.sh             # stop everything
```

Ports: RPC `KOBER_LOCALNET_PORT` (default 9944), p2p `KOBER_LOCALNET_P2P`
(30334), miners `KOBER_MINER_BASE_PORT`.. (8101-8103). `start.sh` refuses to
start if a port is taken and tells you which variable to change. Other knobs:
`KOBER_LOCALNET_HOME`, `KOBER_LOCALNET_TAG`, `KOBER_LOCALNET_FAST=False`
(normal runtime constants, 12 s blocks), `KOBER_LOCALNET_SEAL_MS`,
`KOBER_LOCALNET_TEMPO` (default 360), `KOBER_LOCALNET_COMMIT_REVEAL`.

**After a reboot or a killed session:** `scripts/localnet/start.sh` (no
`--purge`) resumes the chain, then `scripts/localnet/run-neurons.sh`. The
validator keeps running scores in `~/.kober-localnet/validator/scores.json`
and resumes after the last round it scored.

Timing from a clean `start.sh --purge` to a bootstrapped subnet: **208 s**
(each btcli call is ~1.5 s; registrations wait for the shield).

## Wallets and SDK

- `subnet/` is its own uv project: `bittensor==11.3.8` (it ships `btcli`;
  the separate `bittensor-cli` package is marked superseded), `aiohttp`.
  `cd subnet && uv sync`.
- Throwaway localnet wallets, no password, in `~/.bittensor/wallets/`:
  `kober-local-owner`, `kober-local-validator`, `kober-local-miner1..3`, and
  `kober-local-alice` (regenerated from the public Substrate dev seed; only
  funded on a dev chain). `/workspace/testnet-wallets/` is never touched.
- bittensor 11 has **no axon/dendrite**. Miners publish `ip:port` with
  `ServeAxon`; the validator calls them over plain HTTP with requests signed
  by its hotkey (`bittensor.http_auth`, btauth/1), and miners answer only
  hotkeys holding a validator permit. The chain rejects `127.0.0.1` in
  `serve_axon` (`An invalid IP address is passed to the serve function`), so
  miners bind the box's private address.

Bootstrap result (netuid 2):

| uid | wallet | role |
| --- | --- | --- |
| 0 | kober-local-owner | subnet owner hotkey = **burn UID** |
| 1 | kober-local-validator | validator, 500 TAO staked |
| 2 | kober-local-miner1 | `echo_oracle` (dev-only, knows the dev answers) |
| 3 | kober-local-miner2 | `llm_stub` (right shape, one wrong constant) |
| 4 | kober-local-miner3 | `null` (not C) |

Localnet-only chain changes, all in `bootstrap.sh`: a fresh subnet gets tempo
10, which sits permanently inside the 10-block admin freeze window, so
`sudo.py` (Alice, refuses any non-local endpoint) opens the window, sets tempo
360 and closes it again. At 250 ms blocks a 360-block tempo is 90 s. The
subnet's display name `omron` is a default assigned by the dev chain, not ours.

## The subnet code

`subnet/kober_subnet/`:

- `config.py`: Season 1 as a frozen dataclass. Canonical JSON (sorted keys,
  compact, ASCII) -> sha256 = the config hash. `Q_target = target_miners * (1 -
  F) = 8 * 0.95 = 7.6`: the sum of `q` when 8 miners each match every task (B =
  1 every tempo, so S converges to 1 and q = 1 - F).
- `scoring.py`: task score, task weight, batch score, EMA, floor, utilisation,
  squared weights, burn remainder. Pure functions.
- `protocol.py`: `TaskRequest` (task_id, round, object bytes base64, symbol,
  tier, flags, context header, deadline block) and `TaskResponse` (C source).
- `interfaces.py`: `TaskSource.batch(hotkey, tempo) -> list[Task]` and
  `Checker.check(task, source) -> Verdict`, the seams for kober.taskgen and
  kober.checker.
- `dev/`: `DevTaskSource` (8 hand-written C templates, constants drawn from
  H(seed, hotkey, tempo, index), compiled with `/usr/bin/gcc-13`, gated at 12
  instructions) and `GccExactChecker` (compile the answer the same way, mask
  relocation sites, compare bytes and relocations; instruction edit distance
  for m). Dev only: a token blacklist instead of libclang, rlimits instead of a
  sandbox, `.rodata` behind a relocation compared by name. The dev task
  grammar is tiny and public, so it is trivially invertible; it drives the loop
  until taskgen lands.
- `validator.py`, `miner.py`, `miners/`.

Tests: `cd subnet && .venv/bin/pytest` -> 61 passed (scoring edge cases,
sybil split, adversarial sources, relocation masking, two checkers producing
identical verdict records, real GCC 13 compiles).

## Evidence: weights set on chain from real verdicts

Run: `start.sh`, `bootstrap.sh`, `run-neurons.sh`; validator log
`~/.kober-localnet/logs/validator.log`.

Config hash committed at validator startup (legacy `Commitments.set_commitment`,
signed by the validator hotkey, extrinsic `3275-0004`), read back:

```
$ btcli query commitment --netuid 2 --hotkey 5DsiRWjXMCjzNSbapEcyaNnC1rAVvhF6X9yFaEPFhCmd4rx4 --json
{ "block": 3275,
  "data": "kober:cfg:182f816dd67ebd515c808ba65484b550a8efd89cb1fb16e7c9f08b8338909f74",
  "fields": [ { "Raw74": "0x6b6f6265723a6366673a..." } ] }
```

Verdicts, one canonical JSON line per task (`~/.kober-localnet/validator/verdicts.jsonl`), round 14:

```
{"checker_version":"dev-gcc-exact/0.1 (gcc-13 (Debian 13.3.0-16) 13.3.0)","exact":true,"hotkey":"5F1ao9oV...","instruction_count":37,"m":1.0,"reject_reason":null,"round":14,"s":1.0,"task_id":"0139e32ee9a3e","tier":"O1","uid":2,...,"w":6.082763}
{"checker_version":"dev-gcc-exact/0.1 (gcc-13 (Debian 13.3.0-16) 13.3.0)","exact":false,"hotkey":"5FTwNEqT...","instruction_count":36,"m":0.0,"reject_reason":"compile_error","round":14,"s":0.0,"task_id":"dd30bf104c4be","tier":"O0","uid":4,...,"w":3.0}
```

Rounds 9-16 (216 verdicts, 8 tasks x 3 miners x 9 batches): uid 2 `exact`
72/72; uid 3 compiled 72/72, matched 0, m between 0.234 and 0.971, near-miss
credit on 56/72; uid 4 `compile_error` 72/72.

The weight vector the validator set (`weights.jsonl`), round 14:

```
{"batch":{"2":1.0,"3":0.034495,"4":0.0},"burn_uid":0,"config_hash":"182f816d...","event":"set_weights",
 "extrinsic":"5048-0002","q":{"2":0.418559,"3":0.0,"4":0.0},"round":14,
 "running":{"2":0.468559,"3":0.011439,"4":0.0},"success":true,"utilisation":0.055074,
 "weights":{"0":0.944926,"2":0.055074}}
```

Check: S = 0.468559, q = S - 0.05 = 0.418559, U = q / 7.6 = 0.055074; the
one miner above the floor gets all of U, the owner burn UID 0 gets 1 - U. The
near-miss stub's running score (0.011) stays under the floor, so it earns
nothing, as designed.

On chain:

```
$ btcli query weights --netuid 2 --json
{ "1": { "0": 0.9449210583231202, "2": 0.05507894167687982 } }

$ btcli query metagraph --netuid 2 --json   (after the epoch at block 5191)
uid 0  incentive 61925/65535 = 0.9449   emission 139.47 α   (owner hotkey: burn UID)
uid 1  dividends 65535/65535            emission 147.60 α   (validator)
uid 2  incentive  3609/65535 = 0.0551   emission   8.13 α   (echo_oracle)
uid 3  incentive 0                      (llm_stub)
uid 4  incentive 0                      (null)
```

Yuma turned the validator's vector into incentive one for one.

Running score of the matching miner, round by round (`weights.jsonl`); it
climbs as 1 - 0.9^n, so a new hotkey needs many tempos to reach full weight:

| round | S uid 2 | S uid 3 | U = weight uid 2 | weight burn uid 0 |
| ---: | ---: | ---: | ---: | ---: |
| 9 | 0.1000 | 0.0028 | 0.0066 | 0.9934 |
| 10 | 0.1900 | 0.0048 | 0.0184 | 0.9816 |
| 11 | 0.2710 | 0.0062 | 0.0291 | 0.9709 |
| 12 | 0.3439 | 0.0079 | 0.0387 | 0.9613 |
| 13 | 0.4095 | 0.0089 | 0.0473 | 0.9527 |
| 14 | 0.4686 | 0.0114 | 0.0551 | 0.9449 |
| 14 (again) | 0.5217 | 0.0137 | 0.0621 | 0.9379 |
| 15 | 0.5695 | 0.0135 | not set | not set |
| 16 | 0.6126 | 0.0146 | 0.0740 | 0.9260 |

Two bugs showed up in this run and are fixed: a validator restart re-scored
round 14 (it now resumes after the last round in `scores.json`), and round 15
crashed on the chain's 100-block weights rate limit because it started 21
blocks after the re-run (the validator now waits the limit out, and a failed
round no longer stops it).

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

- Dev task source and checker are placeholders for kober.taskgen and
  kober.checker; wire them in through `interfaces.py`.
- Commit-reveal is unproven until testnet.
- Rounds are `block // tempo`, not aligned to the chain's epoch block.
- `llm_stub` calls no model; it imitates a near-miss answer.
