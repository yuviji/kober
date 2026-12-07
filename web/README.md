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
- `data/testnet.json`: `{ "match": null }` until the subnet is registered on
  testnet and a miner lands a match. The page shows an empty state until then.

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

## Review log

Critic revision of 2026-12-06 (section 1 copy, the verify section, the copy
button, the build guard).

- **deslop** on the diff: nothing to cut. No restating comments, dead code or
  type escapes. The one remaining comment in `lib/data.ts` says why the guard
  exists.
- **impeccable audit**, scoped to the changed parts. The bundled detector found
  nothing in `CopyLine.module.css`, `page.tsx` or `page.module.css`. Checked by
  hand at 320, 390, 600 and 1440 px in headless Chrome:
  - Responsive: the page never scrolls sideways. Below 480 px the Copy button
    stacks under the command at full width. At 320 px the command scrolls
    inside its box (`-fno-asynchronous-unwind-tables` is wider than the box).
  - Accessibility: tabbing to Copy shows a 2 px ink ring on all four sides at
    390 and 1440 px. The button is at least 44 px tall. Grey note text on white
    is about 6.9:1, and paper on ink is about 17:1.
  - Open, P2: the expected hash is the evidence a judge compares against, but
    it sits in 13 px grey note text. This waits for the hero type pass.
  - Open, P3: "Debian gcc-13 13.3.0-16" is written in `page.tsx` as well as in
    `make-pair.sh`. When the pinned image lands, read it from `toolchain_id`.
  - Open, P3: while it reads "Copied", the button's accessible name is still
    "Copy verify command". The polite live region announces the copy.
  - Skipped: impeccable's `init` step, because it writes a `PRODUCT.md` and this
    pass touches `web/` only. The product brief lives in the repo root.
