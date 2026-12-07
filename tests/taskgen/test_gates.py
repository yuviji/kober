import copy

import pytest

from kober.taskgen import cfront
from kober.taskgen.gate import MIN_INSNS, Rejected, issue, strip
from kober.taskgen.mutate import Mutant, Rng, find_funcdef, perturb_const


def run_gate(gen, unit_ast, symbol, host_id, tier="O2"):
    nn = gen.nn(tier)
    mutant = Mutant(copy.deepcopy(unit_ast), symbol, host_id, [])
    return issue(mutant, tier, "test", gen.toolchain, nn.images[host_id], nn)


def reason(gen, *args, **kw):
    with pytest.raises(Rejected) as exc:
        run_gate(gen, *args, **kw)
    return exc.value.reason


def test_unmutated_original_is_rejected_as_identical(gen):
    u = gen.corpus.by_id["zlib/adler32/adler32_z"]
    assert reason(gen, u.ast, u.function, u.id) == "bytes_equal"


def test_mutant_that_does_not_compile_is_rejected(gen):
    u = gen.corpus.by_id["zlib/adler32/adler32_z"]
    ast = copy.deepcopy(u.ast)
    find_funcdef(ast, u.function).body.block_items.insert(0, cfront.parse("void f(void){undeclared_x = 1;}").ext[0].body.block_items[0])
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


def test_strip_renames_everything_searchable(gen):
    u = gen.corpus.by_id["bearssl/hash_sha1/br_sha1_out"]
    s = strip(Mutant(copy.deepcopy(u.ast), u.function, u.id, []), "abc123")
    assert s.symbol == "fn_abc123"
    for leak in ("br_", "sha1", "enc32be", "buf", "count", "val", "ptr"):
        assert leak not in s.header and leak not in s.body, leak
    assert "memcpy" in s.header  # libc entry points keep their names
    assert s.symbol in s.header  # the target prototype is part of the context
