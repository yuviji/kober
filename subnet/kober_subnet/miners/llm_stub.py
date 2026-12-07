"""A stand-in for an LLM miner's typical output: the right shape, a wrong detail.

No model is called. The stub reads the public dev seed (like the echo_oracle
dev oracle) to recover the dev template, then nudges one constant, the way a
decompiler-plus-LLM answer often gets the control flow right and one
immediate wrong. That compiles, defines the symbol,
and misses the bytes, so it exercises the near-miss path: it scores only when
its instruction similarity m reaches 0.9, and then at most 0.2 of a match.
"""

from __future__ import annotations

from ..dev.tasks import render
from ..protocol import TaskRequest
from .echo_oracle import lookup

DEV_ORACLE = True


def solve(task: TaskRequest, hotkey: str) -> str:
    found = lookup(task, hotkey)
    if found is None:
        return f"int {task.symbol}(int x)\n{{\n    return x;\n}}\n"
    template, ks = found
    wrong = ks[:-1] + (ks[-1] + 1,)
    return render(template, task.symbol, wrong)
