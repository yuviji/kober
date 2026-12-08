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


def test_a_host_fault_in_the_final_check_is_retried_and_counted(fake_world):
    m, task = fake_world(TARGET, {"u1": ORIG})
    fake_world.state.unjudged_first = 1
    r = m.solve(task)
    assert r.judged and r.exact and r.unjudged_checks == 1


def test_a_check_that_stays_unjudged_is_not_a_score(fake_world):
    m, task = fake_world(TARGET, {"u1": ORIG})
    fake_world.state.unjudged_first = 100
    r = m.solve(task)
    assert not r.judged and not r.exact and r.unjudged_checks >= 3


def test_a_rejected_best_source_falls_back_to_the_next_best(fake_world):
    m, task = fake_world(TARGET, {"u1": ORIG, "u2": OTHER}, Budget(permute_evals=0, final_checks=3))
    fake_world.state.reject.add(norm_of(ORIG))
    r = m.solve(task)
    assert r.reject_reason is None and "for" in r.source and not r.exact
    m, task = fake_world(TARGET, {"u1": ORIG, "u2": OTHER}, Budget(permute_evals=0, final_checks=1))
    fake_world.state.reject.add(norm_of(ORIG))
    assert m.solve(task).reject_reason == "banned_token:asm"


def norm_of(src):
    from floor_fakes import norm
    return norm(src.replace("orig", SYMBOL))


def test_a_compile_stopped_by_a_limit_is_counted_and_not_a_miss(fake_world):
    from kober.taskgen.toolchain import CompileLimit

    m, task = fake_world(TARGET, {"u1": ORIG})

    def limited(source, tier, context_header=None):
        raise CompileLimit("limit_cpu")

    m.tc.compile = limited
    r = m.solve(task)
    assert r.compile_limits >= 1 and not r.judged and r.reject_reason == "no_candidate_compiled"


def test_a_cache_hit_returns_that_sources_own_object(fake_world):
    from kober.floor.miner import _Search

    m, task = fake_world(TARGET, {"u1": OTHER})
    s = _Search(m, task)
    s.score(ORIG, "x")
    first = s.last_obj
    s.score(OTHER, "x")
    assert s.last_obj != first
    s.score(ORIG, "x")
    assert s.last_obj == first and s.evals == 2
