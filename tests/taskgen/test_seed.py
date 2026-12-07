from kober.taskgen.mutate import Rng, derive_seed


def test_derive_seed_is_deterministic():
    assert derive_seed(b"validator", "5Fhotkey", 7) == derive_seed(b"validator", "5Fhotkey", 7)


def test_derive_seed_separates_every_input():
    base = derive_seed(b"validator", "5Fhotkey", 7)
    assert derive_seed(b"validator2", "5Fhotkey", 7) != base
    assert derive_seed(b"validator", "5Fhotkey2", 7) != base
    assert derive_seed(b"validator", "5Fhotkey", 8) != base


def test_derive_seed_is_length_prefixed():
    assert derive_seed(b"ab", "c", 0) != derive_seed(b"a", "bc", 0)


def test_rng_streams_are_reproducible_and_independent():
    a, b = Rng(b"s"), Rng(b"s")
    assert [a.below(1000) for _ in range(20)] == [b.below(1000) for _ in range(20)]
    assert [Rng(b"s").child("x").below(1 << 30) for _ in range(3)] != [Rng(b"s").child("y").below(1 << 30)] * 3


def test_rng_below_stays_in_range():
    r = Rng(b"range")
    assert all(0 <= r.below(7) < 7 for _ in range(500))
    assert {r.below(3) for _ in range(200)} == {0, 1, 2}
