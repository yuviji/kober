"""Synthesised fragments: entanglement with the host, UB-freedom, transformed constants, the fragment-oracle gate."""

import copy
import re

import pytest

from kober.checker.flags import SOURCE_NAME
from kober.checker.sandbox import run_gcc
from kober.taskgen import cfront
from kober.taskgen.attacks.harvest import harvest, immediates, ranked_values
from kober.taskgen.core import Rng, int_const
from kober.taskgen.mutate import Mutant, find_funcdef
from kober.taskgen.resample import LIMIT, ResampleGate
from kober.taskgen.synth import _Writer, pointer_hazards, safe_sinks, synth_fragment
from kober.taskgen.toolchain import Toolchain, compile_flags

tc = Toolchain()

HOST = """
struct ctx { unsigned int a; unsigned long b; unsigned char tag[4]; };
unsigned long host(struct ctx *c, const unsigned char *buf, unsigned int n)
{
  unsigned long sum = n;
  unsigned int mix = c->a ^ 7u;
  for (unsigned int i = 0; i < n; i++) {
    sum += buf[i] * mix;
    if (buf[i] & 1) mix += 3u;
  }
  if (mix > 100u) sum ^= c->b;
  return sum + mix;
}
"""


def prepared(src: str = HOST, name: str = "host"):
    ast = cfront.parse(src)
    ctx = {"typedefs": cfront.typedef_map(ast), "unit": ast, "symbol": name}
    return ast, find_funcdef(ast, name), ctx


def sinks_of(src: str, name: str = "f") -> set[str]:
    ast, fd, ctx = prepared(src, name)
    return safe_sinks(fd, ctx["typedefs"], set(), {})


# --------------------------------------------------------------------------- host sinks


def test_sinks_are_only_names_whose_every_later_use_is_harmless():
    assert sinks_of(HOST, "host") == {"sum"}  # mix indexes nothing but multiplies a byte load; n bounds a loop


@pytest.mark.parametrize("body, expect", [
    ("unsigned long x = a; return x ^ b;", {"x"}),
    ("unsigned long x = a; return buf[x];", set()),  # an index
    ("unsigned long x = a; while (x < b) b--; return b;", set()),  # a loop condition
    ("unsigned long x = a; return b >> x;", set()),  # a shift count
    ("unsigned long x = a; return b / x;", set()),  # a divisor
    ("unsigned long x = a; return x / b;", {"x"}),
    ("unsigned long x = a; return (unsigned long)&x;", set()),  # an address
    ("unsigned long x = a; unsigned long y = x + 1; return y;", {"x", "y"}),
    ("unsigned long x = a; long y = x + 1; return y;", set()),  # a signed destination
    ("unsigned long x = a; return foo(x);", set()),  # a call argument
    ("unsigned x = a; return x + sl;", set()),  # unsigned 32-bit meets signed 64-bit
    ("unsigned x = a; return x + 3;", {"x"}),
    ("unsigned x = a; return x > 4 ? b : a;", {"x"}),
    ("unsigned long x = a; x <<= b; return x;", {"x"}),
    ("unsigned long x = a; b <<= x; return b;", set()),
    ("unsigned long x = a; return buf[x++];", set()),
    ("unsigned long y = 0; unsigned long x = a; return buf[(y = x)];", {"y"}),  # an assignment's value is a use: x is not a sink, y (never read) is
    ("unsigned long y = 0; unsigned long z = 0; unsigned long x = a; z = (y = x); return z + b;", {"x", "y", "z"}),
    ("unsigned long y = 0; unsigned long x = a; return foo(y = x);", {"y"}),
    ("unsigned long x = a; return buf[x ? 1 : 2];", set()),  # a ternary's value is derived from its condition
    # a local that decides whether a loop runs again is not a sink
    ("unsigned long x = a; for (;;) { b = b * 3; x -= 1; if (x == 0) break; } return b;", set()),
    ("unsigned long x = a; again: b++; x--; if (x) goto again; return b;", set()),
    ("unsigned long x = a; while (b < 9) { b++; if (x == 3) continue; b += 2; } return b;", set()),
    ("unsigned long x = a; for (unsigned long i = 0; i < b; i++) { if (x == 3) return i; } return b;", set()),
    # any condition inside a loop is out, even one that only assigns
    ("unsigned long x = a; for (unsigned long i = 0; i < b; i++) { if (x == 3) b += 0; } return b;", set()),
    ("unsigned long x = a; unsigned long k = 0; while (k < b) { if (x) k++; } return k;", set()),  # gates progress
    ("unsigned long x = a; for (unsigned long i = 0; i < b; i++) { if (x > i) i--; } return b;", set()),
    ("unsigned long x = a; unsigned long k = 0; while (k < b) { k += x ? 1 : 2; } return k;", set()),  # ternary in a loop
    ("unsigned long x = a; if (x > 3) b++; return b;", {"x"}),
    ("unsigned long x = a; unsigned long k = 0; while (k < b) { unsigned long t = x && k++; b += t; } return b;", set()),
    ("unsigned long x = a; unsigned long k = 0; while (k < b) { unsigned long t = x || k++; b += t; } return b;", set()),
    ("unsigned long x = a; unsigned long t = x && b; return t;", {"t", "x"}),  # outside a loop the value only flows on  # outside a loop it only steers a value
])
def test_sink_analysis_cases(body, expect):
    src = ("unsigned long foo(unsigned long);\n"
           f"unsigned long f(unsigned long a, unsigned long b, unsigned char *buf, long sl) {{ {body} }}")
    assert sinks_of(src) - {"a", "b"} == expect, src


