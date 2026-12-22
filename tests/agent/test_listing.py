"""What the model is shown of a target: its local functions, and a diff that ignores jumps that only moved."""

from __future__ import annotations

import json
from pathlib import Path

import pytest

from kober.agent import listing
from kober.agent.miner import feedback, task_prompt, _Eval
from kober.checker import FunctionImage, extract
from kober.floor.task import FloorTask

SAMPLES = Path(__file__).resolve().parents[2] / "corpus" / "sample-tasks"
TASKS = sorted(d for d in SAMPLES.iterdir() if (d / "task.json").is_file())


@pytest.mark.parametrize("d", TASKS, ids=lambda d: d.name[:8])
def test_every_local_function_in_a_listing_is_shown(d):
    task = FloorTask.from_dir(d)
    fn = extract(task.object, task.symbol)
    helpers = listing.helpers(task.object, task.symbol)
    assert task.symbol not in helpers
    text = task_prompt(task, fn, ["-O2"], helpers, draft="DRAFT")
    named = {w for w in listing.render(fn).replace(",", " ").split() if w.startswith("fn#")}
    assert len(helpers) >= len({w.split("+")[0] for w in named})
    assert all(f"`{name}`" in text for name in helpers) and "DRAFT" in text


def test_the_prompt_holds_nothing_from_the_secret_files():
    d = min(TASKS, key=lambda d: json.loads((d / "task.json").read_text())["n_insns"])
    task = FloorTask.from_dir(d)
    text = task_prompt(task, extract(task.object, task.symbol), ["-O2"], listing.helpers(task.object, task.symbol))
    secret = {ln.strip() for ln in (d / "secret.c").read_text().splitlines() if len(ln.strip()) > 25}
    assert not {ln for ln in secret - {x.strip() for x in task.context_header.splitlines()} if ln in text}


def image(code: bytes) -> FunctionImage:
    base = extract(FloorTask.from_dir(TASKS[0]).object, FloorTask.from_dir(TASKS[0]).symbol)
    import dataclasses

    return dataclasses.replace(base, code=code, relocs=(), data={})


JE2 = bytes.fromhex("7402")  # je +2
XOR, NOP, RET = bytes.fromhex("31c0"), b"\x90", b"\xc3"


def test_a_jump_that_moved_with_its_code_is_not_a_difference():
    a, b = image(JE2 + XOR + RET), image(NOP + JE2 + XOR + RET)
    d = listing.aligned_diff(a, b)
    assert [ln for ln in d.splitlines() if ln[0] in "+-"] == ["+   0: nop"]
    assert listing.aligned_diff(a, a) == ""


def test_a_jump_to_another_place_is_a_difference():
    d = listing.aligned_diff(image(JE2 + XOR + RET + RET), image(bytes.fromhex("7403") + XOR + RET + RET))
    assert "-   0: je (2 bytes) -> 4" in d and "+   0: je (2 bytes) -> 5" in d


def test_feedback_names_the_better_attempt():
    task = FloorTask.from_dir(TASKS[0])
    fn = extract(task.object, task.symbol)
    text = feedback(_Eval(0.5, None, "", fn), fn, 0.8, best_round="attempt 2 (similarity 0.8000)")
    assert "worse than your attempt 2" in text
