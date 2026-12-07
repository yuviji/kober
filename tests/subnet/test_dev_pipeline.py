"""Real GCC 13 compiles: the dev task source, the dev checker, and the dev miners."""

import asyncio
import hashlib
import shutil
import subprocess
from concurrent.futures import ThreadPoolExecutor
from types import SimpleNamespace

import pytest
from kober_subnet.config import SEASON_1
from kober_subnet.dev.checker import GccExactChecker, screen
from kober_subnet.dev.gcc import COMPILE_TIMEOUT_S, GCC, LIMITS, compile_c, extract_function
from kober_subnet.dev.tasks import DEV_CONTEXT, DevTaskSource
from kober_subnet.miners import echo_oracle, llm_stub, null
from kober_subnet.protocol import AnswerSet, TaskBatch, TaskRequest
from kober_subnet.validator import canonical, verdict_record
from test_transport import make_validator

pytestmark = pytest.mark.skipif(shutil.which(GCC) is None, reason=f"needs {GCC}")

HK_A = "5F1ao9oVvcyMxDGGGwRPtuR4oUXYqBXoxBU1JuyvhfwDfd5P"
HK_B = "5Hj6arpxoaLe3B39vYDpWBUkkxU9Fba2u1bTsfBkH8bWeyh7"
LOCAL = "ws://127.0.0.1:9944"


@pytest.fixture(scope="module")
def checker():
    return GccExactChecker(LOCAL)


@pytest.fixture(scope="module")
def batch_a():
    return DevTaskSource(LOCAL).batch(HK_A, 5)


def test_batch_shape_and_gate(batch_a):
    assert len(batch_a) == SEASON_1.batch_size
    for t in batch_a:
        assert t.instruction_count >= SEASON_1.min_task_instructions
        assert t.request.symbol.startswith("fn_")
        assert t.request.symbol in t.source
        assert t.request.tier in SEASON_1.flag_tiers
        assert t.request.object_bytes[:4] == b"\x7fELF"


def test_batches_are_deterministic(batch_a):
    again = DevTaskSource(LOCAL).batch(HK_A, 5)
    assert [t.request for t in again] == [t.request for t in batch_a]


def test_miners_and_tempos_get_different_tasks(batch_a):
    other_miner = DevTaskSource(LOCAL).batch(HK_B, 5)
    next_tempo = DevTaskSource(LOCAL).batch(HK_A, 6)
    ids = {t.task_id for t in batch_a}
    assert ids.isdisjoint(t.task_id for t in other_miner)
    assert ids.isdisjoint(t.task_id for t in next_tempo)
    objs = {t.request.object_b64 for t in batch_a}
    assert objs.isdisjoint(t.request.object_b64 for t in other_miner)


def test_secret_seed_changes_tasks(batch_a):
    private = DevTaskSource(LOCAL, seed=b"validator-secret").batch(HK_A, 5)
    assert {t.task_id for t in private}.isdisjoint(t.task_id for t in batch_a)


def test_reference_source_is_an_exact_match(batch_a, checker):
    for t in batch_a:
        v = checker.check(t, t.source)
        assert v.exact and v.m == 1.0 and v.reject_reason is None


def test_whitespace_and_renames_still_match(batch_a, checker):
    t = batch_a[0]
    reformatted = t.source.replace("\n", "\n\n").replace("    ", "\t")
    assert checker.check(t, reformatted).exact


def test_echo_oracle_matches(batch_a, checker):
    assert all(checker.check(t, echo_oracle.solve(t.request, HK_A)).exact for t in batch_a)


def test_echo_oracle_cannot_answer_another_miners_tasks(checker):
    t = DevTaskSource(LOCAL).batch(HK_B, 5)[0]
    v = checker.check(t, echo_oracle.solve(t.request, HK_A))
    assert not v.exact and v.reject_reason == "missing_symbol"


def test_llm_stub_compiles_but_never_matches(batch_a, checker):
    for t in batch_a:
        v = checker.check(t, llm_stub.solve(t.request, HK_A))
        assert v.reject_reason is None
        assert not v.exact
        assert 0.0 <= v.m < 1.0


def test_null_miner_is_a_compile_error(batch_a, checker):
    v = checker.check(batch_a[0], null.solve(batch_a[0].request, HK_A))
    assert v == type(v)(False, 0.0, "compile_error", checker.version)


@pytest.mark.parametrize(
    "snippet,reason",
    [
        ('int {s}(void) {{ __asm__("nop"); return 0; }}', "inline_asm"),
        ('int {s}(void) {{ asm volatile(""); return 0; }}', "inline_asm"),
        ("#pragma GCC optimize(\"O0\")\nint {s}(void) {{ return 0; }}", "pragma"),
        ('_Pragma("GCC optimize(\\"O0\\")") int {s}(void) {{ return 0; }}', "pragma"),
        ('__attribute__((section(".text.x"))) int {s}(void) {{ return 0; }}', "attribute"),
        ("[[gnu::naked]] int {s}(void) {{ return 0; }}", "attribute"),
        ("int {s}(int x) {{ return __builtin_popcount(x); }}", "builtin"),
        ("#include <stdio.h>\nint {s}(void) {{ return 0; }}", "include"),
        ('#include "../../etc/passwd"\nint {s}(void) {{ return 0; }}', "include"),
        ('#embed "x.bin"\nint {s}(void) {{ return 0; }}', "embed"),
    ],
)
def test_adversarial_sources_rejected_before_compile(batch_a, checker, snippet, reason):
    t = batch_a[0]
    v = checker.check(t, snippet.format(s=t.request.symbol))
    assert v.reject_reason == reason and not v.exact and v.m == 0.0