def test_a_sink_survives_a_loop_whose_bound_is_another_name():
    src = ("unsigned long f(unsigned n) { unsigned long acc = 1; for (unsigned i = 0; i < n; i++) acc = acc * 3 + i;"
           " return acc; }")
    assert sinks_of(src) == {"acc"}  # i feeds only acc and n only the loop bound: acc qualifies, i and n do not


# --------------------------------------------------------------------------- entanglement


def fragments(n_seeds: int, rounds: int = 1):
    out = []
    for i in range(n_seeds):
        ast, fd, ctx = prepared()
        for r in range(rounds):
            assert synth_fragment(fd, Rng(f"frag-{i}-{r}".encode()), ctx)
        out.append((ast, fd, ctx))
    return out


def host_order(fd, ctx):
    """Pre-order of the function: ('seg', node) for each fragment segment, ('host', node) for host nodes."""
    skip = ctx["synth_nodes"]
    out = []
    stack = [fd.body]
    while stack:
        n = stack.pop()
        if id(n) in skip:
            out.append(("seg", n))
            continue
        out.append(("host", n))
        stack.extend(child for _, child in reversed(n.children()))
    return out


def test_fragments_read_host_state_and_interleave_with_host_statements():
    runs = fragments(30)
    logs = [ctx["synth_log"][0] for _, _, ctx in runs]
    assert sum(bool(l["host_reads"]) for l in logs) >= 24, "fragments read parameters or host locals"
    assert any({"mix", "sum", "i"} & set(l["host_reads"]) for l in logs), "a host local, not only a parameter"
    assert any(l["field_reads"] for l in logs), "fragments read fields through the host's own struct pointer"
    assert any(l["sink_writes"] == ["sum"] for l in logs), "a fragment writes a host local"
    assert any(l["steered_ifs"] for l in logs), "the finished value steers a later host condition"
    interleaved = 0
    for ast, fd, ctx in runs:
        kinds = [k for k, n in host_order(fd, ctx) if k == "seg" or isinstance(n, cfront.c_ast.Assignment)
                 or isinstance(n, cfront.c_ast.If)]
        segs = [i for i, k in enumerate(kinds) if k == "seg"]
        if len(segs) >= 2 and any(k == "host" for k in kinds[segs[0] : segs[-1]]):
            interleaved += 1  # host statements run between the first and the last segment
    assert interleaved >= 8, interleaved


def test_a_written_host_local_is_read_by_later_host_code():
    found = 0
    for ast, fd, ctx in fragments(60):
        if "sum" not in ctx["synth_log"][0]["sink_writes"]:
            continue
        order = host_order(fd, ctx)
        writes = [i for i, (k, n) in enumerate(order) if k == "seg" and any(
            isinstance(x, cfront.c_ast.Assignment) and isinstance(x.lvalue, cfront.c_ast.ID) and x.lvalue.name == "sum"
            for x in cfront.walk(n))]
        reads = [i for i, (k, n) in enumerate(order) if k == "host" and isinstance(n, cfront.c_ast.ID) and n.name == "sum"]
        assert writes and any(r > writes[0] for r in reads)
        found += 1
    assert found >= 3


