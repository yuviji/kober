"""The corpus units drop one pragma GCC ignores; prove that changes no object."""

import pytest

from kober.taskgen.corpus import Corpus
from kober.taskgen.corpus_build import IGNORED_PRAGMA
from kober.taskgen.toolchain import TIERS, Toolchain

# The units whose upstream source opens the function body with the pragma.
FENV_UNITS = [
    "musl/math_fmaf/fmaf", "musl/math_fmal/fmal", "musl/math_ilogb/ilogb", "musl/math_ilogbf/ilogbf",
    "musl/math_ilogbl/ilogbl", "musl/math_llrintl/llrintl", "musl/math_nearbyint/nearbyint",
    "musl/math_nearbyintf/nearbyintf", "musl/math_nearbyintl/nearbyintl",
]
corpus = Corpus()


def with_pragma(unit) -> str:
    """The unit as the corpus builder first produced it: the pragma as the target body's first line."""
    head = f"{unit.function}("
    lines = unit.text.splitlines(keepends=True)
    sig = next(i for i, line in enumerate(lines) if head in line and not line.rstrip().endswith(";"))
    brace = next(i for i in range(sig, len(lines)) if lines[i].strip() == "{")
    return "".join([*lines[: brace + 1], f"  {IGNORED_PRAGMA}\n", *lines[brace + 1 :]])


def test_no_unit_carries_a_pragma():
    assert not [u.id for u in corpus.units if "#pragma" in u.text]


@pytest.mark.parametrize("uid", FENV_UNITS)
def test_dropping_the_fenv_pragma_changes_no_object(uid):
    tc = Toolchain()
    unit = corpus.by_id[uid]
    original = with_pragma(unit)
    assert IGNORED_PRAGMA in original
    for tier in TIERS:
        assert tc.compile(original, tier) == tc.compile(unit.text, tier), tier
