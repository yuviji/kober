# Kober

Kober is a Bittensor subnet for **matching decompilation**. A miner is given a compiled x86-64 function and must
return C source that, built with the pinned toolchain and flags, reproduces that function's machine code byte for
byte. Validators never run miner code and never judge style. They compile each answer in a sandbox, compare the
bytes, and pay for exact matches. Each miner works on its own private, mutated tasks (the Proving Ground), so
miners cannot copy each other's answers.

Built for the 2026 Bittensor Global Hackathon, Track 1 (Build a Subnet), by the Kober team.

## What the prototype shows

- **The checker** (`kober/checker/`, `kober verify`). It applies a source allow-list (libclang), then compiles the
  candidate with a pinned GCC 13.3.0 inside a bubblewrap sandbox with no network and resource limits. It
  extracts the target symbol with its relocations and read-only data and compares them exactly. Near misses get
  a similarity score `m`. Every result is a verdict record that any honest validator reproduces the same way.
- **The Proving Ground** (`kober/taskgen/`). Per-miner tasks are generated from a permissively licensed corpus
  (1,290 functions from musl, BearSSL, Monocypher and zlib). Fragments are fused, mutated and renamed, and a
  task is issued only if it compiles, its bytes differ from the source, and it sits far from every corpus
  function.
- **Reference and adversarial miners.** A public floor miner sets the Season floor F. A retrieval-inversion
  attacker tests whether tasks can be traced back to the corpus. There is also a local search miner and an
  LLM agent miner.
- **Subnet neurons** (`subnet/kober_subnet/`). The validator and miners implement the Season 1 scoring: batch
  score, running score, floor, utilisation, and a burn of the unpaid share to UID 0. The validator commits the
  Season config hash on chain and sets weights with commit-reveal.
- **The judge page** (`web/`). It walks through one real, checker-verified pair: the target function, the
  pinned compile, the byte diff, a near miss, and the testnet round data.

## Status (Dec 21, 2026)

- **Live on Bittensor testnet as NetUID 691.** Two validators (UIDs 2 and 3) and three miners (UIDs 4, 5 and 6)
  are registered. They run in scoring sessions, not around the clock.
- **Three rounds have been scored end to end with commit-reveal.** In each one, the validators issued private
  pool tasks, the pinned checker judged every answer, and timelocked weights were committed. Rounds 122 and 271
  were checked as revealed on chain. Round 272 was committed with a drand reveal round, and its reveal had not
  been checked when the run stopped.
- **The measured Season floor is F = 0.0.** On the full 200-task run, the public floor miner made 0 exact
  matches and 0 paid answers; its best m was 0.895 ([docs/floor/season1-floor.json](docs/floor/season1-floor.json)).

| Round | Best miner | Best m | Exact matches | Weights |
| --- | --- | --- | --- | --- |
| 122 | UID 4, public floor miner | 0.80 | 0 | `{0: 1.0}` (burn UID) |
| 271 | UID 4, xAI Grok agent miner | 0.8995 | 0 | `{0: 1.0}` (burn UID) |
| 272 | UID 4, xAI Grok agent miner | 0.697 | 0 | `{0: 1.0}` (burn UID) |

**No miner has crossed the 0.9 pay line yet** (an exact match earns 1.0; near-miss credit starts at m = 0.9 and
is capped at 0.2). So every validator sent all of its weight to the burn UID, with utilisation 0. The 0.8995 in
round 271 is the checker's length bound, not a near miss: the candidate's instruction count falls just outside the
10% window, and its true edit similarity is about 0.1 ([docs/miners.md](docs/miners.md)).

**Caveat.** The miners run on the validators' own host and publish loopback axons, because no public miner
host was available. Each verdict from them is marked `colocated: true`.

Records: [STATUS.md](STATUS.md) (round 122, and rounds 271 and 272),
[docs/testnet-llm-round.json](docs/testnet-llm-round.json), [docs/testnet-evidence.md](docs/testnet-evidence.md).