def test_fragments_compile_at_every_tier_and_leave_the_fragment_in_the_object():
    base = {t: tc.image(tc.compile(HOST, t), "host").n_insns for t in ("O0", "O1", "O2", "Os")}
    for i, (ast, fd, ctx) in enumerate(fragments(6, rounds=2)):
        text = cfront.generate(ast)
        for tier, n in base.items():
            obj = tc.compile(text, tier)
            assert obj is not None, (tier, text)
            assert tc.image(obj, "host").n_insns > n + 10, (tier, i)


def test_fragment_text_is_determined_by_the_seed_alone():
    a, b = fragments(3), fragments(3)
    assert [cfront.generate(x[0]) for x in a] == [cfront.generate(x[0]) for x in b]


# --------------------------------------------------------------------------- undefined behaviour

UB_WARNINGS = re.compile(r"null pointer dereference|shift count|division by zero|integer overflow|overflow in|negative|uninitiali[sz]ed|"
                         r"array subscript|out of bounds")


def test_fragments_provoke_no_undefined_behaviour_warnings():
    flags = [*compile_flags("O2"), "-Wall", "-Wextra", "-Wshift-count-overflow", "-Wshift-count-negative",
             "-Wdiv-by-zero", "-Waggressive-loop-optimizations", "-Wnull-dereference", "-Warray-bounds", "-Wstrict-overflow=2",
             "-Wmaybe-uninitialized", "-o", "out.o"]
    base = run_gcc([*flags, SOURCE_NAME], {SOURCE_NAME: HOST}, ["out.o"])
    assert not UB_WARNINGS.search(base.stderr), base.stderr[:400]
    for ast, fd, ctx in fragments(25, rounds=2):
        run = run_gcc([*flags, SOURCE_NAME], {SOURCE_NAME: cfront.generate(ast)}, ["out.o"])
        assert run.returncode == 0, run.stderr[:800]
        hits = [l for l in run.stderr.splitlines() if UB_WARNINGS.search(l) and "unused" not in l]
        assert not hits, hits[:3]


def test_every_operation_is_defined_for_every_input():
    # The writer only emits: unsigned arithmetic, in-range constant shifts, non-zero constant divisors and moduli,
    # signed casts feeding comparisons, >> and division by a positive constant, counted loops.
    ast, fd, ctx = prepared()
    for seed in range(40):
        w = _Writer(Rng(f"w{seed}".encode()), {"t"}, ("unsigned int", 32, "u", "int"), "t", ["e"])
        w.leaves = [("((unsigned int)n)", 1)]
        text = " ".join(w.step(["sum"]) for _ in range(40)) + w.expr(3)
        for m in re.finditer(r"(<<|>>) (\d+)", text):
            assert 1 <= int(m.group(2)) <= 31, m.group(0)
        for m in re.finditer(r"[/%] (\d+)", text):
            assert int(m.group(1)) > 0, m.group(0)


# --------------------------------------------------------------------------- constants the compiler transforms


def imms_of_function(src: str, name: str = "f", tier: str = "O2") -> list[int]:
    img = tc.image(tc.compile(src, tier), name)
    return immediates(img.fn.code)


def test_division_constants_do_not_appear_as_immediates():
    hidden = 0
    for seed in range(20):
        w = _Writer(Rng(f"div{seed}".encode()), {"t"}, ("unsigned int", 32, "u", "int"), "t", [])
        c = w.div_const()
        v = int(c.rstrip("ul"))
        hidden += v not in imms_of_function(f"unsigned int f(unsigned int t) {{ return t / {c}; }}")
    assert hidden >= 18, hidden  # a magic multiplier stands in for the divisor (a modulo multiplies back by it)


