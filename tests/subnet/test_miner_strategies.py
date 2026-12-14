"""Reference miner strategies: baseline (patterns and retrieval) and llm (iterate-and-check).

Tests that compile use the pinned GCC 13 toolchain and are skipped when it is
not on this machine. Everything else is pure Python and a fake model.
"""

from __future__ import annotations

import base64
import json
import shutil
import urllib.request
from pathlib import Path
from types import SimpleNamespace

import pytest
from kober_subnet.miners import baseline as baseline_mod
from kober_subnet.miners.baseline import (
    BaselineStrategy,
    match_leaf,
    parse_signature,
    render_function,
)
from kober_subnet.miners.bench import render_doc, strategies_for_benchmark
from kober_subnet.miners.bench import Row
from kober_subnet.miners.llm import (
    ChatProvider,
    LlmConfigError,
    LlmStrategy,
    ScriptedProvider,
    extract_source,
    provider_from_env,
)
from kober_subnet.miners.samples import load_samples, repo_root
from kober_subnet.miners.strategy import open_strategy, rank_verdict
from kober_subnet.protocol import TaskRequest

PARAMS_INT = (("int", "v0"),)
PARAMS_2 = (("int", "v0"), ("int", "v1"))


def pinned_gcc_ready() -> bool:
    """True only when bubblewrap is installed and the pinned toolchain has already been fetched.

    Does not download. A machine without the toolchain skips the compile tests.
    """
    if shutil.which("bwrap") is None:
        return False
    try:
        from kober.checker.toolchain import default_dir, host_toolchain

        host_toolchain()
    except Exception:
        return False
    return (default_dir() / "root" / ".kober-toolchain.json").is_file()


needs_gcc = pytest.mark.skipif(not pinned_gcc_ready(), reason="pinned GCC 13 toolchain is not available")


def task(symbol="fn_aaaaaaaaaa", header=None, obj=b"\x7fELF", tier="O2") -> TaskRequest:
    if header is None:
        header = f"int {symbol}(int);\n"
    return TaskRequest(
        task_id="t-bench", round=0, object_b64=base64.b64encode(obj).decode(),
        symbol=symbol, tier=tier, flags=("-O2",), context_header=header, deadline_block=0,
    )


class _Unit:
    def __init__(self, unit_id, function, text):
        self.id = unit_id
        self.function = function
        self.text = text


class _Corpus:
    def __init__(self, units):
        self.by_id = {unit.id: unit for unit in units}


class _Index:
    def __init__(self, rows):
        self.rows = rows

    def scores(self, header):
        return list(self.rows)


def _verdict(exact=False, m=0.0, reject=None, judged=True):
    return SimpleNamespace(exact=exact, m=m, reject_reason=reject, judged=judged)


class _FakeModel:
    def __init__(self, replies):
        self.replies = list(replies)
        self.prompts = []

    def complete(self, prompt):
        self.prompts.append(prompt)
        if not self.replies:
            raise AssertionError("model was called after its replies ran out")
        return self.replies.pop(0)


# --- strategy seam ----------------------------------------------------------


def test_null_strategy_still_loads():
    module, strategy = open_strategy("null")
    assert module.solve is strategy.solve
    text = strategy.solve(task(), "hk")
    assert "not C" in text


def test_dev_oracle_flag_stays_on_the_module():
    module, strategy = open_strategy("echo_oracle")
    assert module.DEV_ORACLE is True
    assert strategy.solve is module.solve


def test_open_strategy_rejects_a_path():
    with pytest.raises(SystemExit):
        open_strategy("../null")


def test_open_strategy_builds_baseline_and_llm():
    _module, baseline = open_strategy("baseline")
    _module, llm = open_strategy("llm")
    assert baseline.name == "baseline"
    assert llm.name == "llm"
    assert isinstance(llm.model, ScriptedProvider)


