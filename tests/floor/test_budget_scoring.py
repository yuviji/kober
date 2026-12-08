import pytest

from kober.floor.budget import GATE_BUDGET, Budget
from kober.floor.scoring import batches, floor_estimate, task_row, task_weight


def test_max_evals_counts_the_aligned_second_scoring_and_the_decompiler():
    b = Budget(header_k=3, image_k=3, permute_evals=300)
    assert b.max_evals == 2 * 6 + 300
    assert Budget(decompiler=True).max_evals == b.max_evals + 1
    assert b.as_dict()["max_evals"] == b.max_evals


def test_gate_budget_is_smaller_than_the_measurement_budget():
    assert GATE_BUDGET.max_evals < Budget().max_evals
    assert GATE_BUDGET.decompiler is False and GATE_BUDGET.max_seconds is None


def row(tid, hk, exact, m, n=100, tier="O2", rejected=False):
    return task_row(tid, hk, tier, n, exact, m, rejected)


def test_task_row_uses_the_subnet_s_and_w():
    assert row("a", "h", True, 1.0)["s"] == 1.0
    assert row("a", "h", False, 0.5)["s"] == 0.0
    assert row("a", "h", False, 0.95)["s"] == pytest.approx(0.2 * 0.25)
    assert row("a", "h", True, 1.0, rejected=True)["s"] == 0.0
    assert row("a", "h", True, 1.0, n=100)["w"] == task_weight(100, "O2")


def test_batches_are_one_per_hotkey_weighted_by_w():
    rows = [row("a", "h1", True, 1.0), row("b", "h1", False, 0.0), row("c", "h2", False, 0.0)]
    bs = batches(rows)
    assert [b["hotkey"] for b in bs] == ["h1", "h2"]
    assert bs[0]["B"] == pytest.approx(0.5)  # equal weights, one of two exact
    assert bs[1]["B"] == 0.0


def test_floor_is_the_mean_batch_score_with_a_bootstrap_interval():
    f = floor_estimate([{"B": 0.5}, {"B": 0.0}, {"B": 0.25}, {"B": 0.25}])
    assert f["F"] == pytest.approx(0.25)
    lo, hi = f["bootstrap_95"]
    assert lo <= f["F"] <= hi
    assert floor_estimate([]) == {"batches": 0}


def test_floor_estimate_is_deterministic():
    bs = [{"B": x / 10} for x in range(7)]
    assert floor_estimate(bs) == floor_estimate(bs)
