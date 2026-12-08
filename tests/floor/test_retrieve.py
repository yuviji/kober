from types import SimpleNamespace

from kober.floor import retrieve
from kober.floor.budget import Budget
from kober.floor.retrieve import Retriever, align_externs, rename_function


def test_rename_function_only_whole_words():
    assert rename_function("int f(int x){return f(x)+ff(x);}", "f", "g") == "int g(int x){return g(x)+ff(x);}"


def reloc(t):
    return SimpleNamespace(target=t)


def img(*targets):
    return SimpleNamespace(fn=SimpleNamespace(relocs=[reloc(t) for t in targets]))


def test_align_externs_renames_pairs_in_order(monkeypatch):
    monkeypatch.setattr(retrieve, "undefined_symbols", lambda obj: ["old_a", "old_b"])
    src = "int fn(void){return old_a() + old_b() + old_a();}"
    out = align_externs(src, b"", img("old_a", "old_b", "old_a"), img("new_a", "new_b", "new_a"))
    assert out == "int fn(void){return new_a() + new_b() + new_a();}"


def test_align_externs_leaves_ambiguous_and_mismatched_alone(monkeypatch):
    monkeypatch.setattr(retrieve, "undefined_symbols", lambda obj: ["old_a"])
    src = "int fn(void){return old_a() + old_a();}"
    assert align_externs(src, b"", img("old_a", "old_a"), img("x", "y")) == src  # maps to two names
    assert align_externs(src, b"", img("old_a"), img("x", "y")) == src  # different reloc counts
    assert align_externs(src, b"", img("old_a"), img("x y")) == src  # not a plain identifier


class FakeHeader:
    def scores(self, header):
        return [(0.9, 5.0, "u1"), (0.8, 4.0, "u2"), (0.1, 1.0, "u3"), (0.7, 3.0, "u4")]


def test_candidates_take_the_top_of_each_ranking_without_repeats(monkeypatch):
    imgs = {"u1": 1, "u2": 2, "u3": 3, "u4": 4}
    corpus = SimpleNamespace(images=lambda tier, tc: SimpleNamespace(main=imgs))
    sim = {1: 0.99, 2: 0.2, 3: 0.95, 4: 0.9}
    monkeypatch.setattr(retrieve, "similarity", lambda target, i: sim[i])
    r = Retriever(corpus, None)
    r._header = FakeHeader()
    task = SimpleNamespace(context_header="", tier="O2")
    got = r.candidates(task, None, Budget(header_k=2, image_k=2))
    assert [(c.unit_id, c.via, c.rank) for c in got] == [
        ("u1", "header", 1), ("u2", "header", 2), ("u3", "image", 2), ("u4", "image", 3)]
