"""KoberChecker: verdict mapping and validator wiring (kober.checker mocked), and the real checker on the sample pool.

The real-checker tests need the pinned x86-64 GCC 13 toolchain and are skipped without it
(they run in the x86 CI job). The pin test is there too: it fails with the value to set.
"""

import base64
import platform
import sys
from pathlib import Path
from types import SimpleNamespace

import pytest
from kober import checker as kc
from kober_subnet import kober_checker
from kober_subnet.config import SEASON_1
from kober_subnet.interfaces import JUDGED, NOT_JUDGED, Task
from kober_subnet.kober_checker import KoberChecker
from kober_subnet.pool import PoolTaskSource
from kober_subnet.protocol import TaskRequest
from kober_subnet.validator import load_components

REPO = Path(__file__).resolve().parents[2]
NET = "ws://127.0.0.1:9944"


def _toolchain_ok() -> bool:
    """The Season host: native x86-64 Linux with the pinned toolchain fetched."""
    if sys.platform != "linux" or platform.machine() not in ("x86_64", "AMD64"):
        return False
    try:
        kc.checker_version()
        return True
    except kc.ToolchainError:
        return False


needs_toolchain = pytest.mark.skipif(not _toolchain_ok(), reason="needs the pinned x86-64 GCC 13 toolchain")


def make_task() -> Task:
    req = TaskRequest(
        task_id="t1", round=1, object_b64=base64.b64encode(b"OBJ").decode(), symbol="fn_x", tier="O2",
        flags=tuple(kc.compile_flags("O2")), context_header="/* ctx */", deadline_block=0,
    )
    return Task(request=req, instruction_count=10, source="int fn_x(void){return 1;}")


def kv(**kw):
    base = dict(task_id="t1", hotkey="", exact=False, m=0.0, reject_reason=None, checker_version="V", status="judged")
    fields = {**base, **kw}
    return SimpleNamespace(**fields, judged=fields["status"] == "judged")


def _fake_host(monkeypatch):
    """A host that can compile: Linux, a verified toolchain, a probe object."""
    monkeypatch.setattr(kober_checker, "_is_linux", lambda: True)
    monkeypatch.setattr(kober_checker.toolchain, "root_dir", lambda *a, **k: Path("/nowhere"))
    monkeypatch.setattr(kober_checker.kc, "checker_version", lambda: "V")
    monkeypatch.setattr(kober_checker.kc, "compile_target", lambda *a, **k: kc.CompileResult(obj=b"PROBE", reject_reason=None))


@pytest.fixture
def mocked(monkeypatch):
    calls = []
    result = {"v": kv(exact=True, m=1.0)}

    def fake_check(*args, **kw):
        calls.append((args, kw))
        if isinstance(result["v"], Exception):
            raise result["v"]
        return result["v"]

    _fake_host(monkeypatch)
    monkeypatch.setattr(kober_checker.kc, "check", fake_check)
    return calls, result


def test_judged_exact_and_arguments(mocked):
    calls, _ = mocked
    chk = KoberChecker()
    assert chk.version == "V" and chk.dev_only is False
    v = chk.check(make_task(), "src")
    assert (v.exact, v.m, v.reject_reason, v.status, v.checker_version) == (True, 1.0, None, JUDGED, "V")
    args, kw = calls[-1]  # calls[0] is the startup probe
    assert args == (b"OBJ", "fn_x", "src", "O2")
    assert kw == {"context_header": "/* ctx */", "task_id": "t1"}


def test_judged_reject_and_near_miss(mocked):
    _, result = mocked
    chk = KoberChecker()
    result["v"] = kv(reject_reason="inline_asm")
    v = chk.check(make_task(), "s")
    assert v.judged and not v.exact and v.reject_reason == "inline_asm"
    result["v"] = kv(m=0.93)
    v = chk.check(make_task(), "s")
    assert v.judged and v.m == 0.93 and v.reject_reason is None


def test_not_judged_is_not_a_miner_zero(mocked):
    _, result = mocked
    chk = KoberChecker()
    result["v"] = kv(status="not_judged", reject_reason="wall_clock")
    v = chk.check(make_task(), "s")
    assert v.status == NOT_JUDGED and not v.judged and v.reject_reason == "wall_clock"


@pytest.mark.parametrize("exc", [kc.ToolchainError("gone"), kc.ExtractError("missing_symbol", "bad target")])
def test_validator_side_faults_raise(mocked, exc):
    _, result = mocked
    chk = KoberChecker()
    result["v"] = exc
    with pytest.raises(type(exc)):
        chk.check(make_task(), "s")