def test_rank_prefers_exact_over_a_high_near_miss():
    assert rank_verdict(_verdict(exact=True, m=1.0)) > rank_verdict(_verdict(m=0.99))
    assert rank_verdict(_verdict(m=0.2)) > rank_verdict(_verdict(reject="compile_error"))
    assert rank_verdict(None) < rank_verdict(_verdict(reject="compile_error"))


# --- baseline ---------------------------------------------------------------


def test_strategies_do_not_name_secret_sources():
    root = Path(baseline_mod.__file__).read_text()
    from kober_subnet.miners import llm as llm_mod

    root += Path(llm_mod.__file__).read_text()
    assert '"secret.c"' not in root and "'secret.c'" not in root
    assert '"secret.json"' not in root and "'secret.json'" not in root


def test_parse_signature_names_stripped_parameters():
    header = (repo_root() / "corpus/sample-tasks/bca4428a540f19781574de3c/context.h").read_text()
    sig = parse_signature(header, "fn_071757150c")
    assert sig is not None
    assert sig.ret == "t1"
    assert [name for _typ, name in sig.params] == ["v0", "v1", "v2"]
    assert sig.declarator("fn_071757150c") == "t1 fn_071757150c(t1 v0, t1 v1, long v2)"


def test_array_parameters_are_spelled_as_c():
    header = (repo_root() / "corpus/sample-tasks/0f7c21d78a40dd3bbc18d7a2/context.h").read_text()
    sig = parse_signature(header, "fn_f86311f25d")
    assert sig is not None
    assert sig.declarator("fn_f86311f25d") == (
        "void fn_f86311f25d(t17 v0[64], const t17 v1[64], const t17 *v2, size_t v3)"
    )


def test_parse_signature_of_a_pointer_return():
    sig = parse_signature("int *fn_aaaaaaaaaa(const int *);\n", "fn_aaaaaaaaaa")
    assert sig.ret == "int *"
    assert sig.params == (("const int *", "v0"),)
    assert not sig.integer_return()


@pytest.mark.parametrize(
    ("insns", "params", "body"),
    [
        ([("mov", "eax, edi"), ("ret", "")], PARAMS_INT, "return v0;"),
        ([("xor", "eax, eax"), ("ret", "")], PARAMS_INT, "return 0;"),
        ([("mov", "eax, 0x2a"), ("ret", "")], PARAMS_INT, "return 42;"),
        ([("lea", "eax, [rdi + 3]"), ("ret", "")], PARAMS_INT, "return v0 + 3;"),
        ([("lea", "eax, [rdi - 5]"), ("ret", "")], PARAMS_INT, "return v0 - 5;"),
        ([("lea", "eax, [rdi + rsi]"), ("ret", "")], PARAMS_2, "return v0 + v1;"),
        ([("lea", "eax, [rdi*4]"), ("ret", "")], PARAMS_INT, "return v0 << 2;"),
        ([("mov", "eax, edi"), ("neg", "eax"), ("ret", "")], PARAMS_INT, "return -v0;"),
        ([("mov", "eax, edi"), ("xor", "eax, 7"), ("ret", "")], PARAMS_INT, "return v0 ^ 7;"),
        ([("movzx", "eax, dil"), ("ret", "")], PARAMS_INT, "return v0 & 255;"),
        (
            [("mov", "eax, edi"), ("shr", "eax, 2"), ("ret", "")],
            (("unsigned", "v0"),),
            "return v0 >> 2;",
        ),
        (
            [("mov", "eax, edi"), ("sar", "eax, 2"), ("ret", "")],
            PARAMS_INT,
            "return v0 >> 2;",
        ),
        (
            [
                ("push", "rbp"), ("mov", "rbp, rsp"),
                ("mov", "dword ptr [rbp - 4], edi"),
                ("mov", "dword ptr [rbp - 8], esi"),
                ("mov", "edx, dword ptr [rbp - 4]"),
                ("mov", "eax, dword ptr [rbp - 8]"),
                ("add", "eax, edx"),
                ("pop", "rbp"), ("ret", ""),
            ],
            PARAMS_2,
            "return v0 + v1;",
        ),
    ],
)
def test_match_leaf_recognizes_gcc_shapes(insns, params, body):
    assert match_leaf(list(insns), params) == body


