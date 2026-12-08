from kober.floor.budget import Budget
from kober.floor.scoring import task_score

from floor_fakes import SYMBOL

ORIG = "int orig(int a) { return a + 1; }"
TARGET = "int TARGET(int a) { return a + 1; }"
SWAPPED = "int orig(int a) { return 1 + a; }"
OTHER = "int orig(int a, int b) { int s = 0; for (int i = 0; i < a; i++) s += b; return s; }"


def test_exact_retrieval_stops_before_the_climb(fake_world):
    m, task = fake_world(TARGET, {"u1": ORIG, "u2": OTHER})
    r = m.solve(task)
    assert r.exact and r.m == 1.0 and r.stage == "retrieval:header" and r.reject_reason is None
    assert SYMBOL in r.source and "orig" not in r.source
    assert r.evals == 1


def test_climb_finds_a_commuted_expression(fake_world):
    m, task = fake_world(TARGET, {"u1": SWAPPED}, Budget(permute_evals=120, stall_restart=60))
    r = m.solve(task)
    assert r.exact and r.stage == "permute"
    assert r.evals <= Budget(permute_evals=120).max_evals


def test_the_budget_bounds_the_evaluations(fake_world):
    b = Budget(permute_evals=25, stall_restart=10)
    m, task = fake_world(TARGET, {"u1": OTHER}, b)
    r = m.solve(task)
    assert not r.exact and r.evals <= b.max_evals and 0 < r.m < 1


def test_a_run_is_a_function_of_seed_and_task(fake_world):
    b = Budget(permute_evals=40, stall_restart=15)
    a = fake_world(TARGET, {"u1": OTHER}, b)
    c = fake_world(TARGET, {"u1": OTHER}, b)
    ra, rc = a[0].solve(a[1]), c[0].solve(c[1])
    assert (ra.source, ra.m, ra.evals) == (rc.source, rc.m, rc.evals)
    d = fake_world(TARGET, {"u1": OTHER}, Budget(seed="other", permute_evals=40, stall_restart=15))
    assert d[0].solve(d[1]).evals <= b.max_evals


def test_wall_clock_cap_stops_the_climb(fake_world):
    m, task = fake_world(TARGET, {"u1": OTHER}, Budget(permute_evals=10_000, max_seconds=0.0))
    r = m.solve(task)
    assert r.evals <= 3


def test_nothing_retrieved_compiles(fake_world):
    m, task = fake_world(TARGET, {"u1": "this is not C"})
    r = m.solve(task)
    assert not r.exact and r.m == 0.0 and r.reject_reason == "no_candidate_compiled" and r.stage == "none"
    assert task_score(r.exact, r.m, r.reject_reason is not None) == 0.0


def test_result_serialises(fake_world):
    m, task = fake_world(TARGET, {"u1": ORIG})
    d = m.solve(task).as_dict()
    assert d["task_id"] == "t1" and d["exact"] is True


class FakeDecompiler:
    name = "fake"
    available = True

    def decompile(self, task):
        return f"int {task.symbol}(int a) {{ return a + 1; }}"


def test_decompiler_pass_runs_only_when_asked_and_available(fake_world):
    m, task = fake_world(TARGET, {"u1": OTHER}, Budget(permute_evals=5, decompiler=True), decompiler=FakeDecompiler())
    r = m.solve(task)
    assert r.exact and r.stage == "decompiler"
    m, task = fake_world(TARGET, {"u1": OTHER}, Budget(permute_evals=5, decompiler=False), decompiler=FakeDecompiler())
    assert m.solve(task).stage != "decompiler"
