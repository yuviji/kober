import json
import stat
from types import SimpleNamespace

from kober.floor import gate
from kober.floor.budget import OFFLINE_BUDGET
from kober.floor.decompiler import ExternalDecompiler, ModelDecompiler, R2GhidraDecompiler, adopt
from kober.floor.miner import FloorResult
from kober.floor.run import groups_of
from kober.floor.task import FloorTask

from floor_fakes import SYMBOL

TASK = FloorTask("t1", SYMBOL, "O2", b"\x7fELF", "", 20)

RETDEC_LIKE = """
int32_t g1 = 0;
// Address range: 0x0 - 0x10
int32_t fn_aaaaaaaaaa(int32_t a1) {
    if (a1 > 0) { return a1 + 1; }
    return 0;
}
int32_t other(void) { return 3; }
"""


def test_adopt_keeps_the_named_function_with_a_prelude():
    out = adopt(RETDEC_LIKE, SYMBOL)
    assert out.startswith("typedef unsigned char uint8_t;")
    assert "int32_t fn_aaaaaaaaaa(int32_t a1) {" in out and "other" not in out and "g1" not in out
    assert out.count("{") == out.count("}")


def test_adopt_declines_when_the_function_is_absent():
    assert adopt("int other(void) { return 1; }", SYMBOL) is None


def test_external_decompiler_unavailable_returns_none(monkeypatch):
    monkeypatch.delenv("KOBER_DECOMPILER", raising=False)
    monkeypatch.setattr("shutil.which", lambda name: None)
    d = ExternalDecompiler()
    assert d.available is False and d.decompile(TASK) is None


def test_external_decompiler_runs_a_named_binary(tmp_path):
    fake = tmp_path / "fake-decompiler"
    fake.write_text('#!/bin/sh\nprintf \'%s\' "$RETDEC_TEXT" > "$3"\n')
    fake.chmod(fake.stat().st_mode | stat.S_IEXEC)
    import os

    os.environ["RETDEC_TEXT"] = RETDEC_LIKE
    try:
        d = ExternalDecompiler(str(fake))
        assert d.available
        out = d.decompile(TASK)
    finally:
        del os.environ["RETDEC_TEXT"]
    assert out and "fn_aaaaaaaaaa" in out


def fake_r2(tmp_path, body):
    fake = tmp_path / "r2"
    fake.write_text("#!/bin/sh\n" + body)
    fake.chmod(fake.stat().st_mode | stat.S_IEXEC)
    return R2GhidraDecompiler(str(fake))


def test_r2ghidra_needs_r2_and_its_plugin(tmp_path):
    assert R2GhidraDecompiler(str(tmp_path / "missing")).available is False
    assert fake_r2(tmp_path, "echo 'core_other'\n").available is False
    assert fake_r2(tmp_path, "echo 'core_ghidra  r2ghidra'\n").available is True


def test_r2ghidra_text_is_cleaned_and_unsafe_symbols_never_reach_its_command_line(tmp_path):
    d = fake_r2(tmp_path, 'echo "$@" >> "%s/log"\necho "WARN: noise"\n'
                          'echo "int sym.%s(void) { return reloc.memcpy(); }"\n' % (tmp_path, SYMBOL))
    assert d.raw(TASK, ("x; !touch y",)) == f"int {SYMBOL}(void) {{ return memcpy(); }}"
    assert len((tmp_path / "log").read_text().splitlines()) == 1


def test_r2ghidra_failure_returns_none(tmp_path):
    assert fake_r2(tmp_path, "exit 1\n").raw(TASK) is None


def test_model_decompiler_is_a_declared_gap():
    assert ModelDecompiler().decompile(TASK) is None


class StubMiner:
    def __init__(self, exact, m, reject=None, judged=True, compile_limits=0):
        self.r = FloorResult("t1", "src", exact, m, "retrieval:header", 3, reject, judged=judged,
                             compile_limits=compile_limits)
        self.budget = OFFLINE_BUDGET

    def solve(self, task):
        return self.r


def gate_task():
    return SimpleNamespace(task_id="t1", symbol=SYMBOL, tier="O2", object=b"", context_header="",
                           n_insns=20, helpers=[])


def test_gate_refuses_a_task_the_floor_miner_is_paid_for():
    assert gate.floor_matches(gate_task(), miner=StubMiner(True, 1.0)) is True
    assert gate.floor_matches(gate_task(), miner=StubMiner(False, 0.95)) is True


def test_gate_keeps_a_task_the_floor_miner_is_not_paid_for():
    assert gate.floor_matches(gate_task(), miner=StubMiner(False, 0.89)) is False
    assert gate.floor_matches(gate_task(), miner=StubMiner(False, 0.0, "no_candidate_compiled")) is False
    assert gate.floor_matches(gate_task(), miner=StubMiner(True, 1.0, "banned_token:x")) is False


def test_gate_fails_closed():
    assert gate.floor_matches(gate_task(), miner=StubMiner(False, 0.0, "limit_wall_clock", judged=False)) is True
    assert gate.floor_matches(gate_task(), miner=StubMiner(False, 0.0, "target_unreadable", judged=False)) is True
    assert gate.floor_matches(gate_task(), miner=StubMiner(False, 0.0, "target_unreadable", judged=True)) is True


def test_gate_blocks_when_any_compile_was_stopped_by_a_limit():
    assert gate.floor_matches(gate_task(), miner=StubMiner(False, 0.3, compile_limits=1)) is True
    assert gate.floor_matches(gate_task(), miner=StubMiner(False, 0.3, compile_limits=0)) is False


def test_the_gate_names_use_the_two_budgets(monkeypatch):
    seen = []

    class Rec(StubMiner):
        def solve(self, task):
            return self.r

    monkeypatch.setattr(gate, "FloorMiner", lambda b: seen.append(b) or Rec(False, 0.0))
    monkeypatch.setattr(gate, "_miners", {})
    gate.reference_gate(gate_task())
    gate.retrieval_gate(gate_task())
    assert seen == [gate.OFFLINE_BUDGET, gate.RETRIEVAL_BUDGET]


def test_groups_from_groups_json(tmp_path):
    (tmp_path / "groups.json").write_text(json.dumps({"hk1": ["a", "b"], "hk2": ["c"]}))
    by, how = groups_of(tmp_path)
    assert by == {"a": "hk1", "b": "hk1", "c": "hk2"} and how == "groups.json"


def test_groups_fall_back_to_runs_of_eight(tmp_path):
    ids = [f"t{i}" for i in range(10)]
    (tmp_path / "index.json").write_text(json.dumps({"tasks": [{"task_id": i} for i in ids]}))
    by, _ = groups_of(tmp_path)
    assert by["t0"] == by["t7"] == "batch-0" and by["t8"] == "batch-1"


def test_floor_task_reads_only_public_files(tmp_path):
    (tmp_path / "task.json").write_text(json.dumps({
        "task_id": "t1", "symbol": SYMBOL, "tier": "O1", "object_file": "target.o",
        "context_header_file": "context.h", "n_insns": 12, "helpers": ["h"]}))
    (tmp_path / "target.o").write_bytes(b"abc")
    (tmp_path / "context.h").write_text("typedef int t1;")
    (tmp_path / "secret.c").write_text("raise SystemExit")
    t = FloorTask.from_dir(tmp_path)
    assert (t.object, t.helpers, t.tier) == (b"abc", ("h",), "O1")
