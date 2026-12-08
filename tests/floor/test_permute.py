import pytest

from kober.floor import permute
from kober.taskgen import cfront
from kober.taskgen.core import Rng

SRC = """
int fn_aaaaaaaaaa(int a, int b) {
  int s = 0;
  for (int i = 0; i < a; i++) {
    if (i < b) s = s + i * b;
    s++;
  }
  return s;
}
"""


def rng(i=0):
    return Rng(f"seed{i}".encode())


def fresh():
    return cfront.parse(SRC)


@pytest.mark.parametrize("move", sorted(permute.GENERIC))
def test_each_generic_move_changes_the_function(move):
    unit = fresh()
    fd = unit.ext[0]
    before = cfront.generate(unit)
    assert permute.GENERIC[move](fd, rng()) is True
    assert cfront.generate(unit) != before
    cfront.parse(cfront.generate(unit))  # still parses


def test_generic_moves_decline_when_they_do_not_apply():
    fd = cfront.parse("int fn_aaaaaaaaaa(void) { return 1; }").ext[0]
    for move in permute.GENERIC.values():
        assert move(fd, rng()) is False


def test_neighbour_leaves_the_original_alone_and_is_deterministic():
    unit = fresh()
    text = cfront.generate(unit)
    outs = set()
    for i in range(20):
        nb = permute.neighbour(unit, "fn_aaaaaaaaaa", rng(i))
        if nb:
            outs.add(cfront.generate(nb[0]))
    assert cfront.generate(unit) == text
    assert len(outs) > 3
    a = permute.neighbour(unit, "fn_aaaaaaaaaa", rng(7))
    b = permute.neighbour(unit, "fn_aaaaaaaaaa", rng(7))
    assert cfront.generate(a[0]) == cfront.generate(b[0]) and a[1] == b[1]


def test_neighbour_of_a_missing_symbol_is_none():
    assert permute.neighbour(fresh(), "nope", rng()) is None
