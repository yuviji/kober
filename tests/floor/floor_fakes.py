"""Fakes for the fast floor tests: sources are tiny real C, "images" are the source text itself."""

from __future__ import annotations

from types import SimpleNamespace

from kober.taskgen import cfront

SYMBOL = "fn_aaaaaaaaaa"


def norm(source: str) -> str:
    return cfront.generate(cfront.parse(source))


class FakeImage:
    def __init__(self, source: str):
        self.source = source
        self.fn = SimpleNamespace(relocs=())

    def same_as(self, other: FakeImage) -> bool:
        return self.source == other.source


class FakeToolchain:
    """compile() succeeds for any source that parses; the object is the normalised source."""

    version = "fake"

    def __init__(self):
        self.compiles = 0

    def compile(self, source, tier, context_header=None):
        self.compiles += 1
        try:
            return norm(source).encode()
        except cfront.ParseError:
            return None

    def image(self, obj, symbol):
        return FakeImage(obj.decode())


class FakeUnit(SimpleNamespace):
    pass


class FakeCorpus:
    def __init__(self, texts: dict[str, str], function="orig"):
        self.by_id = {uid: FakeUnit(id=uid, text=t, function=function) for uid, t in texts.items()}
        self.units = list(self.by_id.values())


class StubRetriever:
    def __init__(self, unit_ids):
        self.unit_ids = unit_ids

    def candidates(self, task, target, budget):
        from kober.floor.retrieve import Candidate

        return [Candidate(u, "header", i) for i, u in enumerate(self.unit_ids, 1)]

    def warm(self, tiers):
        pass


