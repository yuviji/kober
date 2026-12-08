"""The committed demo sample (corpus/sample-tasks) must verify with the checker and regenerate byte for byte."""

import json
import os
import re
import subprocess
import sys
from pathlib import Path

import pytest
from pycparser import c_ast

from kober.checker import TOOLCHAIN_ID, check, compile_flags
from kober.checker.toolchain import SEASON_TOOLCHAIN_ID
from kober.taskgen import cfront
from kober.taskgen.strip import KEEP_NAMES

ROOT = Path(__file__).resolve().parents[2]
SAMPLES = ROOT / "corpus" / "sample-tasks"
INDEX = json.loads((SAMPLES / "index.json").read_text())


@pytest.mark.parametrize("entry", INDEX["tasks"], ids=lambda e: e["task_id"])
def test_sample_verifies_with_the_checker(entry):
    d = SAMPLES / entry["task_id"]
    task = json.loads((d / "task.json").read_text())
    obj = (d / "target.o").read_bytes()
    header = (d / "context.h").read_text()
    source = (d / "secret.c").read_text()
    assert task["flags"] == compile_flags(task["tier"])
    verdict = check(obj, task["symbol"], source, task["tier"], header)
    assert verdict.exact and verdict.reject_reason is None
    # The committed samples come from the Season toolchain; another host verifies them under its own id.
    assert task["toolchain_id"] == SEASON_TOOLCHAIN_ID
    if TOOLCHAIN_ID == SEASON_TOOLCHAIN_ID:
        assert verdict.checker_version == task["checker_version"]
    assert re.fullmatch(r"fn_[0-9a-f]{10}", task["symbol"])
    for uid in [entry["host"], *entry["donors"]]:
        fn = uid.rsplit("/", 1)[1]
        if fn not in KEEP_NAMES:
            assert not re.search(rf"\b{re.escape(fn)}\b", header + source)
    decls = [n for n in cfront.walk(cfront.parse(header)) if isinstance(n, c_ast.Decl)]
    assert not any(d.init is not None for d in decls)  # types and declarations only, never initial values


C_KEYWORDS = frozenset(
    """auto break case char const continue default do double else enum extern float for goto if inline int long
    register restrict return short signed sizeof static struct switch typedef union unsigned void volatile while
    _Bool _Complex __restrict __inline __inline__ __volatile__ __signed__ __attribute__ __extension__ __asm__ asm
    __int128 __typeof__ typeof _Alignas _Alignof _Atomic _Noreturn _Static_assert _Thread_local""".split())
STRIPPED_NAME = re.compile(r"fn_[0-9a-f]{10}(_\d+)?|d_[0-9a-f]{10}_\d+|t\d+|s\d+|f\d+|E\d+|v\d+|L\d+")


def unstripped_identifiers(header: str) -> set[str]:
    """Identifiers in a context header that are neither C keywords, standard names nor stripped names."""
    words = set(re.findall(r"[A-Za-z_]\w*", header))
    return {w for w in words if w not in C_KEYWORDS and w not in KEEP_NAMES and not STRIPPED_NAME.fullmatch(w)}


@pytest.mark.parametrize("entry", INDEX["tasks"], ids=lambda e: e["task_id"])
def test_every_identifier_in_a_shipped_header_is_stripped_or_standard(entry):
    assert not unstripped_identifiers((SAMPLES / entry["task_id"] / "context.h").read_text())


REGEN = """
import sys
from pathlib import Path
from kober.taskgen.measure import emit_task, hotkey, run_hotkey, write_index
from kober.taskgen.pipeline import Generator
out = Path(sys.argv[1])
gen = Generator(workers=4)
tasks = [t for h in range({hotkeys}) for t in run_hotkey(gen, h, {tempo})[0]]
gen.close()
for t in tasks:
    emit_task(t, out)
write_index(tasks, out, [hotkey(h) for h in range({hotkeys})], {tempo})
"""


# While this file exists the committed samples predate fragment hardening, so the current generator cannot reproduce
# them. The comparison with the committed samples is a strict xfail (it must fail now: a match means the marker is
# stale) and becomes a normal, enforced test the moment the box run regenerates the samples and deletes the marker.
# The two hash seeds agreeing with each other is always enforced.
PRE_HARDENING = ROOT / "corpus" / "PRE_HARDENING_SAMPLES"


