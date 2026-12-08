import copy
import re

import pytest

from kober.taskgen import cfront
from kober.taskgen.gate import MIN_INSNS, CorpusData, GateContext, Rejected, data_windows, issue, strip
from kober.taskgen.mutate import Mutant, Rng, find_funcdef, mutate, perturb_const
from kober.taskgen.resample import ResampleGate
from kober.taskgen.synth import synth_fragment
from kober.taskgen.visible import signatures


def run_gate(gen, unit_ast, symbol, host_id, tier="O2", donors=()):
    nn = gen.nn(tier)
    mutant = Mutant(copy.deepcopy(unit_ast), symbol, host_id, list(donors))
    g = GateContext(gen.toolchain, gen.host_image(tier, host_id), nn, gen.data, None)
    return issue(mutant, tier, "test", g, Rng(b"header"))


def reason(gen, *args, **kw):
    with pytest.raises(Rejected) as exc:
        run_gate(gen, *args, **kw)
    return exc.value.reason


def test_unmutated_original_is_rejected_as_identical(gen):
    u = gen.corpus.by_id["zlib/adler32/adler32_z"]
    assert reason(gen, u.ast, u.function, u.id) == "bytes_equal"


def test_a_mutant_the_compiler_trapped_on_is_rejected(gen):
    u = gen.corpus.by_id["zlib/adler32/adler32_z"]
    ast = copy.deepcopy(u.ast)
    trap = cfront.parse("void f(void){ if (len == 7) __builtin_trap(); }").ext[0].body.block_items[0]
    find_funcdef(ast, u.function).body.block_items.insert(0, trap)
    assert reason(gen, ast, u.function, u.id) == "ud2_trap"


def test_mutant_that_does_not_compile_is_rejected(gen):
    u = gen.corpus.by_id["zlib/adler32/adler32_z"]
    ast = copy.deepcopy(u.ast)
    stmt = cfront.parse("void f(void){undeclared_x = 1;}").ext[0].body.block_items[0]
    find_funcdef(ast, u.function).body.block_items.insert(0, stmt)
    assert reason(gen, ast, u.function, u.id) == "compile"


def test_tiny_function_is_rejected(gen):
    ast = cfront.parse("int tiny(int x) { return x + 1; }")
    assert reason(gen, ast, "tiny", "zlib/adler32/adler32_z") == "too_short"
    assert MIN_INSNS == 12


def test_small_edit_of_original_is_rejected_as_too_close(gen):
    u = gen.corpus.by_id["zlib/adler32/adler32_z"]
    ast = copy.deepcopy(u.ast)
    assert perturb_const(find_funcdef(ast, u.function), Rng(b"one-edit"), {"typedefs": cfront.typedef_map(ast)})
    assert reason(gen, ast, u.function, u.id) == "close_to_original"


def test_another_corpus_function_is_rejected_as_close_to_corpus(gen):
    other = gen.corpus.by_id["monocypher/monocypher/crypto_poly1305_init"]
    host = gen.corpus.by_id["zlib/adler32/adler32_z"]
    assert reason(gen, other.ast, other.function, host.id) == "close_to_corpus"


def test_a_corpus_table_in_the_object_is_rejected():
    table = bytes(range(7, 7 + 40))
    data = CorpusData([table])
    assert data.hit(b"\xff" * 5 + table[10:30])
    assert not data.hit(bytes(64))  # runs of a few byte values identify nothing
    assert not data_windows(bytes([0, 1, 2, 3]) * 8)


def test_an_unmutated_helper_that_survives_is_rejected(gen):
    host = gen.corpus.by_id["musl/crypt_crypt_sha512/sha512_update"]
    ast = copy.deepcopy(host.ast)
    target = find_funcdef(ast, host.function)
    ctx = {"typedefs": cfront.typedef_map(ast), "unit": ast, "symbol": host.function}
    for i in range(6):  # move the target far from the corpus; leave the helper untouched
        assert synth_fragment(target, Rng(f"f{i}".encode()), ctx)
    assert reason(gen, ast, host.function, host.id) == "helper_in_corpus"


def test_strip_renames_everything_searchable_and_the_header_holds_no_data(gen):
    u = gen.corpus.by_id["bearssl/hash_sha1/br_sha1_out"]
    s = strip(Mutant(copy.deepcopy(u.ast), u.function, u.id, []), "abc123")
    header = s.header({s.symbol, "memcpy"}, Rng(b"h"))
    assert s.symbol == "fn_abc123"
    for leak in ("br_", "sha1", "enc32be", "buf", "count", "val", "ptr"):
        assert leak not in header and leak not in s.source, leak
    assert s.source.startswith('#include "context.h"')
    assert "memcpy" in header and s.symbol in header


def test_header_has_no_initial_values_and_order_follows_the_seed(gen):
    u = gen.corpus.by_id["musl/crypt_crypt_sha512/sha512crypt"]
    s = strip(Mutant(copy.deepcopy(u.ast), u.function, u.id, []), "abc123")
    headers = {s.header({s.symbol}, Rng(bytes([i]))) for i in range(6)}
    assert len(headers) > 1  # shuffled
    for h in headers:
        assert "0x428a2f98" not in h and "= {" not in h and "static const" not in h
        cfront.parse(h)  # still one valid C translation unit
    assert "0x428a2f98d728ae22" in s.source  # the data lives in the secret source