def test_mismatched_flags_are_a_validator_fault(mocked):
    calls, _ = mocked
    task = make_task()
    bad = Task(request=TaskRequest(**{**task.request.__dict__, "flags": ("-c", "-O2")}), instruction_count=1, source="")
    n = len(calls)
    with pytest.raises(kc.ToolchainError, match="flags"):
        KoberChecker().check(bad, "s")
    assert len(calls) == n + 1  # only the probe ran; the miner's source never compiled


def test_construction_fails_without_the_toolchain(monkeypatch):
    _fake_host(monkeypatch)

    def boom(*a, **k):
        raise kc.ToolchainError("no pinned toolchain")

    monkeypatch.setattr(kober_checker.toolchain, "root_dir", boom)
    with pytest.raises(kc.ToolchainError):
        KoberChecker()


def test_construction_refuses_non_linux(monkeypatch):
    _fake_host(monkeypatch)
    monkeypatch.setattr(kober_checker, "_is_linux", lambda: False)
    with pytest.raises(kc.ToolchainError, match="Linux"):
        KoberChecker()


def test_construction_refuses_a_failed_probe(mocked):
    _, result = mocked
    result["v"] = kv(m=0.5)
    with pytest.raises(kc.ToolchainError, match="probe"):
        KoberChecker()


@pytest.mark.skipif(_toolchain_ok(), reason="this host can compile; the refusal is for hosts that cannot")
def test_load_components_kober_refuses_this_host_unmocked():
    with pytest.raises(SystemExit, match="refusing to start"):
        load_components("none", "kober", "test", SEASON_1)


def test_load_components_kober(monkeypatch, tmp_path):
    _fake_host(monkeypatch)
    monkeypatch.setattr(kober_checker.kc, "check", lambda *a, **k: kv(exact=True, m=1.0))
    _, chk = load_components("none", "kober", NET, SEASON_1)
    assert isinstance(chk, KoberChecker)
    with pytest.raises(SystemExit, match="--checker kober"):
        load_components("pool", "pending", NET, SEASON_1, str(tmp_path), tmp_path / "l.json")
    with pytest.raises(SystemExit, match="goes with"):
        load_components("dev", "pending", NET, SEASON_1)


def test_dev_tasks_refuse_the_season_checker():
    with pytest.raises(SystemExit, match="--checker dev"):
        load_components("dev", "kober", NET, SEASON_1)


# Real checker (x86 CI job)


@needs_toolchain
def test_season_pin_matches_this_checker():
    computed = kc.checker_version()
    assert SEASON_1.checker_version == computed, (
        f"SEASON_1.checker_version is {SEASON_1.checker_version!r} but this checker computes {computed!r}. "
        f"Re-pin: set checker_version in subnet/kober_subnet/config.py to the computed value "
        f"(any edit to kober/checker/*.py changes it)."
    )


@pytest.fixture(scope="module")
def sample_tasks(tmp_path_factory):
    src = PoolTaskSource(REPO / "corpus" / "sample-tasks", tmp_path_factory.mktemp("ledger") / "l.json")
    tasks = []
    for hk in ("a", "b", "c", "d"):
        tasks += src.batch(hk, 0)
    return tasks


@needs_toolchain
def test_every_sample_task_matches_its_own_source(sample_tasks):
    chk = KoberChecker()
    assert len(sample_tasks) >= 4
    bad = [(t.task_id, v) for t in sample_tasks if not ((v := chk.check(t, t.source)).judged and v.exact and v.m == 1.0)]
    assert not bad, bad


@needs_toolchain
def test_inline_asm_is_a_judged_reject(sample_tasks):
    t = sample_tasks[0]
    v = KoberChecker().check(t, f'__asm__("nop");\n{t.source}')
    assert v.judged and not v.exact and v.m == 0.0 and v.reject_reason


@needs_toolchain
def test_wrong_but_compiling_source_is_a_near_miss(sample_tasks):
    chk = KoberChecker()
    for t in sample_tasks:
        lines = t.source.rstrip().split("\n")
        for cut in range(len(lines) - 2, 0, -1):
            v = chk.check(t, "\n".join(lines[:cut] + lines[cut + 1 :]) + "\n")
            if v.judged and v.reject_reason is None and not v.exact:
                assert 0.0 < v.m < 1.0
                return
    pytest.fail("no single-line edit of any sample task compiled to a different function")
