import pytest

from kober.taskgen import cfront
from kober.taskgen.mutate import EDITS, Rng, find_funcdef, mutate
from kober.taskgen.synth import synth_fragment
from kober.taskgen.toolchain import Toolchain
from kober.taskgen.visible import redraw_literal, rewrite_data, rewrite_literals, shuffle_fields

SNIPPET = """
typedef unsigned int u32;
struct pt { int x; int y; long z; };
static const u32 table[4] = {0x9e3779b9, 0x7f4a7c15, 0x85ebca6b, 0xc2b2ae35};
static int helper(int v)
{
  int w = v * 5 + 1;
  return w ^ (v >> 2);
}
int classify(int k, int *out, struct pt *p)
{
  int i, s = 0, a, b;
  for (i = 0; i < k; i++) { s = s + out[i] + 3; out[i] = s; }
  for (i = 0; i < k; i++) { s = s ^ out[i]; }
  for (i = 0; i < k; i++) { s = s - 1; }
  while (s > 100) s -= 7;
  do { s ^= 5; } while (s & 1);
  if (k == 1) s += 10; else if (k == 2) s += 20; else if (k == 3) s += 30; else s -= 1;
  switch (s & 3) { case 0: s += p->x; break; case 1: case 2: s -= p->y; break; default: return -1; }
  if (s < 0 && k > 2) return 0; else s = s << 2;
  a = k + 1;
  b = k * 8;
  s = s * 3 + (k + 9) + a;
  s = s ^ 4;
  s = s + 2 + b;
  s = helper(s);
  helper(k);
  s = (s + a) + b;
  return s + (int) table[k & 3];
}
"""

DONOR = """
typedef unsigned long size_t;
static int bump(int v) { return v * 5 + 1; }
size_t count_nonzero(const unsigned char *buf, size_t n)
{
  size_t c = 0;
  while (n--) { if (*buf++) c += bump(c); }
  return c;
}
"""

tc = Toolchain()


@pytest.mark.parametrize("name", sorted(EDITS))
def test_operator_applies_and_still_compiles(name):
    op = EDITS[name][0]
    ast = cfront.parse(SNIPPET)
    before = cfront.generate(ast)
    fd = find_funcdef(ast, "classify")
    assert op(fd, Rng(name.encode()), {"typedefs": cfront.typedef_map(ast), "unit": ast, "symbol": "classify"})
    after = cfront.generate(ast)
    assert after != before
    for tier in ("O0", "O2"):
        assert tc.compile(after, tier) is not None, after


def test_synthesised_fragment_compiles_and_stays_live():
    ast = cfront.parse(SNIPPET)
    fd = find_funcdef(ast, "classify")
    ctx = {"typedefs": cfront.typedef_map(ast), "unit": ast, "symbol": "classify"}
    base = tc.image(tc.compile(cfront.generate(ast), "O2"), "classify").n_insns
    for i in range(3):
        assert synth_fragment(fd, Rng(f"frag{i}".encode()), ctx)
    text = cfront.generate(ast)
    img = tc.image(tc.compile(text, "O2"), "classify")
    assert img.n_insns > base + 20, (base, img.n_insns)  # the optimiser could not fold the fragments away


def test_visible_rewrites_are_keyed_by_item_and_change_what_a_miner_sees():
    a, b = cfront.parse(SNIPPET), cfront.parse(SNIPPET)
    for ast in (a, b):
        assert shuffle_fields(ast, Rng(b"v").child("fields")) == ["pt"]
        assert rewrite_data(ast, Rng(b"v").child("data")) == 4
    assert cfront.generate(a) == cfront.generate(b)
    assert "0x9e3779b9" not in cfront.generate(a)


def test_literal_redraw_keeps_escapes_and_conversions():
    out = redraw_literal('"rounds=%u$\\x41g\\n%-8.3lf"', Rng(b"lit"))
    assert out.startswith('"') and out.endswith('"')
    assert "%u$" in out and "\\x41" in out and "\\n" in out and "%-8.3lf" in out
    assert out[8] not in "0123456789abcdefABCDEF"  # the letter after a hex escape must not extend it
    assert "rounds" not in out
    unit = cfront.parse('const char *f(void) { return "rounds=%u$"; }\nconst char *g(void) { return "rounds=%u$"; }')
    rewrite_literals(unit, Rng(b"lit"))
    text = cfront.generate(unit)
    assert "rounds" not in text and text.count(text.split('"')[1]) == 2  # equal literals, equal rewrites


def test_fusion_splices_donor_and_keeps_host_signature():
    host = cfront.parse(SNIPPET)
    donor = cfront.parse(DONOR)
    m = mutate("host", (host, "classify"), [("donor", donor, "count_nonzero")], Rng(b"fuse"))
    assert m is not None and m.ops[0] == "fuse:donor"
    assert sum(op.startswith("synth_fragment") for op in m.ops) >= 2
    text = cfront.generate(m.unit)
    assert "int classify(int k, int *out, struct pt *p)" in text
    assert "count_nonzero" not in text  # the donor is inlined, not called
    assert tc.compile(text, "O2") is not None
    assert cfront.generate(host) == cfront.generate(cfront.parse(SNIPPET))  # inputs untouched


def test_mutate_is_deterministic_and_the_visible_seed_pins_the_visible_parts():
    host = cfront.parse(SNIPPET)
    donor = cfront.parse(DONOR)
    runs = [mutate("h", (host, "classify"), [("d", donor, "count_nonzero")], Rng(b"same")) for _ in range(2)]
    assert cfront.generate(runs[0].unit) == cfront.generate(runs[1].unit)
    assert runs[0].ops == runs[1].ops
    other = mutate("h", (host, "classify"), [("d", donor, "count_nonzero")], Rng(b"other"), visible=runs[0].visible)
    assert cfront.generate(other.unit) != cfront.generate(runs[0].unit)
    table = lambda m: next(cfront.generate([e]) for e in m.unit.ext if getattr(e, "name", None) == "table")
    assert table(other) == table(runs[0])


def test_data_redraw_leaves_constants_beyond_double_range_alone():
    unit = cfront.parse("static const long double big[2] = {0x1p16000L, 1.5L};")
    rewrite_data(unit, Rng(b"big"))
    text = cfront.generate(unit)
    assert "0x1p16000L" in text and "1.5L" not in text
