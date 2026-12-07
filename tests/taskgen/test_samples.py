"""The committed demo sample (corpus/sample-tasks) must reproduce byte for byte."""

import json
import re
from pathlib import Path

import pytest

from kober.taskgen.gate import KEEP_NAMES
from kober.taskgen.measure import DEMO_SEED

SAMPLES = Path(__file__).resolve().parents[2] / "corpus" / "sample-tasks"
INDEX = json.loads((SAMPLES / "index.json").read_text())


@pytest.mark.parametrize("entry", INDEX["tasks"], ids=lambda e: e["task_id"])
def test_sample_compiles_back_to_its_object(gen, entry):
    d = SAMPLES / entry["task_id"]
    task = json.loads((d / "task.json").read_text())
    obj = (d / "target.o").read_bytes()
    header = (d / "context.h").read_text()
    source = (d / "secret.c").read_text()
    assert gen.toolchain.compile(source, task["tier"], header) == obj
    img = gen.toolchain.image(obj, task["symbol"])
    assert img is not None and img.n_insns == task["n_insns"] >= 12
    assert re.fullmatch(r"fn_[0-9a-f]{10}", task["symbol"])
    host_fn = entry["host"].rsplit("/", 1)[1]
    if host_fn not in KEEP_NAMES:
        assert not re.search(rf"\b{re.escape(host_fn)}\b", header + source)


def test_sample_regenerates_from_the_public_seed(gen):
    first = gen.batch(DEMO_SEED, INDEX["hotkeys"][0], INDEX["tempo"], n=8)
    expected = [e["task_id"] for e in INDEX["tasks"][:8]]
    assert [t.task_id for t in first] == expected
