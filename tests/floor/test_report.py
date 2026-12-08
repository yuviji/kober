import json
import shutil
import subprocess
import sys
from pathlib import Path

from kober.floor.budget import Budget
from kober.floor.run import _row, build_report, distribution_of, of_record
from kober.floor.scoring import task_row


def row(tid, hk, exact, m, **kw):
    r = {**task_row(tid, hk, "O2", 100, exact, m, False), "stage": "permute", "evals": 3, "seconds": 0.1,
         "reject_reason": None, "judged": True, "compile_limits": 0, "unjudged_checks": 0, "error": None}
    return {**r, **kw}


def report(rows, **kw):
    args = dict(budget=Budget(), distribution="ungated", limited=False, n_expected=len(rows))
    return build_report(rows, [], **{**args, **kw})


ROWS = [row("a", "h1", True, 1.0), row("b", "h1", False, 0.1), row("c", "h2", False, 0.1), row("d", "h2", False, 0.1)]


def test_only_the_default_budget_on_the_ungated_set_is_of_record_and_named_F():
    r = report(ROWS)
    assert r["of_record"] and "F" in r["floor"] and "floor_score" not in r["floor"]
    assert r["floor"]["F"] == r["floor"]["steady_state"]["p99"]


def test_every_other_run_reports_a_floor_score_not_an_F():
    for kw in (dict(distribution="gated"), dict(budget=Budget(permute_evals=10)), dict(limited=True),
               dict(budget=Budget(seed="x")), dict(budget=Budget(max_seconds=5.0)), dict(n_expected=9)):
        r = report(ROWS, **kw)
        assert not r["of_record"] and "F" not in r["floor"] and "floor_score" in r["floor"], kw
        assert "not of record" in r["label"]


def test_an_unjudged_check_an_error_or_a_compile_limit_takes_a_run_off_the_record():
    for patch in ({"unjudged_checks": 1}, {"judged": False}, {"error": "boom", "judged": False}, {"compile_limits": 2}):
        r = report([*ROWS[:3], {**ROWS[3], **patch}])
        assert not r["of_record"], patch
    assert report(ROWS)["unjudged_checks"] == 0


def test_of_record_rule():
    assert of_record("ungated", Budget(), False, 0, 0, 0)
    assert not of_record("unknown", Budget(), False, 0, 0, 0)


def test_an_error_becomes_a_flagged_row_not_an_abort():
    r, src = _row({"task_id": "x", "tier": "O2", "n_insns": 30, "error": "ValueError('boom')"}, {"x": "h"})
    assert r["error"] and r["s"] == 0.0 and not r["judged"] and src == ""
    r, _ = _row({"task_id": "y", "error": "OSError()"}, {})
    assert r["hotkey"] == "unknown" and r["error"]


def test_distribution_labels(tmp_path):
    assert distribution_of(tmp_path)[0] == "unknown"
    (tmp_path / "index.json").write_text("{}")
    assert distribution_of(tmp_path)[0] == "gated"
    (tmp_path / "distribution.json").write_text(json.dumps({"distribution": "ungated", "seed": "s"}))
    assert distribution_of(tmp_path) == ("ungated", {"distribution": "ungated", "seed": "s"})


def test_header_ranking_does_not_depend_on_pythonhashseed(tmp_path):
    """HeaderIndex sums floats over sets; the order of a set follows PYTHONHASHSEED, so the sum must be exact."""
    root = Path(__file__).resolve().parents[2] / "corpus"
    index = json.loads((root / "index.json").read_text())
    units = [u for u in index["units"] if u["lib"] == "bearssl"][:60]
    for u in units:
        (tmp_path / u["unit"]).parent.mkdir(parents=True, exist_ok=True)
        shutil.copy(root / u["unit"], tmp_path / u["unit"])
    (tmp_path / "index.json").write_text(json.dumps({**index, "units": units}))
    code = ("import sys,json;from pathlib import Path;from kober.taskgen.corpus import Corpus;"
            "from kober.taskgen.attacks.header import HeaderIndex;"
            "i=HeaderIndex(Corpus(Path(sys.argv[1])));"
            "h=Path(sys.argv[1],'x.h').read_text();print(json.dumps(sorted(i.scores(h))))")
    header = "typedef unsigned char uint8_t; typedef unsigned int uint32_t; typedef unsigned long size_t;\n"
    (tmp_path / "x.h").write_text(header)
    outs = {subprocess.run([sys.executable, "-c", code, str(tmp_path)], capture_output=True, text=True, check=True,
                           env={"PYTHONHASHSEED": seed, "PATH": "/usr/bin:/bin", "HOME": str(tmp_path)}).stdout
            for seed in ("1", "2", "3")}
    assert len(outs) == 1 and len(json.loads(outs.pop())) > 0