def test_resample_gate_rejects_a_target_that_a_grammar_draw_reproduces(gen):
    host = gen.corpus.by_id["zlib/adler32/adler32_z"]
    donor = gen.corpus.by_id["musl/string_strlen/strlen"]
    m = mutate(host.id, (host.ast, host.function), [(donor.id, donor.ast, donor.function)], Rng(b"task"))
    gate = ResampleGate(draws=4, rounds=0, chunk=4, fragment_oracle=False, max_m=2, max_mnemonic=2, min_unaligned=-1)
    draw_seed = Rng(m.visible).child("resample").child("draw2").seed
    twin = mutate(host.id, (host.ast, host.function), [(donor.id, donor.ast, donor.function)], Rng(draw_seed),
                  visible=m.visible, sigs=signatures(m.unit))
    s = strip(twin, "0123456789")
    target = gen.toolchain.image(gen.toolchain.compile(s.source, "O2", s.header()), s.symbol)
    verdict, stats = gate.run(m, "O2", "0123456789", target)
    assert verdict == "resample_exact" and stats["evaluations"] == 3


def test_fragment_oracle_rejects_a_target_a_draw_with_the_true_fragments_reproduces(gen):
    host = gen.corpus.by_id["zlib/adler32/adler32_z"]
    donor = gen.corpus.by_id["musl/string_strlen/strlen"]
    m = mutate(host.id, (host.ast, host.function), [(donor.id, donor.ast, donor.function)], Rng(b"task"))
    assert m.fragment_seed
    gate = ResampleGate(draws=4, rounds=0, chunk=4, max_m=2, max_mnemonic=2, min_unaligned=-1)
    draw_seed = Rng(m.visible).child("fragoracle").child("draw1").seed
    twin = mutate(host.id, (host.ast, host.function), [(donor.id, donor.ast, donor.function)], Rng(draw_seed),
                  visible=m.visible, sigs=signatures(m.unit), fragment_seed=m.fragment_seed)
    s = strip(twin, "0123456789")
    target = gen.toolchain.image(gen.toolchain.compile(s.source, "O2", s.header()), s.symbol)
    verdict, stats = gate.run(m, "O2", "0123456789", target)
    assert verdict == "fragoracle_exact" and stats["evaluations"] == 2


def test_resample_gate_rejects_a_search_that_could_not_score_candidates(gen):
    host = gen.corpus.by_id["zlib/adler32/adler32_z"]
    donor = gen.corpus.by_id["musl/string_strlen/strlen"]
    m = mutate(host.id, (host.ast, host.function), [(donor.id, donor.ast, donor.function)], Rng(b"task"))
    gate = ResampleGate(draws=8, rounds=1, batch=4, chunk=8, evaluate=lambda jobs: [None] * len(jobs),
                         fragment_oracle=False)
    verdict, stats = gate.run(m, "O2", "0123456789", None)
    assert verdict == "resample_incomplete" and stats["scored"] == 0


def test_resample_gate_rejects_when_the_climb_scores_too_little(gen):
    host = gen.corpus.by_id["zlib/adler32/adler32_z"]
    donor = gen.corpus.by_id["musl/string_strlen/strlen"]
    m = mutate(host.id, (host.ast, host.function), [(donor.id, donor.ast, donor.function)], Rng(b"task"))
    fine = (False, 0.2, 0.3, 0.9)
    calls = []

    def evaluate(jobs):
        calls.append(len(jobs))
        return [fine] * len(jobs) if len(calls) <= 1 else [None] * len(jobs)

    gate = ResampleGate(draws=8, rounds=2, batch=4, chunk=8, evaluate=evaluate, fragment_oracle=False)
    assert gate.run(m, "O2", "0123456789", None)[0] == "resample_incomplete"
    full = ResampleGate(draws=8, rounds=2, batch=4, chunk=8, evaluate=lambda jobs: [fine] * len(jobs),
                         fragment_oracle=False)
    assert full.run(m, "O2", "0123456789", None)[0] is None


def _numbers(text, prefix):
    return [int(x) for x in re.findall(rf"\b{prefix}(\d+)\b", text)]


def test_stripped_names_are_dense_and_not_in_unit_order(gen):
    u = gen.corpus.by_id["musl/crypt_crypt_sha512/sha512crypt"]
    unordered = set()
    for i in range(6):
        m = Mutant(copy.deepcopy(u.ast), u.function, u.id, [])
        m.visible = bytes([i])
        s = strip(m, "abc123")
        again = strip(m, "abc123")
        assert again.source == s.source and again.header({s.symbol}) == s.header({s.symbol})  # deterministic
        text = s.header({s.symbol}) + s.source
        for prefix in ("t", "s", "E", "f", "fn_abc123_", "d_abc123_"):
            nums = sorted(set(_numbers(text, prefix)))
            assert nums == list(range(1, len(nums) + 1)), prefix  # dense: gaps reveal nothing
        for prefix in ("t", "s", "E", "fn_abc123_", "d_abc123_"):
            seq = list(dict.fromkeys(_numbers(text, prefix)))  # numbers in order of first appearance, unit order
            if len(seq) >= 4:
                unordered.add(seq != sorted(seq))
    assert unordered == {True}  # numbering in unit order would give sorted sequences