def test_lea_multipliers_become_shift_and_add_chains():
    hidden = 0
    for seed in range(20):
        w = _Writer(Rng(f"lea{seed}".encode()), {"t"}, ("unsigned long", 64, "ul", "long"), "t", [])
        c = w.lea_const()
        v = int(c.rstrip("ul"))
        src = f"unsigned long f(unsigned long t) {{ return t * {c}; }}"
        hidden += v not in imms_of_function(src)
    assert hidden >= 14, hidden


# --------------------------------------------------------------------------- the fragment-oracle gate


class FakeEvaluate:
    """Scores a job from its fragment seed: the oracle search sees `oracle`, the plain search `plain`."""

    def __init__(self, plain, oracle):
        self.plain, self.oracle = plain, oracle
        self.calls = []

    def __call__(self, jobs):
        self.calls.append(jobs[0][-1])
        return [self.oracle if j[-1] is not None else self.plain for j in jobs]


def run_gate(plain, oracle, **kw):
    ev = FakeEvaluate(plain, oracle)
    gate = ResampleGate(draws=16, starts=1, rounds=1, batch=2, evaluate=ev, **kw)
    ast, fd, ctx = prepared()
    mutant = Mutant(ast, "host", "h", [], [], b"vis", b"frag")
    verdict, stats = gate.run(mutant, "O2", "abc", tc.image(tc.compile(HOST, "O2"), "host"))
    return verdict, stats, ev


def test_the_oracle_search_rejects_a_task_whose_fragments_are_liftable():
    far = (False, 0.1, 0.3, 0.6)
    verdict, stats, ev = run_gate(plain=far, oracle=(False, 0.7, 0.5, 0.5))
    assert verdict == "fragoracle_m" and ev.calls[0] == b"frag"  # the oracle runs first and stops the attempt
    assert stats["fragment_oracle"]["best_m"] == 0.7
    assert run_gate(far, (False, 0.3, 0.85, 0.5))[0] == "fragoracle_mnemonic"
    assert run_gate(far, (False, 0.3, 0.5, 0.2))[0] == "fragoracle_aligned"
    assert run_gate(far, (True, 1.0, 1.0, 0.0))[0] == "fragoracle_exact"
    assert run_gate(far, LIMIT)[0] == "fragoracle_incomplete"


def test_a_task_both_searches_leave_alone_is_issued_and_pays_for_both_searches():
    far = (False, 0.1, 0.3, 0.6)
    verdict, stats, ev = run_gate(far, far)
    assert verdict is None
    assert stats["evaluations"] == 2 * stats["fragment_oracle"]["evaluations"] > 0
    assert {c for c in ev.calls} == {b"frag", None}
    assert run_gate((False, 0.65, 0.3, 0.6), far)[0] == "resample_m"  # the plain search still gates


def test_the_oracle_can_be_switched_off_to_measure_its_cost():
    far = (False, 0.1, 0.3, 0.6)
    ev = FakeEvaluate(far, (False, 0.9, 0.9, 0.0))
    gate = ResampleGate(draws=16, starts=1, rounds=1, batch=2, evaluate=ev, fragment_oracle=False)
    ast, fd, ctx = prepared()
    verdict, stats = gate.run(Mutant(ast, "host", "h", [], [], b"vis", b"frag"), "O2", "abc",
                              tc.image(tc.compile(HOST, "O2"), "host"))
    assert verdict is None and set(ev.calls) == {None} and "fragment_oracle" not in stats


# --------------------------------------------------------------------------- the immediate-harvest solver


def test_immediates_read_operands_and_displacements_and_skip_branch_targets():
    src = "long f(long *p, long x) { if (x > 77777) return p[5] + 0x123456789; return x ^ 0x7e1; }"
    got = set(imms_of_function(src))
    assert {77777, 0x123456789, 0x7e1, 40} <= got  # p[5] is displacement 40


def test_ranked_values_put_missing_immediates_first_and_include_perturbations():
    from collections import Counter

    vals = ranked_values([0x100, 0x200, -5], Counter({0x100: 1}), old=9)
    assert vals[:2] == [0x200, 0x200] or vals[0] == 0x200
    assert 5 in vals and 0x201 in vals and 8 in vals and 9 not in vals