def test_match_leaf_refuses_a_call_and_a_signed_logical_shift():
    assert match_leaf([("call", "foo"), ("ret", "")], PARAMS_INT) is None
    assert match_leaf([("mov", "eax, edi"), ("shr", "eax, 2"), ("ret", "")], PARAMS_INT) is None


def test_baseline_pattern_beats_retrieval_when_nothing_is_compiled():
    corpus = _Corpus([_Unit("u", "old", "int old(int x)\n{\n    return x + 1;\n}\n")])
    index = _Index([(0.9, 3.0, "u")])

    def disasm(_task):
        return [("mov", "eax, edi"), ("ret", "")], False

    strategy = BaselineStrategy(corpus=corpus, index=index, checker=None, disassemble_fn=disasm)
    source = strategy.solve(task(), "hk")
    assert source == strategy.solve(task(), "other-hotkey")
    assert "return v0;" in source
    assert "old" not in source


def test_baseline_retrieval_renames_the_corpus_function():
    corpus = _Corpus([_Unit("u", "old_name", "int old_name(int x)\n{\n    return x;\n}\n")])
    # A higher-scoring id that is not in the corpus is skipped; the real unit is used.
    index = _Index([(0.9, 2.0, "missing"), (0.2, 1.0, "u")])

    def disasm(_task):
        return [("call", "somewhere"), ("ret", "")], True

    strategy = BaselineStrategy(
        corpus=corpus, index=index, checker=None, disassemble_fn=disasm, retrieve_k=2,
    )
    source = strategy.solve(task(), "hk")
    assert "old_name" not in source
    assert "int fn_aaaaaaaaaa(int x)" in source
    assert '#include "context.h"' not in source


def test_baseline_checker_keeps_the_better_candidate():
    corpus = _Corpus([_Unit("u", "old", "int old(int x)\n{\n    return 7;\n}\n")])
    index = _Index([(1.0, 1.0, "u")])

    def disasm(_task):
        return [("mov", "eax, edi"), ("ret", "")], False

    def checker(_task, source):
        if "return 7" in source:
            return _verdict(exact=True, m=1.0)
        return _verdict(m=0.05)

    strategy = BaselineStrategy(
        corpus=corpus, index=index, checker=checker, disassemble_fn=disasm,
    )
    assert "return 7" in strategy.solve(task(), "hk")


def test_baseline_stops_after_an_exact_pattern():
    calls = []
    corpus = _Corpus([_Unit("u", "old", "int old(int x) { return 1; }\n")])
    index = _Index([(1.0, 1.0, "u")])

    def disasm(_task):
        return [("xor", "eax, eax"), ("ret", "")], False

    def checker(_task, source):
        calls.append(source)
        return _verdict(exact=True, m=1.0)

    strategy = BaselineStrategy(corpus=corpus, index=index, checker=checker, disassemble_fn=disasm)
    assert "return 0;" in strategy.solve(task(), "hk")
    assert len(calls) == 1


def test_baseline_stub_is_the_answer_when_retrieval_is_rejected():
    corpus = _Corpus([_Unit("u", "old", "int old(int x) { return 1; }\n")])
    index = _Index([(1.0, 1.0, "u")])

    def disasm(_task):
        return [], True

    def checker(_task, source):
        if "return 1" in source:
            return _verdict(reject="compile_error")
        return _verdict(m=0.01)

    strategy = BaselineStrategy(corpus=corpus, index=index, checker=checker, disassemble_fn=disasm)
    source = strategy.solve(task(), "hk")
    assert "return 0;" in source
    assert '#include "context.h"' in source


