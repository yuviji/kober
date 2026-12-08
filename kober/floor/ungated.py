"""Emit the ungated task distribution F is measured on (proposal 4.5).

The ungated distribution is the generator's mutants before any gate that asks "is this task still hard for
a free tool": no corpus-distance gate, no helper gate, no corpus-data gate, no grammar-resample gate. A
mutant still has to be a task a miner can be asked about: it must compile, define the target, stay between
the size limits and have a header that changes no code and passes the checker's allow-list. Those checks are
`kober.taskgen.gate.issue`'s own; the gates that need the corpus are given open stand-ins, so nothing in
taskgen changes and issued tasks are gated exactly as before.

    uv run python -m kober.floor.ungated --hotkeys 16 --emit out/ungated

Seeds, hosts, donors and the per-hotkey task streams are the ones `kober.taskgen.measure` uses, so slot i of
hotkey h starts from the same first attempt as in the gated sample. Writes `<emit>/groups.json`
(hotkey -> task ids), which `kober.floor.run` uses to form batches.
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path

from kober.checker import FunctionImage
from kober.taskgen.measure import DEMO_SEED, emit_task, hotkey, load_task, run_hotkey, write_index
from kober.taskgen.pipeline import Generator
from kober.taskgen.toolchain import Image


class _OpenNN:
    """Corpus gates off: nothing is ever close to, or inside, the corpus."""

    def query(self, img, must=(), threshold=0.0):
        return None, 0.0

    def contains(self, img) -> bool:
        return False


class _OpenData:
    def hit(self, blob: bytes) -> bool:
        return False


# An empty function: not the host (bytes_equal) and at m = 0 from everything (close_to_original).
_EMPTY = Image(FunctionImage(symbol="", binding="", align=0, code=b"", relocs=(), instructions=()), ())


class UngatedGenerator(Generator):
    def __init__(self):
        super().__init__(resample=None, workers=1)

    def nn(self, tier: str) -> _OpenNN:
        return _OpenNN()

    @property
    def data(self) -> _OpenData:
        return _OpenData()

    def host_image(self, tier: str, unit_id: str) -> Image:
        return _EMPTY


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--first-hotkey", type=int, default=0)
    ap.add_argument("--hotkeys", type=int, default=16)
    ap.add_argument("--tempo", type=int, default=0)
    ap.add_argument("--emit", type=Path, required=True)
    args = ap.parse_args()
    args.emit.mkdir(parents=True, exist_ok=True)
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
    print(json.dumps({"seed": DEMO_SEED.decode(), "hotkeys": len(groups), "tasks": sum(map(len, groups.values()))}))


if __name__ == "__main__":
    main()
