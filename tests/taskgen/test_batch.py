from kober.taskgen.toolchain import TIERS

SEED = b"unit-test-seed-not-a-validator-secret"


def test_batch_is_deterministic(gen):
    a = gen.batch(SEED, "hotkey-a", 5, n=3)
    b = gen.batch(SEED, "hotkey-a", 5, n=3)
    assert [t.public() for t in a] == [t.public() for t in b]
    assert [t.secret for t in a] == [t.secret for t in b]


def test_hotkeys_and_tempos_get_different_tasks(gen):
    a = gen.batch(SEED, "hotkey-a", 5, n=3)
    b = gen.batch(SEED, "hotkey-b", 5, n=3)
    c = gen.batch(SEED, "hotkey-a", 6, n=3)
    ids = [{t.task_id for t in batch} for batch in (a, b, c)]
    assert not (ids[0] & ids[1]) and not (ids[0] & ids[2]) and not (ids[1] & ids[2])
    assert not ({t.object for t in a} & {t.object for t in b})


def test_tasks_reproduce_from_their_secret_source(gen):
    for t in gen.batch(SEED, "hotkey-c", 1, n=4):
        assert t.tier in TIERS
        assert t.n_insns >= 12
        assert "secret" not in t.public()
        assert gen.toolchain.compile(t.secret["source"], t.tier, t.context_header) == t.object
        assert gen.toolchain.image(t.object, t.symbol).n_insns == t.n_insns
        assert t.secret["sim_to_host"] <= 0.6 and t.secret["nn_sim"] < 0.6


def test_batch_never_reuses_a_host(gen):
    tasks = gen.batch(SEED, "hotkey-d", 2, n=8)
    hosts = [t.secret["host"] for t in tasks]
    assert len(set(hosts)) == len(hosts)