# --- llm --------------------------------------------------------------------


def test_llm_keeps_the_best_of_three_rounds():
    model = _FakeModel([
        "```c\nint fn_aaaaaaaaaa(int v0)\n{\n    return 1;\n}\n```",
        "int fn_aaaaaaaaaa(int v0)\n{\n    return 2;\n}\n",
        "int fn_aaaaaaaaaa(int v0)\n{\n    return 3;\n}\n",
    ])
    scores = {"return 1": 0.2, "return 2": 0.95, "return 3": 0.1}

    def checker(_task, source):
        score = next(value for key, value in scores.items() if key in source)
        return _verdict(m=score)

    def disasm(_task):
        return [("mov", "eax, 1"), ("ret", "")], False

    strategy = LlmStrategy(model=model, checker=checker, rounds=3, disassemble_fn=disasm)
    assert "return 2" in strategy.solve(task(), "hk")
    assert len(model.prompts) == 3
    assert "M: 0.200000" in model.prompts[1]
    assert "PREVIOUS:" in model.prompts[1]


def test_llm_stops_on_an_exact_match():
    model = _FakeModel(["int fn_aaaaaaaaaa(int v0)\n{\n    return 1;\n}\n", "should not be asked"])

    def checker(_task, source):
        return _verdict(exact=True, m=1.0)

    strategy = LlmStrategy(model=model, checker=checker, rounds=4, disassemble_fn=lambda _t: ([], False))
    assert "return 1" in strategy.solve(task(), "hk")
    assert model.replies == ["should not be asked"]


def test_llm_stops_when_the_model_repeats_itself():
    same = "int fn_aaaaaaaaaa(int v0)\n{\n    return 4;\n}\n"
    model = _FakeModel([same, same, same])
    strategy = LlmStrategy(
        model=model, checker=lambda _t, _s: _verdict(m=0.3), rounds=4, disassemble_fn=lambda _t: ([], False),
    )
    assert "return 4" in strategy.solve(task(), "hk")
    assert len(model.prompts) == 2


def test_scripted_provider_refines_a_constant_and_keeps_the_better_one():
    def disasm(_task):
        return [("mov", "eax, 5"), ("add", "eax, 9"), ("ret", "")], True

    seen = []

    def checker(_task, source):
        seen.append(source)
        score = 0.8 if "return 9" in source else 0.2
        return _verdict(m=score)

    strategy = LlmStrategy(model=ScriptedProvider(), checker=checker, rounds=4, disassemble_fn=disasm)
    source = strategy.solve(task(), "hk")
    assert "return 9" in source
    assert any("return 5" in item for item in seen)
    assert '#include "context.h"' in source


def test_scripted_provider_rebuilds_after_a_compile_failure():
    prompt_ok = ScriptedProvider().complete(
        "SIGNATURE: void fn_aaaaaaaaaa(void)\nIMMEDIATES:\nHEADER:\nint x;\nEND HEADER\n"
    )
    assert prompt_ok.startswith('#include "context.h"\n')
    assert "return;" in prompt_ok
    fenced = extract_source("here:\n```c\nint fn(void) { return 1; }\n```\n")
    assert fenced.startswith("int fn")


def test_default_provider_is_local_even_if_a_key_is_set(monkeypatch):
    monkeypatch.delenv("KOBER_LLM_PROVIDER", raising=False)
    monkeypatch.setenv("KOBER_LLM_API_KEY", "sk-test-not-a-real-key")
    assert isinstance(provider_from_env(), ScriptedProvider)


def test_openai_without_a_key_does_not_connect(monkeypatch):
    monkeypatch.setenv("KOBER_LLM_PROVIDER", "openai")
    monkeypatch.delenv("KOBER_LLM_API_KEY", raising=False)

    def boom(*_args, **_kwargs):
        raise AssertionError("urlopen was called")

    monkeypatch.setattr(urllib.request, "urlopen", boom)
    with pytest.raises(LlmConfigError):
        provider_from_env()


