"""Emit the ungated task distribution F is measured on (proposal 4.4, 4.5, 4.8).

"Ungated" here means exactly: the generator's mutants issued with every condition of proposal 4.3 step 2
and the issue gates of `kober.taskgen.gate` still on (compiles and defines the target, size limits,
`bytes_equal`, `close_to_original`, `close_to_corpus`, the helper gates, the corpus-data gate, header and
allow-list checks), and only the two gates that ask "can a free tool already solve this" off:

- the grammar-resample gate (`resample=None`, the generator's own switch for it);
- the reference-miner gate (`kober.floor.gate`, not wired into issue yet, so nothing to switch off).

That is the set a free tool is measured against before it is allowed to gate anything, and it contains no
unmutated or near-corpus functions. Each task's `secret.json` carries the real `sim_to_host`, `nn_sim` and
helper similarities the gates computed. A `distribution.json` marker records what the set is, so
`kober.floor.run` can label its report.

    PYTHONHASHSEED=0 uv run python -m kober.floor.ungated --hotkeys 25 --emit out/ungated

Seeds, hosts, donors and the per-hotkey task streams are the ones `kober.taskgen.measure` uses, so slot i of
hotkey h starts from the same first attempt as in the gated sample. Writes `<emit>/groups.json`
(hotkey -> task ids), which `kober.floor.run` uses to form batches. Resumes: hotkeys already in
`groups.json` are skipped.
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path

from kober.taskgen.measure import DEMO_SEED, emit_task, hotkey, load_task, run_hotkey, write_index
from kober.taskgen.pipeline import Generator

MARKER = "distribution.json"
GATES_OFF = ["grammar_resample", "reference_miner"]


def marker(tempo: int) -> dict:
    return {"distribution": "ungated", "gates_off": GATES_OFF, "seed": DEMO_SEED.decode(), "tempo": tempo,
            "note": "every other issue gate of kober.taskgen.gate stays on"}


class UngatedGenerator(Generator):
    def __init__(self):
        super().__init__(resample=None, workers=1)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--first-hotkey", type=int, default=0)
    ap.add_argument("--hotkeys", type=int, default=25, help="8 tasks each; 25 hotkeys is the proposal's 200-task sample")
    ap.add_argument("--tempo", type=int, default=0)
    ap.add_argument("--emit", type=Path, required=True)
    args = ap.parse_args()
    args.emit.mkdir(parents=True, exist_ok=True)
    mp = args.emit / MARKER
    if mp.exists() and json.loads(mp.read_text()) != marker(args.tempo):
        raise SystemExit(f"{mp} describes a different set; use an empty --emit directory")
    mp.write_text(json.dumps(marker(args.tempo), indent=1) + "\n")
    gp = args.emit / "groups.json"
    groups: dict[str, list[str]] = json.loads(gp.read_text()) if gp.exists() else {}
    gen = UngatedGenerator()
    keys = range(args.first_hotkey, args.first_hotkey + args.hotkeys)
    for h in keys:
        if hotkey(h) in groups:
            continue
        tasks, _ = run_hotkey(gen, h, args.tempo)
        for t in tasks:
            emit_task(t, args.emit)
        groups[hotkey(h)] = [t.task_id for t in tasks]
        gp.write_text(json.dumps(groups, indent=1) + "\n")
    tasks = [load_task(args.emit / tid) for h in keys for tid in groups[hotkey(h)]]
    write_index(tasks, args.emit, [hotkey(h) for h in keys], args.tempo)
    gen.close()
    print(json.dumps({"seed": DEMO_SEED.decode(), "hotkeys": len(groups), "tasks": sum(map(len, groups.values()))}))


if __name__ == "__main__":
    main()
