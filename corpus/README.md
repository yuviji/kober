# Corpus

The Proving Ground's public corpus: 1,290 single-function C units extracted from musl, BearSSL, Monocypher and zlib. Versions, upstream commits, archive checksums and licences are in `manifest.json` and `docs/taskgen.md`.

**Every unit is an altered extract, not the original software.** `kober/taskgen/corpus_build.py` preprocesses each upstream source file, regenerates it as plain C with no comments or `#include`, and keeps one function with only the types, helpers and data it references. Code the build dropped or rewrote is not the upstream's. Tasks built from these units are altered again (fused, mutated, renamed) by `kober/taskgen`, so nothing here is the original musl, BearSSL, Monocypher or zlib. This marks the units as altered, as zlib's licence (clause 2) and the other licences' terms ask.

- `units/<lib>/<file>__<function>.c`: the units.
- `index.json`: id, source file, function, SPDX expression, origin files and instruction counts per unit.
- `manifest.json`: for each project, the pinned archive and every upstream file that contributed, with sha256 and SPDX id.
- `licenses/` and `notices/`: each project's licence text and the verbatim copyright notice of every contributing file. `NOTICES.txt` is both in one file; every task names it and its sha256. Rebuild it with `uv run python -m kober.taskgen.notices > corpus/NOTICES.txt`.
- `sample-tasks/`: the 32 public demo tasks (see `docs/taskgen.md`).