def test_openai_provider_posts_chat_completions(monkeypatch):
    captured = {}

    class _Response:
        def __enter__(self):
            return self

        def __exit__(self, *_args):
            return False

        def read(self):
            return json.dumps({"choices": [{"message": {"content": "```c\nint fn(void){return 1;}\n```"}}]}).encode()

    def fake_urlopen(request, timeout=0):
        captured["url"] = request.full_url
        captured["auth"] = request.get_header("Authorization")
        captured["body"] = json.loads(request.data.decode())
        captured["timeout"] = timeout
        return _Response()

    monkeypatch.setattr(urllib.request, "urlopen", fake_urlopen)
    provider = ChatProvider("openai", "https://example.test/v1", "sk-test-not-a-real-key", "test-model")
    text = provider.complete("hello")
    assert "return 1" in text
    assert captured["url"] == "https://example.test/v1/chat/completions"
    assert captured["auth"] == "Bearer sk-test-not-a-real-key"
    assert captured["body"]["model"] == "test-model"
    assert captured["body"]["temperature"] == 0
    assert captured["body"]["messages"][0]["content"] == "hello"


def test_anthropic_provider_posts_messages(monkeypatch):
    captured = {}

    class _Response:
        def __enter__(self):
            return self

        def __exit__(self, *_args):
            return False

        def read(self):
            return json.dumps({"content": [{"type": "text", "text": "int fn(void){return 2;}\n"}]}).encode()

    def fake_urlopen(request, timeout=0):
        captured["url"] = request.full_url
        captured["key"] = request.get_header("X-api-key")
        captured["body"] = json.loads(request.data.decode())
        return _Response()

    monkeypatch.setattr(urllib.request, "urlopen", fake_urlopen)
    provider = ChatProvider("anthropic", "https://example.test", "sk-test-not-a-real-key", "test-model")
    assert "return 2" in provider.complete("hi")
    assert captured["url"] == "https://example.test/v1/messages"
    assert captured["body"]["model"] == "test-model"
    assert captured["key"] == "sk-test-not-a-real-key"


def test_benchmark_forces_the_scripted_provider(monkeypatch):
    monkeypatch.setenv("KOBER_LLM_PROVIDER", "openai")
    monkeypatch.setenv("KOBER_LLM_API_KEY", "sk-test-not-a-real-key")

    def boom(*_args, **_kwargs):
        raise AssertionError("urlopen was called")

    monkeypatch.setattr(urllib.request, "urlopen", boom)
    built = strategies_for_benchmark()
    assert built[0][0] == "baseline"
    assert isinstance(built[1][1].model, ScriptedProvider)


def test_render_doc_includes_measured_cells():
    rows = [
        Row("baseline", "abc", "demo-hotkey-0", "O2", 16, False, 0.2, 0.0, None, True, 0.5, False),
        Row("llm", "abc", "demo-hotkey-0", "O2", 16, False, 0.01, 0.0, None, True, 1.25, False),
    ]
    text = render_doc(
        {"cpu": "test-cpu", "machine": "x86_64", "python": "3.12.0", "toolchain": "gcc-test", "checker": "checker-test"},
        rows, 1.5, 4,
    )
    assert "| baseline | 1 | 0 | 0 | 0.0000 | 0.2000 |" in text
    assert "| llm | 1 | 0 | 0 | 0.0000 | 0.0100 |" in text
    assert "scripted" in text
    assert "secret.c" in text


