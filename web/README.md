# Kober judge page

One static page that walks the judge path: the target C function, the pinned
compile, the target bytes with an instruction diff against recovered C, the
testnet match slot, and the verify command.

## Run

```sh
npm ci
npm run dev          # http://localhost:3000
npm run lint
npm run build        # prerenders / as static HTML
npm start            # serve the production build
```

Node 20 or newer. No environment variables.

## Data

The page reads typed JSON from `data/`. The schema is in `lib/types.ts`.

- `data/hash31.json`: a `Pair`. Generated, never hand-edited.
- `data/testnet.json`: the scored rounds on NetUID 691, the round the page
  features, and the live exact match with the command that re-checks it.
  Written by `scripts/make_testnet.py` from the validators' records and
  read-only chain queries (`../scripts/testnet/reveal_events.py`,
  `snapshot.py`). Never hand-edited.

`lib/data.ts` fails the build if a pair's `target_sha256` is not the sha256
of `target_hex`, if its instruction bytes do not concatenate to `target_hex`,
or if `verdict.exact` disagrees with the bytes.

### Regenerate a pair

Each pair lives in `pairs/<id>/` as `target.c` and `recovered.c`. To rebuild
its JSON:

```sh
scripts/make-pair.sh hash31 hash31    # <pair-id> <symbol>
```

The script compiles both files with `/usr/bin/gcc-13` (Debian 13.3.0-16,
x86-64) and these flags:

```
-O2 -c -std=c11 -ffunction-sections -fno-asynchronous-unwind-tables -fcf-protection=none -fno-stack-protector -g0
```

It extracts `.text.<symbol>` from each object with `objcopy`, compares the two
with `cmp`, and disassembles them with `objdump -d -w -M intel`. If the bytes
differ, if the compiler is a different build, or if the function has
relocations, it exits non-zero and writes nothing. Running it again on an
unchanged pair produces an identical file.

`verdict.checker_version` is `pre-checker`: these verdicts come from stock
binutils, not the Kober checker. When the checker lands, it produces the
verdict instead.

The current pair: `target.c` and `recovered.c` both compile to the same 51
bytes, sha256
`3b6ed34ca7c313cc73969d84708c482f449a2b59b5c5f2af5203118835d4658a`.

## Deploy

- Framework: Next.js
- Root directory: `web`
- Environment variables: none

The page has no server code, so `output: "export"` in `next.config.ts` also
works if a plain static host is ever needed.