def test_harvest_recovers_the_constants_of_a_known_shape():
    target_src = "unsigned f(unsigned x, unsigned y) { return (x * 0x1234567u + 0xabcdu) ^ (y + 0x77e1u); }"
    guess_src = "unsigned f(unsigned x, unsigned y) { return (x * 0x1234566u + 0xabceu) ^ (y + 0x77e5u); }"
    target = tc.image(tc.compile(target_src, "O2"), "f")
    unit = cfront.parse(guess_src)

    def sites(m):
        return [n for n in cfront.walk(find_funcdef(m, "f").body) if isinstance(n, cfront.c_ast.Constant)
                and int_const(n) is not None]

    def with_value(m, k, v):
        c = copy.deepcopy(m)
        sites(c)[k].value = hex(v) + "u"
        return c

    def evaluate(m):
        obj = tc.compile(cfront.generate(m), "O2")
        img = tc.image(obj, "f") if obj else None
        if img is None:
            return None
        from kober.taskgen.toolchain import mnemonic_similarity, similarity

        return img.same_as(target), similarity(img, target), mnemonic_similarity(img, target), img

    start = evaluate(unit)
    assert not start[0]
    cur, r, res = harvest(unit, start, target.fn, 60, lambda m: len(sites(m)), with_value,
                          lambda m, k: int_const(sites(m)[k]), evaluate)
    assert r[0], res
    assert res.sites_tried <= res.sites_total


# --------------------------------------------------------------------------- null-checked pointers

NULL_HOSTS = {
    "if-null-return": """
struct s { unsigned int a; unsigned int b; };
unsigned int f(struct s *p, unsigned int n)
{
  unsigned int r = n;
  if (p == 0) {
    r = r + 1u;
    return r;
  }
  r = r ^ p->a;
  return r;
}
""",
    "not-p": """
struct s { unsigned int a; unsigned int b; };
unsigned int f(struct s *p, unsigned int n)
{
  unsigned int r = n * 3u;
  if (!p) {
    r = r + 7u;
    r = r ^ (r >> 3);
    return r;
  }
  return r + p->b;
}
""",
    "inlined-helper": """
struct s { unsigned int a; unsigned int b; };
static int ok(const struct s *q) { return q != 0; }
unsigned int f(struct s *p, unsigned int n)
{
  unsigned int r = n;
  if (!ok(p)) {
    r = r + 1u;
    return r;
  }
  r = r ^ p->a;
  return r;
}
""",
    "walk": """
struct node { struct node *next; unsigned int v; };
unsigned int f(struct node *p, unsigned int n)
{
  unsigned int r = n;
  while (p) {
    r = r * 5u + p->v;
    p = p->next;
  }
  return r ^ 9u;
}
""",
}


def test_pointers_the_host_tests_or_writes_are_never_dereferenced():
    for label, src in NULL_HOSTS.items():
        for i in range(12):
            ast, fd, ctx = prepared(src, "f")
            assert synth_fragment(fd, Rng(f"null-{label}-{i}".encode()), ctx), (label, i)
            log = ctx["synth_log"][0]
            assert not log["field_reads"], (label, i, log)
            segs = "".join(cfront.generate([n]) for k, n in host_order(fd, ctx) if k == "seg")
            assert "p->" not in segs and "const unsigned char *) p" not in segs, (label, i)


def test_no_fragmented_null_guard_host_compiles_to_a_trap():
    for label, src in NULL_HOSTS.items():
        for i in range(25):
            ast, fd, ctx = prepared(src, "f")
            assert synth_fragment(fd, Rng(f"null-{label}-{i}".encode()), ctx)
            obj = tc.compile(cfront.generate(ast), "O2", "")
            assert obj is not None, (label, i)
            img = tc.image(obj, "f")
            assert img is not None and "ud2" not in img.mnemonics, (label, i)


def test_an_untested_pointer_is_still_dereferenced():
    ast, fd, ctx = prepared()
    assert not pointer_hazards(fd, set()) & {"c", "buf"}  # (n is an integer in a loop condition; only pointers matter)
    assert any(l["field_reads"] for _, _, c in fragments(30) for l in c["synth_log"])
    _, fd2, _ = prepared(NULL_HOSTS["walk"], "f")
    assert pointer_hazards(fd2, set()) == {"p"}
    _, fd3, _ = prepared(NULL_HOSTS["inlined-helper"], "f")
    assert pointer_hazards(fd3, set()) == {"p"}  # passed to a call
