"""measure --seed-file: a private pool never records its seed or the public demo labels."""

import json
import sys
from types import SimpleNamespace

import pytest
from kober.taskgen import measure


def fake_task():
    return SimpleNamespace(task_id="ab" * 12, tier="O2", n_insns=40, symbol="fn_x",
                           secret={"host": "h/f/g", "donors": ["d/f/g"]})


@pytest.fixture
def private_seed(monkeypatch):
    monkeypatch.setattr(measure, "SEED", b"a-private-seed-of-32-bytes-or-so!")


def test_a_private_index_is_marked_private_and_omits_the_seed(tmp_path, private_seed):
    measure.write_index([fake_task()], tmp_path, [measure.hotkey(0), measure.hotkey(1)], 0)
    index = json.loads((tmp_path / "index.json").read_text())
    assert index["private"] is True and "seed" not in index
    assert index["hotkeys"] == ["slot-0", "slot-1"]
    assert "a-private-seed" not in (tmp_path / "index.json").read_text()


def test_the_public_index_names_the_demo_seed(tmp_path):
    measure.write_index([fake_task()], tmp_path, [measure.hotkey(0)], 0)
    index = json.loads((tmp_path / "index.json").read_text())
    assert index["seed"] == "kober-public-demo-seed-v1" and "private" not in index
    assert index["hotkeys"] == ["demo-hotkey-0"]


@pytest.mark.parametrize("seed", [b"short", measure.DEMO_SEED])
def test_a_short_or_demo_seed_file_is_refused(tmp_path, monkeypatch, seed):
    f = tmp_path / "seed"
    f.write_bytes(seed)
    monkeypatch.setattr(sys, "argv", ["measure", "--emit", str(tmp_path / "out"), "--seed-file", str(f)])
    monkeypatch.setattr(measure, "SEED", measure.DEMO_SEED)
    with pytest.raises(SystemExit, match="private seed"):
        measure.main()
    assert not (tmp_path / "out").exists()


def test_each_private_seed_has_its_own_progress_directory(tmp_path):
    a = measure.progress_dir(tmp_path, b"seed-one-0123456789")
    b = measure.progress_dir(tmp_path, b"seed-two-0123456789")
    assert a != b and a.parent == tmp_path and "seed-one" not in a.name
    assert measure.progress_dir(tmp_path, measure.DEMO_SEED) == tmp_path
