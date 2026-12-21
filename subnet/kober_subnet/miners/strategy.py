"""The miner strategy seam.

The neuron calls ``solve(task, hotkey) -> str`` and submits that C source.
A module in this package is a strategy when it defines ``solve``, which is
how ``null``, ``echo_oracle`` and ``llm_stub`` already work. A module may
also define ``build_strategy()`` and return an object with ``solve``; the
neuron keeps that one object for the process, so a strategy can cache an
index or a model client.

``--strategy`` names the module (``baseline``, ``llm``, ``null``, ...).
"""

from __future__ import annotations

import importlib
import inspect
import re
from typing import Protocol

from ..protocol import TaskRequest

_NAME = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")


class Strategy(Protocol):
    """One miner's answer function. ``hotkey`` is the miner's own hotkey."""

    def solve(self, task: TaskRequest, hotkey: str) -> str:
        """C source for ``task``. The validator compiles it; this process does not have to."""


def rank_verdict(verdict) -> tuple:
    """Higher is better: a compiled comparison, then an exact match, then m.

    A missing verdict (this host cannot compile) ranks below anything judged.
    A rejected submission ranks below a compiled mismatch, whatever m says.
    """
    if verdict is None:
        return (-1, 0, 0.0)
    judged = getattr(verdict, "judged", True)
    if not judged:
        return (0, 0, 0.0)
    rejected = bool(getattr(verdict, "reject_reason", None))
    exact = bool(getattr(verdict, "exact", False)) and not rejected
    m = 0.0 if rejected else float(getattr(verdict, "m", 0.0) or 0.0)
    return (0 if rejected else 1, 1 if exact else 0, m)


class AutoChecker:
    """``kober.checker.check``, disabled for the rest of the process if this host cannot compile.

    The first call fetches and verifies the pinned toolchain. A ``ToolchainError``
    (no bubblewrap, no fetched compiler, a host the pin refuses) is remembered
    and later calls return None, so a miner still answers.
    """

    def __init__(self) -> None:
        self.disabled = False
        self.reason = ""

    def __call__(self, task: TaskRequest, source: str):
        if self.disabled:
            return None
        try:
            from kober.checker import check
            from kober.checker.toolchain import ToolchainError
        except Exception as exc:
            self.disabled = True
            self.reason = type(exc).__name__
            return None
        try:
            return check(
                task.object_bytes,
                task.symbol,
                source,
                task.tier,
                context_header=task.context_header or None,
                task_id=task.task_id,
            )
        except ToolchainError as exc:
            self.disabled = True
            self.reason = str(exc)
            return None


def _accepted(build, options: dict) -> dict:
    """The options (not None) that ``build`` takes by name; the rest are ignored."""
    params = inspect.signature(build).parameters
    if any(p.kind is inspect.Parameter.VAR_KEYWORD for p in params.values()):
        return {k: v for k, v in options.items() if v is not None}
    return {k: v for k, v in options.items() if v is not None and k in params}


def open_strategy(name: str, **options):
    """``(module, strategy)`` for ``--strategy name``.

    ``options`` (``model``, ``max_usd``, ...) go to ``build_strategy`` when it accepts them.

    ``strategy`` is the object the neuron calls. ``module`` is the module, so
    the neuron can still see ``DEV_ORACLE``.
    """
    if not _NAME.fullmatch(name):
        raise SystemExit(f"unknown strategy {name!r}")
    try:
        module = importlib.import_module(f"kober_subnet.miners.{name}")
    except ModuleNotFoundError as exc:
        raise SystemExit(f"unknown strategy {name!r}") from exc
    build = getattr(module, "build_strategy", None)
    if build is not None:
        strategy = build(**_accepted(build, options))
    elif hasattr(module, "solve"):
        strategy = module
    else:
        raise SystemExit(f"{name} does not define solve()")
    if not hasattr(strategy, "solve"):
        raise SystemExit(f"{name} strategy has no solve()")
    return module, strategy