## Setup

### Prerequisites

- Linux on x86-64. The checker refuses to give Season verdicts under emulation. For other hosts, see
  [docs/dev.md](docs/dev.md).
- [uv](https://docs.astral.sh/uv/). It installs the Python it needs: 3.11+ for the checker, 3.12 or 3.13 for
  the subnet.
- `bwrap` (bubblewrap) and `prlimit` (util-linux), for the compile sandbox. On Debian and Ubuntu, install them
  with `sudo apt install bubblewrap util-linux`. On Ubuntu with AppArmor's user-namespace restriction, also run
  `sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=0`.
- Node.js 20 or newer, for the judge page.
- Network access the first time, to download the pinned compiler (about 37 MB).

### Install and test

```sh
git clone <this repo> kober && cd kober
uv sync
./toolchain/fetch.sh                 # pinned GCC 13.3.0-16 from sha256-pinned .debs, into ~/.cache/kober/toolchain
uv run kober toolchain info          # prints the toolchain id and the full checker_version
uv run pytest -q tests/checker tests/floor tests/agent
uv run pytest -q tests/taskgen -m "not slow"
(cd subnet && uv sync && uv run pytest -q ../tests/subnet)
```

The agent tests use a fake API key and replace the HTTP client, so they make no paid calls.

### Check a match yourself

To compile the judge page's target function and verify the recovered C against it:

```sh
uv run kober compile web/pairs/hash31/target.c --opt O2 -o /tmp/hash31.o
uv run kober verify /tmp/hash31.o web/pairs/hash31/recovered.c --symbol hash31 --opt O2
# MATCH     hash31  -O2  identical bytes, relocations and rodata
uv run kober verify /tmp/hash31.o web/pairs/hash31/near.c --symbol hash31 --opt O2
# NO MATCH  hash31  m=0.941176
uv run kober disasm /tmp/hash31.o --symbol hash31
```

To verify a Proving Ground sample task (public demo seed) against its reference source:

```sh
T=corpus/sample-tasks/0f7c21d78a40dd3bbc18d7a2
uv run kober verify $T/target.o $T/secret.c --symbol fn_f86311f25d --opt O1 --header $T/context.h
```

`kober verify` prints a one-line summary to stderr and the JSON verdict to stdout. It exits with 0 on an exact
match, 1 otherwise, 2 if the target or toolchain is unusable, and 3 if this machine could not judge the
candidate. The symbol and tier for each sample are in its `task.json`. See [docs/checker.md](docs/checker.md).

### Run the judge page

```sh
cd web
npm ci
npm run build
npx next start -p 3000               # http://localhost:3000
```

`npm run dev` runs it with hot reload. The page needs no environment variables. Its data is generated JSON in
`web/data/`, and the build fails if a pair's bytes or verdict do not check out ([web/README.md](web/README.md)).

## Running on testnet

A testnet validator needs a registered hotkey with a validator permit and stake. It also needs a private task
pool, generated from its own seed on an x86-64 host. Read [docs/testnet.md](docs/testnet.md) first: it covers
registration, permits, commit-reveal, how to generate a pool, and the validator command line. The scripts used
for NetUID 691 are in [scripts/testnet/](scripts/testnet/): `start-validators.sh`, `start-miners.sh`,
`stop-all.sh`, `reveal_check.py` and `snapshot.py`. Each script's header says what it expects. They assume this
deployment's wallet names and run everything in tmux on one host.

A miner, from `subnet/`:

```sh
cd subnet
uv run python -m kober_subnet.miner --strategy floor \
  --wallet <wallet> --hotkey <hotkey> --netuid 691 --network test --ip <public ip> --port 8091
```

`--strategy` is one of `floor` (the public reference miner), `local` (a non-paid search miner), `baseline`,
`agent`, `llm`, `null`, `echo_oracle` or `llm_stub`. See [docs/miners.md](docs/miners.md).

**LLM agent miner.** `--strategy agent` uses xAI Grok in a compile-and-diff loop. It needs `XAI_API_KEY` in the
environment and **costs money**: every request first reserves its worst-case cost in a persistent spend ledger,
and the miner stops calling the model when the cap is reached.

```sh
XAI_API_KEY=... uv run python -m kober_subnet.miner --strategy agent \
  --model grok-4.7 --max-usd 5 \
  --wallet <wallet> --hotkey <hotkey> --netuid 691 --network test --ip <public ip> --port 8091
```

- `--model` is the xAI model id. The default is `grok-4.7`; the live rounds used `grok-4.20-0309-non-reasoning`.
- `--max-usd` is the hard USD cap. It is required unless `KOBER_LLM_MAX_USD` is set or the ledger already has a cap.
- `--spend-file` sets the ledger path (default `/tmp/kober-llm-spend.json`).
- `--reasoning-effort` is optional.

The other environment variables are listed in [.env.example](.env.example).

To run a whole loop locally without testnet (a localnet node, a validator and four miners), see
[docs/localnet.md](docs/localnet.md).

## Repository map

| Path | What it is |
| --- | --- |
| `kober/checker/` | Allow-list, sandboxed compile, ELF extraction, exact comparison, similarity score, verdict record |
| `kober/cli.py` | The `kober` command: `verify`, `compile`, `disasm`, `toolchain`, `checker-version` |
| `kober/taskgen/` | Proving Ground task generation: corpus build, mutation, strip, gates, pool emission |
| `kober/floor/` | Public reference (floor) miner, local search miner, floor measurement |
| `kober/agent/` | LLM agent loop, spend ledger, xAI model client |
| `subnet/kober_subnet/` | Validator and miner neurons, Season 1 scoring and config, miner strategies |
| `toolchain/` | Pinned compiler lock (`packages.lock`), `fetch.sh`, freestanding headers, parity tools |
| `corpus/` | Public C corpus units, licences and notices, 32 public sample tasks |
| `web/` | Judge page (Next.js) and the scripts that generate its verified data |
| `scripts/localnet/`, `scripts/testnet/` | Localnet and testnet run scripts |
| `tests/` | Checker, task generation, floor, agent and subnet tests |
| `docs/` | Design and measurement write-ups (below) |

## Docs

- [docs/checker.md](docs/checker.md): the compile command, what is pinned, the pipeline, and what a match does not cover.
- [docs/taskgen.md](docs/taskgen.md): corpus, mutation grammar, gates, attacker measurements, and the Season 1 floor F.
- [docs/floor.md](docs/floor.md): the public reference miner and how F is measured.
- [docs/miners.md](docs/miners.md): miner strategies, the LLM agent miner and its measured results.
- [docs/attacks.md](docs/attacks.md): attacks on the subnet code, and what held.
- [docs/testnet.md](docs/testnet.md) and [docs/testnet-evidence.md](docs/testnet-evidence.md): NetUID 691 setup and evidence.
- [docs/localnet.md](docs/localnet.md) and [docs/localnet-evidence.md](docs/localnet-evidence.md): the localnet loop.
- [docs/dev.md](docs/dev.md) and [docs/toolchain-parity.md](docs/toolchain-parity.md): dev container and toolchain parity.

## Known limits

- No miner has earned weight on testnet yet. The measured floor is 0, and the best answers so far are below the
  0.9 pay line.
- The miners are co-located with the validators on loopback. A public miner host is still open.
- Below about 0.9, the checker's m is mostly a length bound rather than a true similarity (see
  [docs/miners.md](docs/miners.md)).
- The posted-lot customer page (the Docket) is not built yet.

## Licence

The project metadata declares MIT. Corpus units keep their upstream licences: see `corpus/licenses/`,
`corpus/notices/` and `corpus/NOTICES.txt`.