@pytest.fixture(scope="module")
def regenerated(tmp_path_factory):
    """Every sample rebuilt in two fresh processes with different PYTHONHASHSEED values."""
    code = REGEN.format(hotkeys=len(INDEX["hotkeys"]), tempo=INDEX["tempo"])
    base = tmp_path_factory.mktemp("regen")
    outs, procs = [], []
    for seed in ("0", "12345"):
        out = base / f"hashseed-{seed}"
        env = {**os.environ, "PYTHONHASHSEED": seed}
        procs.append(subprocess.Popen([sys.executable, "-c", code, str(out)], cwd=ROOT, env=env,
                                      stdout=subprocess.DEVNULL, stderr=subprocess.PIPE))
        outs.append(out)
    for p in procs:
        _, err = p.communicate(timeout=7200)
        assert p.returncode == 0, err.decode()[-2000:]
    return outs


@pytest.mark.slow
def test_regeneration_is_identical_under_different_hash_seeds(regenerated):
    a, b = regenerated
    names = sorted(p.name for p in a.iterdir())
    assert sorted(p.name for p in b.iterdir()) == names
    for name in names:
        if (a / name).is_dir():
            assert_same_task(a / name, b / name)
    assert (a / "index.json").read_bytes() == (b / "index.json").read_bytes()


@pytest.mark.xfail(PRE_HARDENING.exists(), strict=True,
                   reason="samples predate fragment hardening; scripts/box/fraghard-measure.sh regenerates them")
@pytest.mark.slow
def test_regeneration_reproduces_the_committed_samples(regenerated):
    """Every sample file, secret.c included, rebuilds byte for byte."""
    for out in regenerated:
        names = sorted(p.name for p in SAMPLES.iterdir())
        assert sorted(p.name for p in out.iterdir()) == names
        for entry in INDEX["tasks"]:
            assert_same_task(SAMPLES / entry["task_id"], out / entry["task_id"])
        assert (out / "index.json").read_bytes() == (SAMPLES / "index.json").read_bytes()


# A task records the toolchain that built it; every other byte must match on any host.
TOOLCHAIN_FIELDS = ("toolchain_id", "checker_version")


def assert_same_task(a: Path, b: Path) -> None:
    files = sorted(p.name for p in a.iterdir())
    assert sorted(p.name for p in b.iterdir()) == files, a.name
    for name in files:
        x, y = (a / name).read_bytes(), (b / name).read_bytes()
        if name == "task.json" and TOOLCHAIN_ID != SEASON_TOOLCHAIN_ID:
            x, y = (json.dumps({k: v for k, v in json.loads(t).items() if k not in TOOLCHAIN_FIELDS}) for t in (x, y))
        assert x == y, (a.name, name)


def test_the_notices_bundle_is_current_and_every_sample_points_at_it():
    from kober.taskgen.notices import BUNDLE, bundle, bundle_sha256

    assert BUNDLE.read_text() == bundle()
    for entry in INDEX["tasks"]:
        task = json.loads((SAMPLES / entry["task_id"] / "task.json").read_text())
        assert task["notices"] == f"corpus/NOTICES.txt sha256:{bundle_sha256()}"


def test_fragment_seed_reproduces_a_samples_fragments_under_other_randomness():
    from kober.taskgen.core import Rng
    from kober.taskgen.corpus import Corpus
    from kober.taskgen.mutate import find_funcdef, int_const, mutate
    from kober.taskgen.pipeline import fragment_seed, mutant_for

    corpus = Corpus()
    entry = INDEX["tasks"][0]
    sec = json.loads((SAMPLES / entry["task_id"] / "secret.json").read_text())
    host, donors = corpus.by_id[sec["host"]], [corpus.by_id[d] for d in sec["donors"]]
    own = mutant_for(sec, host, donors)
    same = mutate(host.id, (host.ast, host.function), [(d.id, d.ast, d.function) for d in donors],
                  Rng(b"another attempt"), fragment_seed=fragment_seed(sec))
    plain = mutate(host.id, (host.ast, host.function), [(d.id, d.ast, d.function) for d in donors],
                   Rng(b"another attempt"))
    assert own.ops.count("synth_fragment") > 0 and same is not None and plain is not None

    def big_constants(m):
        return {n.value for n in cfront.walk(find_funcdef(m.unit, m.symbol).body)
                if isinstance(n, c_ast.Constant) and int_const(n) is not None and int_const(n) >= 1 << 16}

    # The fragments' multipliers and masks come along; an unrelated draw has none of them.
    assert len(big_constants(own) & big_constants(same)) > len(big_constants(own) & big_constants(plain))
