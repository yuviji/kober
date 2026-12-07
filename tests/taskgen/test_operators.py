import pytest

from kober.taskgen import cfront
from kober.taskgen.mutate import CONTROL_FLOW, SMALL_EDITS, Rng, find_funcdef, mutate
from kober.taskgen.toolchain import TemporaryGcc13

SNIPPET = """
typedef unsigned int u32;
struct pt { int x; int y; };
int classify(int k, int *out, struct pt *p)
{
  int i, s = 0;
  for (i = 0; i < k; i++) { s = s + out[i] + 3; }
  while (s > 100) s -= 7;
  do { s ^= 5; } while (s & 1);
  if (k == 1) s += 10; else if (k == 2) s += 20; else if (k == 3) s += 30; else s -= 1;
  switch (s & 3) { case 0: s += p->x; break; case 1: case 2: s -= p->y; break; default: return -1; }
  if (s < 0) return 0; else s = s << 2;
  s = s * 3 + k + 9;
  s = s ^ 4;
  s = s + 2;
  return s;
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

tc = TemporaryGcc13()


@pytest.mark.parametrize("name", sorted({**CONTROL_FLOW, **SMALL_EDITS}))
def test_operator_applies_and_still_compiles(name):
    table = CONTROL_FLOW if name in CONTROL_FLOW else SMALL_EDITS
    op = table[name][0]
    ast = cfront.parse(SNIPPET)
    before = cfront.generate(ast)
    fd = find_funcdef(ast, "classify")
    assert op(fd, Rng(name.encode()), {"typedefs": cfront.typedef_map(ast)})
    after = cfront.generate(ast)
    assert after != before
    for tier in ("O0", "O2"):
        assert tc.compile(after, tier) is not None, after


def test_fusion_splices_donor_and_keeps_host_signature():
    host = cfront.parse(SNIPPET)
    donor = cfront.parse(DONOR)
    m = mutate("host", (host, "classify"), [("donor", donor, "count_nonzero")], Rng(b"fuse"))
    assert m is not None and m.ops[0] == "fuse:donor"
    text = cfront.generate(m.unit)
    assert "int classify(int k, int *out, struct pt *p)" in text
    assert "static int bump(int v)" in text
    assert "count_nonzero" not in text  # the donor is inlined, not called
    assert tc.compile(text, "O2") is not None
    assert cfront.generate(host) == cfront.generate(cfront.parse(SNIPPET))  # inputs untouched


def test_mutate_is_deterministic():
    host = cfront.parse(SNIPPET)
    donor = cfront.parse(DONOR)
    runs = [mutate("h", (host, "classify"), [("d", donor, "count_nonzero")], Rng(b"same")) for _ in range(2)]
    assert cfront.generate(runs[0].unit) == cfront.generate(runs[1].unit)
    assert runs[0].ops == runs[1].ops