def test_samples_loader_reads_32_tasks_and_not_their_secrets(monkeypatch):
    opened = []
    real_text = Path.read_text
    real_bytes = Path.read_bytes

    def text(self, *args, **kwargs):
        opened.append(self.name)
        if self.name in {"secret.c", "secret.json"}:
            raise AssertionError(self)
        return real_text(self, *args, **kwargs)

    def blob(self, *args, **kwargs):
        opened.append(self.name)
        if self.name in {"secret.c", "secret.json"}:
            raise AssertionError(self)
        return real_bytes(self, *args, **kwargs)

    monkeypatch.setattr(Path, "read_text", text)
    monkeypatch.setattr(Path, "read_bytes", blob)
    samples = load_samples()
    assert len(samples) == 32
    assert {sample.hotkey for sample in samples} == {f"demo-hotkey-{i}" for i in range(4)}
    assert all(sample.request.symbol.startswith("fn_") for sample in samples)
    assert "secret.c" not in opened


# --- pinned compiler --------------------------------------------------------


_LEAF_CASES = [
    ("int fn(int v0) { return v0; }\n", "int fn(int);\n", "return v0;"),
    ("int fn(int v0) { return 0; }\n", "int fn(int);\n", "return 0;"),
    ("int fn(int v0) { return 42; }\n", "int fn(int);\n", "return 42;"),
    ("int fn(int v0) { return v0 + 3; }\n", "int fn(int);\n", "return v0 + 3;"),
    ("int fn(int v0) { return v0 - 5; }\n", "int fn(int);\n", "return v0 - 5;"),
    ("int fn(int v0, int v1) { return v0 + v1; }\n", "int fn(int, int);\n", "return v0 + v1;"),
    ("int fn(int v0) { return -v0; }\n", "int fn(int);\n", "return -v0;"),
    ("int fn(int v0) { return v0 << 2; }\n", "int fn(int);\n", "return v0 << 2;"),
    ("int fn(int v0) { return v0 & 255; }\n", "int fn(int);\n", "return v0 & 255;"),
    ("unsigned fn(unsigned v0) { return v0 >> 2; }\n", "unsigned fn(unsigned);\n", "return v0 >> 2;"),
    ("int fn(int v0) { return v0 >> 2; }\n", "int fn(int);\n", "return v0 >> 2;"),
    ("long fn(long v0) { return v0; }\n", "long fn(long);\n", "return v0;"),
]


@needs_gcc
def test_array_parameter_stub_compiles():
    from kober.checker import check

    sample = next(item for item in load_samples() if item.request.task_id == "0f7c21d78a40dd3bbc18d7a2")
    source = LlmStrategy(model=ScriptedProvider(), checker=None, rounds=1).solve(sample.request, "hk")
    verdict = check(
        sample.request.object_bytes, sample.request.symbol, source, sample.request.tier,
        context_header=sample.request.context_header, task_id=sample.request.task_id,
    )
    assert verdict.judged and verdict.reject_reason is None


@needs_gcc
@pytest.mark.parametrize("tier", ["O0", "O1", "O2", "Os"])
@pytest.mark.parametrize("source,header,body", _LEAF_CASES)
def test_leaf_pattern_matches_the_pinned_compiler(tier, source, header, body):
    from kober.checker import check, compile_source

    built = compile_source(source, tier)
    assert built.ok, built.reject_reason
    sig = parse_signature(header, "fn")
    assert match_leaf(__insns(built.obj), sig.params) == body
    candidate = render_function(sig, "fn", body, False)
    verdict = check(built.obj, "fn", candidate, tier, context_header=header)
    assert verdict.judged and verdict.exact

    strategy = BaselineStrategy(
        corpus=_Corpus([]), index=_Index([]), checker=None,
    )
    request = TaskRequest(
        task_id="leaf", round=0, object_b64=base64.b64encode(built.obj).decode(),
        symbol="fn", tier=tier, flags=("-O2",), context_header=header, deadline_block=0,
    )
    assert strategy.solve(request, "hk") == candidate


def __insns(obj: bytes):
    import capstone
    from kober.checker.elf import extract

    image = extract(obj, "fn")
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    return [(insn.mnemonic, insn.op_str) for insn in md.disasm(image.code, 0)]