def test_embedded_target_bytes_do_not_match(batch_a, checker):
    """A byte array holding the target's code lives in .rodata/.data, not as the function."""
    t = batch_a[0]
    image = extract_function(t.request.object_bytes, t.request.symbol)
    body = ",".join(str(b) for b in image.masked)
    src = f"const unsigned char {t.request.symbol}[] = {{{body}}};\n"
    v = checker.check(t, src)
    assert v.reject_reason == "missing_symbol" and not v.exact


def test_oversized_source_rejected(batch_a, checker):
    assert checker.check(batch_a[0], "/*" + "x" * (65 * 1024) + "*/").reject_reason == "too_large"


def test_context_header_include_is_allowed():
    assert screen('#include "kober_ctx.h"\nint f(void) { return 0; }') is None


def test_relocations_are_masked_and_compared():
    src = "extern int g(int);\nint fn_r(int x) { return g(x) + 1; }\n"
    image = extract_function(compile_c(src, "O2", DEV_CONTEXT), "fn_r")
    assert [r.type for r in image.relocs] == ["R_X86_64_PLT32"]
    site = image.relocs[0].offset
    assert image.masked[site : site + 4] == bytes(4)
    other = src.replace("g(", "h(")
    other_image = extract_function(compile_c(other, "O2", DEV_CONTEXT), "fn_r")
    assert other_image.masked == image.masked  # same bytes after masking
    assert other_image.relocs != image.relocs  # but a different call target: no match


def test_two_validators_produce_identical_verdict_records(batch_a):
    first, second = GccExactChecker(LOCAL), GccExactChecker(LOCAL)
    for t in batch_a:
        for source in (t.source, llm_stub.solve(t.request, HK_A), null.solve(t.request, HK_A)):
            a = canonical(verdict_record(t, HK_A, first.check(t, source), source))
            b = canonical(verdict_record(t, HK_A, second.check(t, source), source))
            assert a == b


def test_verdict_record_pins_source_object_and_flags(batch_a, checker):
    t = batch_a[0]
    record = verdict_record(t, HK_A, checker.check(t, t.source), t.source)
    assert record["source_sha256"] == hashlib.sha256(t.source.encode()).hexdigest()
    assert record["object_sha256"] == hashlib.sha256(t.request.object_bytes).hexdigest()
    assert record["flags"] == list(t.request.flags)
    unanswered = verdict_record(t, HK_A, checker.check(t, t.source), None)
    assert unanswered["source_sha256"] is None


def test_protocol_roundtrip(batch_a):
    req = batch_a[0].request
    assert TaskRequest.from_json(req.to_json()) == req
    batch = TaskBatch(tuple(t.request for t in batch_a))
    assert TaskBatch.from_json(batch.to_json()) == batch
    answers = AnswerSet({req.task_id: "int x;"}, {"strategy": "null"})
    assert AnswerSet.from_json(answers.to_json()) == answers
    with pytest.raises(ValueError):
        AnswerSet.from_json(b'{"answers": {"t": 1}}')
    with pytest.raises(ValueError):
        TaskBatch.from_json(b'{"tasks": []}')


def test_a_validator_restarted_mid_epoch_issues_the_same_batches(tmp_path, batch_a):
    """A miner takes one batch per validator per epoch, so a restarted validator must regenerate exactly
    the batches it issued: the task source is a pure function of (seed, hotkey, round)."""
    serving = [SimpleNamespace(hotkey=HK_A), SimpleNamespace(hotkey=HK_B)]

    def issue():
        v = make_validator(tmp_path, GccExactChecker(LOCAL), task_source=DevTaskSource(LOCAL))
        return asyncio.run(v.batches(5, serving))

    before, after = issue(), issue()
    assert before == after and before[0] == batch_a
    assert len({t.task_id for b in before for t in b}) == 2 * SEASON_1.batch_size
    assert DevTaskSource(LOCAL).batch(HK_A, 6) != batch_a
    assert DevTaskSource(LOCAL, seed=b"another validator").batch(HK_A, 5) != batch_a


def test_200_checks_across_8_threads_never_hang(batch_a, checker):
    """The validator compiles from a thread pool. Each of 200 checks must finish within its compile
    limit plus slack; a child forked from a threaded process that ran Python before exec hung a live round."""
    sources = [(t, t.source if i % 2 == 0 else t.source.replace("return", "return 1 +", 1)) for i, t in
               enumerate(batch_a * 25)]
    limit = 3 * COMPILE_TIMEOUT_S
    with ThreadPoolExecutor(max_workers=8) as pool:
        futures = [pool.submit(checker.check, t, src) for t, src in sources]
        verdicts = [f.result(timeout=limit) for f in futures]
    assert len(verdicts) == 200
    assert sum(v.exact for v in verdicts) >= 100


def test_compiles_set_their_limits_in_argv_not_in_a_preexec_hook(monkeypatch):
    seen = []
    real = subprocess.Popen

    def spy(args, *a, **kw):
        seen.append((list(args), kw.get("preexec_fn")))
        return real(args, *a, **kw)

    monkeypatch.setattr(subprocess, "Popen", spy)
    compile_c("int f(void) { return 1; }\n", "O2")
    argv, preexec = seen[0]
    assert preexec is None
    assert argv[0].endswith("prlimit") and "--cpu=10" in argv and argv[argv.index("--") + 1] == GCC


def test_the_cpu_limit_reaches_the_compiler():
    out = subprocess.run([*LIMITS, "sh", "-c", "ulimit -t; ulimit -f"], capture_output=True, text=True, check=True)
    assert out.stdout.split() == [str(COMPILE_TIMEOUT_S), str((16 << 20) // 512)]
