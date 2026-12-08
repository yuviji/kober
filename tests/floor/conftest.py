"""The fake_world fixture: a FloorMiner over fake corpus, toolchain and checker."""

from __future__ import annotations

import difflib
import re
from types import SimpleNamespace

import pytest
from floor_fakes import SYMBOL, FakeCorpus, FakeToolchain, StubRetriever, norm

from kober.floor import miner as miner_mod
from kober.floor import retrieve as retrieve_mod
from kober.floor.budget import Budget
from kober.floor.miner import FloorMiner
from kober.floor.task import FloorTask


@pytest.fixture
def fake_world(monkeypatch):
    def similarity(a, b):  # order-blind, like an instruction-token score that rewards the right operations
        ta, tb = sorted(re.findall(r"\w+|\S", a.source)), sorted(re.findall(r"\w+|\S", b.source))
        return difflib.SequenceMatcher(None, ta, tb).ratio()

    monkeypatch.setattr(miner_mod, "similarity", similarity)

    state = SimpleNamespace(unjudged_first=0, reject=set(), calls=0)

    def check(obj, symbol, source, tier, header=None, task_id=""):
        state.calls += 1
        if state.unjudged_first > 0:
            state.unjudged_first -= 1
            return SimpleNamespace(exact=False, m=0.0, reject_reason="limit_wall_clock", judged=False)
        if norm(source) in state.reject:
            return SimpleNamespace(exact=False, m=0.0, reject_reason="banned_token:asm", judged=True)
        same = norm(source).encode() == obj
        return SimpleNamespace(exact=same, m=1.0 if same else 0.5, reject_reason=None, judged=True)

    monkeypatch.setattr(miner_mod, "check", check)
    monkeypatch.setattr(retrieve_mod, "undefined_symbols", lambda obj: [])

    def make(target_src: str, corpus: dict[str, str], budget: Budget = Budget(), retrieved=None, decompiler=None):
        m = FloorMiner(budget, FakeCorpus(corpus), FakeToolchain(), decompiler=decompiler)
        m.retriever = StubRetriever(retrieved if retrieved is not None else list(corpus))
        task = FloorTask("t1", SYMBOL, "O2", norm(target_src.replace("TARGET", SYMBOL)).encode(), "", 20)
        return m, task

    make.state = state
    return make
