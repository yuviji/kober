"""The local search: its moves, its worker pool, and how the agent loop uses it."""

from __future__ import annotations

import json
import shutil
import time
from concurrent.futures import Future
from pathlib import Path

import pytest

from kober.agent import AgentBudget, AgentMiner, ScriptedModel
from kober.agent import polish as polish_mod
from kober.agent.miner import claude_miner
from kober.agent.polish import CONTEXT_INCLUDE, OWN, Polished, Polisher, parse, polish, step
from kober.floor.task import FloorTask
from kober.taskgen import cfront
from kober.taskgen.core import Rng, find_funcdef

SAMPLES = Path(__file__).resolve().parents[2] / "corpus" / "sample-tasks"
CODE = """int f(int a, int b) {
  int x = a + 1; int y; int z = b;
  y = b * 2;
  if (a < b) { z = x; } else { z = y; }
  x = a > 3 ? y : z;
  y = x + 2;
  return x < y ? x : z;
}"""


def pinned_gcc_ready() -> bool:
    if shutil.which("bwrap") is None:
        return False
    try:
        from kober.checker.toolchain import default_dir, host_toolchain

        host_toolchain()
    except Exception:
        return False
    return (default_dir() / "root" / ".kober-toolchain.json").is_file()


needs_gcc = pytest.mark.skipif(not pinned_gcc_ready(), reason="pinned GCC 13 toolchain is not available")


def smallest() -> tuple[FloorTask, str]:
    dirs = [d for d in SAMPLES.iterdir() if (d / "task.json").is_file()]
    d = min(dirs, key=lambda d: (json.loads((d / "task.json").read_text())["n_insns"], d.name))
    return FloorTask.from_dir(d), (d / "secret.c").read_text()


def stub(task: FloorTask) -> str:
    """The target's prototype with a body of its own: compiles, far from the target."""
    protos = [ln for ln in task.context_header.splitlines() if task.symbol + "(" in ln]
    ret = "" if protos[0].lstrip().startswith("void " + task.symbol) else " int x = 1; int y = x + 2; y = y * x; return y;"
    return '#include "context.h"\n' + protos[0].rstrip().rstrip(";") + " {" + ret + " }\n"


@pytest.mark.parametrize("name", sorted(OWN))
def test_each_move_changes_the_function_and_leaves_c_that_parses(name):
    before = cfront.generate(cfront.parse(CODE).ext)
    changed = 0
    for n in range(20):
        unit = cfront.parse(CODE)
        if OWN[name][0](find_funcdef(unit, "f"), Rng(bytes([n]) * 32), {}):
            text = cfront.generate(unit.ext)
            cfront.parse(text)
            changed += text != before
    assert changed


def test_step_leaves_its_input_alone_and_repeats_with_its_seed():
    unit = cfront.parse(CODE)
    before = cfront.generate(unit.ext)
    texts = [[cfront.generate(c.ext) if (c := step(unit, "f", Rng(b"s" * 32).child(n))) else None for n in range(30)]
             for _ in range(2)]
    assert cfront.generate(unit.ext) == before
    assert texts[0] == texts[1] and any(t and t != before for t in texts[0])


@needs_gcc
def test_an_exact_source_comes_straight_back():
    task, secret = smallest()
    p = polish(task, secret, 5.0, "s")
    assert (p.exact, p.m, p.evals, p.source) == (True, 1.0, 1, secret)


@needs_gcc
def test_the_pool_keeps_a_job_to_its_time_and_never_returns_worse():
    task, _ = smallest()
    source = stub(task)
    pool = Polisher(1)
    try:
        t = time.monotonic()
        p = pool.start(task, source, 3.0, "s").result(timeout=60)
        assert time.monotonic() - t < 30
    finally:
        pool.close()
    assert p.evals > 1 and not p.exact
    assert p.m >= polish(task, source, 0.0, "s").m


@needs_gcc
def test_macros_comments_and_noinline_helpers_can_be_searched():
    task, _ = smallest()
    source = stub(task).replace("return y;", "return helper(ROT(y, 3)); /* c */").replace(
        '"context.h"\n', '"context.h"\n#define ROT(x, n) ((x) << (n))  // macro\n'
        "static __attribute__((noinline)) int helper(int v) { return v * 3; }\n")
    unit, n_hdr = parse(task, source)
    text = CONTEXT_INCLUDE + cfront.generate(unit.ext[n_hdr:])
    assert "__attribute__((noinline))" in text and "_Noreturn" not in text and "ROT" not in text
    score = polish_mod.Scorer(task)
    assert score(source) == score(text) is not None
    assert polish(task, source, 3.0, "s").evals > 1


def test_a_source_that_does_not_compile_scores_zero(monkeypatch):
    monkeypatch.setattr(polish_mod, "Scorer", lambda task: type("S", (), {"evals": 1, "__call__": lambda self, s: None})())
    task, _ = smallest()
    assert polish(task, "nope", 5.0, "s") == Polished("nope", 0.0, False, 1)


class FakePolisher:
    """Answers at once with `result(source)`."""

    def __init__(self, result):
        self.result, self.seen = result, []

    def start(self, task, source, seconds, seed):
        self.seen.append(source)
        f: Future = Future()
        try:
            f.set_result(self.result(source))
        except RuntimeError as exc:
            f.set_exception(exc)
        return f


BUDGET = {"rounds": 3, "climb_min_m": 0.0, "polish_seconds": 1.0, "polish_lanes": 1, "history": 3}


@needs_gcc
def test_an_exact_find_ends_the_task_without_more_rounds():
    task, secret = smallest()
    model = ScriptedModel([f"```c\n{stub(task)}```"] * 3)
    fake = FakePolisher(lambda src: Polished(secret, 1.0, True, 7))
    r = AgentMiner(model, AgentBudget(**BUDGET), polisher=fake).solve(task)
    assert (r.exact, r.m, r.stage, r.rounds) == (True, 1.0, "polish", 2)  # found while round 2 was being asked


@needs_gcc
def test_a_search_that_cannot_move_or_fails_is_not_repeated():
    task, _ = smallest()
    for result in (lambda src: Polished(src, 0.1, False, 1), lambda src: (_ for _ in ()).throw(RuntimeError("worker died"))):
        fake = FakePolisher(result)
        t = time.monotonic()
        r = AgentMiner(ScriptedModel([f"```c\n{stub(task)}```"]), AgentBudget(**{**BUDGET, "rounds": 1, "polish_seconds": 30.0}),
                       polisher=fake).solve(task)
        assert not r.exact and len(fake.seen) == 1 and time.monotonic() - t < 20


def test_the_claude_miner_fits_a_live_batch():
    b = claude_miner().budget
    waves = 2 * 8 / 4  # two validators, eight tasks each, four at a time
    assert waves * (b.max_seconds + b.polish_seconds + 15) <= 225 * 12
    assert b.history == b.rounds
    assert claude_miner(budget={"rounds": 5}).budget.history == 5
