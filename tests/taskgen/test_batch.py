import pytest

from kober.checker import check, compile_flags
from kober.taskgen.pipeline import Generator
from kober.taskgen.resample import ResampleGate
from kober.taskgen.toolchain import TIERS

SEED = b"unit-test-seed-not-a-validator-secret"


@pytest.fixture(scope="module")
def quick():
    """The full pipeline with a small resample budget, so batches stay fast in unit tests."""
    g = Generator(resample=ResampleGate(draws=8, rounds=1, batch=4, chunk=8))
    yield g
    g.close()


def test_batch_is_deterministic(quick):
    a = quick.batch(SEED, "hotkey-a", 5, n=2)
    b = quick.batch(SEED, "hotkey-a", 5, n=2)
    assert [t.public() for t in a] == [t.public() for t in b]
    assert [t.secret for t in a] == [t.secret for t in b]


def test_hotkeys_and_tempos_get_different_tasks(quick):
    a = quick.batch(SEED, "hotkey-a", 5, n=2)
    b = quick.batch(SEED, "hotkey-b", 5, n=2)
    c = quick.batch(SEED, "hotkey-a", 6, n=2)
    ids = [{t.task_id for t in batch} for batch in (a, b, c)]
    assert not (ids[0] & ids[1]) and not (ids[0] & ids[2]) and not (ids[1] & ids[2])
    assert not ({t.object for t in a} & {t.object for t in b})


def test_tasks_carry_the_season_flags_and_verify_with_the_checker(quick):
    for t in quick.batch(SEED, "hotkey-c", 1, n=3):
        assert t.tier in TIERS
        assert t.flags == compile_flags(t.tier) and "-fno-pie" in t.flags and "-nostdinc" in t.flags
        assert t.checker_version.startswith("kober-checker/") and t.toolchain_id in t.checker_version
        assert t.n_insns >= 12
        assert "secret" not in t.public()
        v = check(t.object, t.symbol, t.secret["source"], t.tier, t.context_header)
        assert v.exact and v.reject_reason is None
        assert t.secret["sim_to_host"] <= 0.6 and t.secret["nn_sim"] < 0.6
        assert t.secret["resample"]["evaluations"] > 0


def test_batch_never_reuses_a_host(quick):
    tasks = quick.batch(SEED, "hotkey-d", 2, n=6)
    hosts = [t.secret["host"] for t in tasks]
    assert len(set(hosts)) == len(hosts)


def test_batch_headers_carry_only_stripped_or_standard_identifiers(quick):
    from test_samples import unstripped_identifiers

    for t in quick.batch(SEED, "hotkey-e", 3, n=4):
        assert not unstripped_identifiers(t.context_header)
