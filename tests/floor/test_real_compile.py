"""Real pinned-toolchain tests over a four-unit corpus (a few dozen compiles); cheap enough for CI."""

import json
import shutil

import pytest

from kober.floor import gate
from kober.floor.budget import OFFLINE_BUDGET, Budget
from kober.floor.miner import FloorMiner
from kober.floor.retrieve import rename_function
from kober.floor.scoring import task_score
from kober.floor.task import FloorTask
from kober.taskgen.corpus import CORPUS_DIR, Corpus
from kober.taskgen.toolchain import Toolchain

pytestmark = pytest.mark.realcompile
SYMBOL = "fn_aaaaaaaaaa"
TIER = "O2"


@pytest.fixture(scope="module")
def mini(tmp_path_factory):
    root = tmp_path_factory.mktemp("mini-corpus")
    index = json.loads((CORPUS_DIR / "index.json").read_text())
    units = [u for u in index["units"] if 20 <= u["n_insns"][TIER] <= 60][:4]
    assert len(units) == 4
    for u in units:
        (root / u["unit"]).parent.mkdir(parents=True, exist_ok=True)
        shutil.copy(CORPUS_DIR / u["unit"], root / u["unit"])
    (root / "index.json").write_text(json.dumps({**index, "units": units}))
    return Corpus(root)


def task_from(corpus, tc, unit, tid):
    obj = tc.compile(rename_function(unit.text, unit.function, SYMBOL), TIER)
    img = tc.image(obj, SYMBOL)
    return FloorTask(tid, SYMBOL, TIER, obj, "", img.n_insns)


def test_a_corpus_function_is_matched_exactly_by_retrieval(mini):
    tc = Toolchain()
    miner = FloorMiner(Budget(permute_evals=10), mini, tc)
    unit = mini.units[0]
    r = miner.solve(task_from(mini, tc, unit, "real-1"))
    assert r.exact and r.m == 1.0 and r.stage.startswith("retrieval") and r.reject_reason is None
    assert gate.floor_matches(task_from(mini, tc, unit, "real-1"), miner=FloorMiner(OFFLINE_BUDGET, mini, tc))


def test_a_mutated_function_scores_by_the_checker_and_is_not_invented(mini):
    from kober.taskgen import cfront
    from kober.taskgen.mutate import perturb_const  # noqa: F401  (the grammar the generator uses)

    tc = Toolchain()
    unit = mini.units[1]
    text = rename_function(unit.text, unit.function, SYMBOL)
    target_src = text + f"\nint {SYMBOL}_extra(int a) {{ return a * 3 + 1; }}\n"
    cfront.parse(target_src)
    obj = tc.compile(target_src, TIER)
    task = FloorTask("real-2", SYMBOL, TIER, obj, "", tc.image(obj, SYMBOL).n_insns)
    r = FloorMiner(Budget(permute_evals=15, stall_restart=8), mini, tc).solve(task)
    assert 0.0 < r.m <= 1.0 and r.evals > 0
    assert task_score(r.exact, r.m, r.reject_reason is not None) >= 0.0
