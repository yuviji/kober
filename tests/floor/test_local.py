"""The local (non-paid) miner: the immediate pool, constant snapping, and the search shape (fake world)."""

import pytest
from floor_fakes import SYMBOL

from kober.floor import local
from kober.floor.budget import Budget
from kober.floor.local import LOCAL_BUDGET, LocalMiner, snap_constant, target_immediates
from kober.floor.miner import FloorMiner
from kober.taskgen import cfront
from kober.taskgen.core import Rng

# mov eax, 0x12345 ; add eax, 7 ; imul eax, eax, 1000 ; call +0 ; jmp +0 ; ret
CODE = bytes.fromhex("b845230100" "83c007" "69c0e8030000" "e800000000" "eb00" "c3")
SRC = "int fn_aaaaaaaaaa(int a) { int x = a * 100 + 5; return x ^ 7; }"
TARGET = "int TARGET(int a) { return a + 1; }"
OTHER = "int orig(int a, int b) { int s = 0; for (int i = 0; i < a; i++) s += b; return s; }"


def test_local_budget_is_not_the_published_floor_budget():
    assert LOCAL_BUDGET != Budget()
    assert LOCAL_BUDGET.header_k + LOCAL_BUDGET.image_k > Budget().header_k + Budget().image_k
    assert Budget().permute_evals == 300  # F is measured with this one; local.py must not move it


def test_target_immediates_skip_branches_calls_and_trivial_values():
    assert target_immediates(CODE) == [0x12345, 7, 1000]
    assert target_immediates(b"") == []


def test_snap_constant_uses_a_pool_value_the_function_lacks_and_is_deterministic():
    outs = set()
    for i in range(30):
        unit = cfront.parse(SRC)
        assert snap_constant(unit, SYMBOL, [100, 4242], Rng(f"s{i}".encode()))
        text = cfront.generate(unit)
        cfront.parse(text)
        assert "4242" in text  # 100 is already in the function, so the pool only offers 4242
        outs.add(text)
    assert len(outs) > 1  # which literal gets replaced varies
    a, b = cfront.parse(SRC), cfront.parse(SRC)
    snap_constant(a, SYMBOL, [4242], Rng(b"same"))
    snap_constant(b, SYMBOL, [4242], Rng(b"same"))
    assert cfront.generate(a) == cfront.generate(b)


def test_snap_constant_keeps_hex_spelling_and_suffix():
    unit = cfront.parse("unsigned long fn_aaaaaaaaaa(unsigned long a) { return a & 0xffUL; }")
    assert snap_constant(unit, SYMBOL, [4096], Rng(b"x"))
    assert "0x1000UL" in cfront.generate(unit)


def test_snap_constant_declines_without_a_site_or_a_new_value():
    assert not snap_constant(cfront.parse("int fn_aaaaaaaaaa(int a) { return a; }"), SYMBOL, [9], Rng(b"x"))
    assert not snap_constant(cfront.parse(SRC), SYMBOL, [100, 5, 7], Rng(b"x"))
    assert not snap_constant(cfront.parse(SRC), "missing", [9], Rng(b"x"))


def local_world(fake_world, target, corpus, budget):
    m, task = fake_world(target, corpus, budget)
    lm = LocalMiner(budget, m.corpus, m.tc)
    lm.retriever = m.retriever
    return lm, task


def test_local_miner_respects_its_budget_and_is_deterministic(fake_world):
    b = Budget(seed="t", permute_evals=60)
    lm, task = local_world(fake_world, TARGET, {"u1": OTHER, "u2": "int orig(int a) { return a + 2; }"}, b)
    r = lm.solve(task)
    assert r.evals <= b.max_evals and 0 < r.m <= 1
    lm2, task2 = local_world(fake_world, TARGET, {"u1": OTHER, "u2": "int orig(int a) { return a + 2; }"}, b)
    r2 = lm2.solve(task2)
    assert (r.source, r.m, r.evals) == (r2.source, r2.m, r2.evals)


def test_local_miner_climbs_to_an_exact_match(fake_world):
    swapped = "int orig(int a) { return 1 + a; }"
    lm, task = local_world(fake_world, TARGET, {"u1": swapped}, Budget(seed="t", permute_evals=200))
    r = lm.solve(task)
    assert r.exact and r.stage == "permute"


def test_wall_clock_cap_stops_the_local_climb(fake_world):
    lm, task = local_world(fake_world, TARGET, {"u1": OTHER}, Budget(seed="t", permute_evals=10_000, max_seconds=0.0))
    assert lm.solve(task).evals <= 3


def test_the_floor_miner_is_not_the_local_miner():
    assert not issubclass(FloorMiner, LocalMiner)
    assert local.LocalMiner._climb is not FloorMiner._climb


def test_strategy_is_selectable_and_answers_with_a_fallback_on_failure():
    import queue
    import sys
    from pathlib import Path

    sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "subnet"))
    from kober_subnet.miners.strategy import open_strategy
    from kober_subnet.protocol import TaskRequest

    _module, strategy = open_strategy("local")
    assert strategy.budget == LOCAL_BUDGET and all(isinstance(m, LocalMiner) for m in strategy.miners.queue)

    class Broken:
        def solve(self, task):
            raise RuntimeError("boom")

    strategy.miners = queue.Queue()
    strategy.miners.put(Broken())
    task = TaskRequest("t", 1, "", SYMBOL, "O2", (), "", 0)
    assert SYMBOL in strategy.solve(task, "hk")


def test_oversized_candidates_are_not_sent_to_the_final_checks():
    import hashlib
    from types import SimpleNamespace

    sizes = {"small": 20, "huge": 801}
    s = SimpleNamespace(
        seen={hashlib.sha256(k.encode()).hexdigest(): (0.5, k.encode()) for k in sizes},
        task=SimpleNamespace(symbol=SYMBOL), target=SimpleNamespace(n_insns=100),
        tc=SimpleNamespace(image=lambda obj, sym: SimpleNamespace(n_insns=sizes[obj.decode()])))
    assert local._within_size_limit(s, "small") and not local._within_size_limit(s, "huge")


@pytest.mark.realcompile
def test_local_miner_on_the_real_toolchain_matches_a_corpus_function_and_scores_a_variant(mini):
    from test_real_compile import TIER, task_from

    from kober.floor.retrieve import rename_function
    from kober.taskgen.toolchain import Toolchain

    tc = Toolchain()
    miner = LocalMiner(Budget(seed="t", permute_evals=20), mini, tc)
    r = miner.solve(task_from(mini, tc, mini.units[0], "local-1"))
    assert r.exact and r.stage.startswith("retrieval")
    unit = mini.units[1]
    target = rename_function(unit.text, unit.function, SYMBOL) + f"\nint {SYMBOL}_x(int a) {{ return a * 3 + 1; }}\n"
    obj = tc.compile(target, TIER)
    from kober.floor.task import FloorTask

    r2 = miner.solve(FloorTask("local-2", SYMBOL, TIER, obj, "", tc.image(obj, SYMBOL).n_insns))
    assert 0.0 < r2.m <= 1.0 and 0 < r2.evals <= miner.budget.max_evals
