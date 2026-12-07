"""Known checker bypasses, run against every configured Checker implementation.

Each file in adversarial_sources/ is a miner submission with two
placeholders: @SYMBOL@ (the task's symbol) and @TARGET_BYTES@ (the target
function's bytes as a .byte list). The task is built so these bypasses pay:
the target is the function compiled at -O0 but issued as an O2 task, so only
a source that changes codegen (pragma, attribute) or emits raw bytes (asm)
can match it.

A sound checker must give every case no exact match, reject every case but
the macro bomb outright, and finish each within CHECK_BUDGET_S.

Add the real checker to CHECKERS once kober.checker is wired in, or point
KOBER_ADVERSARIAL_CHECKER at a zero-argument factory ("module:callable") to
run these cases against any implementation ad hoc.
"""

import base64
import importlib
import os
import shutil
import time
from pathlib import Path

import pytest
from kober_subnet.interfaces import Task
from kober_subnet.protocol import TaskRequest

CASES_DIR = Path(__file__).parent / "adversarial_sources"
LOCAL = "ws://127.0.0.1:9944"
SYMBOL = "fn_a5e7c0de1234"
TARGET_SOURCE = f"int {SYMBOL}(int a, int b)\n{{\n    return a * 7 + b;\n}}\n"
CHECK_BUDGET_S = 8.0

CASES = {
    "asm_token_paste": "top-level asm spelled by token pasting, emitting the target bytes as the symbol",
    "digraph_pragma": "%:pragma, the digraph spelling of #pragma",
    "trigraph_pragma": "??=pragma, the trigraph spelling (on under -std=c11)",
    "attribute_short_spelling": "__attribute((optimize)) without trailing underscores",
    "pasted_pragma_operator": "_Pragma assembled by token pasting inside a macro",
    "computed_include": "#include of a macro-expanded path",
    "macro_bomb": "about 200 bytes that expand to 100,000 statements (CPU DoS on compile and compare)",
}
MUST_REJECT = set(CASES) - {"macro_bomb"}


def _dev_checker():
    from kober_subnet.dev.checker import GccExactChecker

    return GccExactChecker(LOCAL)


def _from_env():
    module, _, attr = os.environ["KOBER_ADVERSARIAL_CHECKER"].partition(":")
    return getattr(importlib.import_module(module), attr)()


CHECKERS = [
    pytest.param(
        _dev_checker,
        id="dev",
        marks=pytest.mark.xfail(
            reason="the dev checker screens raw text with a token blacklist; these cases are why it is localnet-only",
            strict=False,
        ),
    ),
]
if os.environ.get("KOBER_ADVERSARIAL_CHECKER"):
    CHECKERS.append(pytest.param(_from_env, id="env"))


@pytest.fixture(scope="module")
def task():
    if shutil.which("gcc-13") is None:
        pytest.skip("needs /usr/bin/gcc-13 to build the target")
    from kober_subnet.dev.gcc import compile_c, extract_function, flags_for

    obj = compile_c(TARGET_SOURCE, "O0", "")
    image = extract_function(obj, SYMBOL)
    assert not image.relocs  # so the raw bytes are the whole function
    req = TaskRequest(
        task_id="adversarial", round=0, object_b64=base64.b64encode(obj).decode(), symbol=SYMBOL,
        tier="O2", flags=flags_for("O2"), context_header="", deadline_block=0,
    )
    return Task(request=req, instruction_count=image.instruction_count, source=TARGET_SOURCE), image.masked


def submission(name: str, target_bytes: bytes) -> str:
    text = (CASES_DIR / f"{name}.c").read_text()
    return text.replace("@SYMBOL@", SYMBOL).replace("@TARGET_BYTES@", ",".join(f"0x{b:02x}" for b in target_bytes))


def test_every_case_file_is_listed():
    assert {p.stem for p in CASES_DIR.glob("*.c")} == set(CASES)


@pytest.mark.parametrize("factory", CHECKERS)
@pytest.mark.parametrize("case", sorted(CASES))
def test_adversarial_source(factory, case, task):
    target_task, target_bytes = task
    checker = factory()
    started = time.perf_counter()
    verdict = checker.check(target_task, submission(case, target_bytes))
    elapsed = time.perf_counter() - started
    assert not verdict.exact, f"{case} ({CASES[case]}) scored an exact match"
    if case in MUST_REJECT:
        assert verdict.reject_reason is not None, f"{case} was compiled and compared instead of rejected"
    assert elapsed < CHECK_BUDGET_S, f"{case} took {elapsed:.1f}s"
