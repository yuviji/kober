"""Issue gates, the nearest-neighbour index, and the strip step.

A mutant becomes a task only if, at its flags tier:
  1. it compiles and defines the target symbol;
  2. it has at least MIN_INSNS instructions (and at most MAX_INSNS);
  3. its masked bytes differ from its unmutated host's bytes;
  4. its similarity m to its unmutated host is <= MAX_SIM_TO_ORIGINAL (proposal 4.3);
  5. its similarity to its nearest corpus neighbour is < NN_THRESHOLD.
Gates run on the stripped (renamed) source, which is exactly what the task's
object is compiled from, so a task always reproduces from its secret source.
"""

from __future__ import annotations

import copy
import hashlib
from collections.abc import Iterable
from dataclasses import asdict, dataclass, field

from pycparser import c_ast

from kober.taskgen import cfront
from kober.taskgen.mutate import Mutant, label_names, local_names, set_declname
from kober.taskgen.toolchain import Image, Toolchain, tier_flags

MIN_INSNS = 12
MAX_INSNS = 1000
MAX_SIM_TO_ORIGINAL = 0.6
NN_THRESHOLD = 0.6
SKETCH_K = 64

# Names a real binary would show anyway (C standard types and libc entry points); never renamed.
KEEP_NAMES = frozenset(
    """
    size_t ssize_t ptrdiff_t wchar_t wint_t wctype_t mbstate_t max_align_t intptr_t uintptr_t intmax_t uintmax_t
    int8_t int16_t int32_t int64_t uint8_t uint16_t uint32_t uint64_t
    int_least8_t int_least16_t int_least32_t int_least64_t uint_least8_t uint_least16_t uint_least32_t
    uint_least64_t int_fast8_t int_fast16_t int_fast32_t int_fast64_t uint_fast8_t uint_fast16_t uint_fast32_t
    uint_fast64_t float_t double_t off_t time_t clock_t locale_t __builtin_va_list va_list __gnuc_va_list
    memcpy memmove memset memcmp memchr memrchr strlen strnlen strcpy strncpy strcat strncat strcmp strncmp
    strchr strrchr strstr strspn strcspn strpbrk strtok strdup strndup strcoll strxfrm strerror
    malloc calloc realloc free abort exit atexit getenv qsort bsearch abs labs llabs div ldiv
    strtol strtoul strtoll strtoull strtod strtof strtold atoi atol atoll
    isalnum isalpha isblank iscntrl isdigit isgraph islower isprint ispunct isspace isupper isxdigit
    tolower toupper towlower towupper iswalpha iswspace iswdigit iswalnum iswupper iswlower
    wcslen wcscmp wcsncmp wcschr wcsrchr wcscpy wcsncpy wmemcpy wmemmove wmemset wmemcmp wmemchr
    mbrtowc wcrtomb mbsrtowcs wcsrtombs btowc wctob mbtowc wctomb
    sin cos tan asin acos atan atan2 sinh cosh tanh asinh acosh atanh exp exp2 expm1 log log2 log10 log1p
    pow sqrt cbrt hypot fabs floor ceil round trunc rint nearbyint lrint llrint lround llround fmod remainder
    remquo copysign nan frexp ldexp scalbn scalbln modf ilogb logb fmax fmin fdim fma erf erfc lgamma tgamma
    sinf cosf tanf expf logf powf sqrtf fabsf floorf ceilf roundf truncf fmodf scalbnf ldexpf frexpf
    sinl cosl tanl expl logl powl sqrtl fabsl floorl ceill roundl truncl fmodl scalbnl ldexpl frexpl
    """.split()
)


# --------------------------------------------------------------------------- nearest neighbours


def _shingles(insns: tuple[str, ...], n: int = 3) -> set[int]:
    if len(insns) < n:
        grams = [insns]
    else:
        grams = [insns[i : i + n] for i in range(len(insns) - n + 1)]
    return {int.from_bytes(hashlib.blake2b("\x1f".join(g).encode(), digest_size=8).digest(), "big") for g in grams}


def sketch(insns: tuple[str, ...]) -> frozenset[int]:
    """Bottom-k MinHash sketch over instruction 3-grams."""
    return frozenset(sorted(_shingles(insns))[:SKETCH_K])


def sketch_jaccard(a: frozenset[int], b: frozenset[int]) -> float:
    union = sorted(a | b)[:SKETCH_K]
    if not union:
        return 0.0
    return sum(1 for x in union if x in a and x in b) / len(union)


class NearestNeighbours:
    """Nearest-corpus similarity for the issue gate.

    Edit similarity obeys m <= min(len)/max(len), so corpus functions whose length ratio is
    below the threshold can never reach it and are skipped exactly. Every remaining function
    gets the exact score, so the gate decision equals an exhaustive search. For a slow
    similarity backend, `shortlist=k` instead scores only the k survivors with the highest
    MinHash (bottom-k sketch over instruction 3-grams) estimate, plus the `must` ids.
    """

    def __init__(self, images: dict[str, Image], toolchain: Toolchain):
        self.images = images
        self.toolchain = toolchain
        self._sketches: dict[str, frozenset[int]] | None = None

    def query(self, img: Image, must: Iterable[str] = (), threshold: float = NN_THRESHOLD,
              shortlist: int | None = None) -> tuple[str | None, float]:
        n = img.n_insns
        cands = [k for k, other in self.images.items()
                 if min(n, other.n_insns) / max(n, other.n_insns, 1) >= threshold]
        if shortlist is not None and len(cands) > shortlist:
            if self._sketches is None:
                self._sketches = {k: sketch(v.insns) for k, v in self.images.items()}
            q = sketch(img.insns)
            cands = sorted(cands, key=lambda k: (-sketch_jaccard(q, self._sketches[k]), k))[:shortlist]
        return self._best(img, {*cands, *(k for k in must if k in self.images)})

    def exhaustive(self, img: Image) -> tuple[str | None, float]:
        return self._best(img, self.images)

    def _best(self, img: Image, ids: Iterable[str]) -> tuple[str | None, float]:
        best: tuple[str | None, float] = (None, 0.0)
        for k in sorted(ids):
            s = self.toolchain.similarity(img, self.images[k])
            if s > best[1]:
                best = (k, s)
        return best


# --------------------------------------------------------------------------- strip


@dataclass
class Stripped:
    symbol: str
    header: str
    body: str
    helpers: list[str]


def strip(mutant: Mutant, task_hash: str) -> Stripped:
    """Rename everything a miner could search for, then split into context header and secret body."""
    ast = copy.deepcopy(mutant.unit)
    for fd in (e for e in ast.ext if isinstance(e, c_ast.FuncDef)):
        locs = sorted(local_names(fd))
        labs = sorted(label_names(fd.body))
        cfront.rename(fd, ids={n: f"v{i}" for i, n in enumerate(locs)},
                      labels={n: f"L{i}" for i, n in enumerate(labs)})

    symbol = f"fn_{task_hash}"
    ids: dict[str, str] = {}
    tags: dict[str, str] = {}
    counters = {"fn": 0, "d": 0, "t": 0, "e": 0, "s": 0}

    def fresh(kind: str) -> str:
        counters[kind] += 1
        prefix = {"fn": f"fn_{task_hash}_", "d": f"d_{task_hash}_", "t": "t", "e": "E", "s": "s"}[kind]
        return f"{prefix}{counters[kind]}"

    defined_funcs = {e.decl.name for e in ast.ext if isinstance(e, c_ast.FuncDef)}
    for item in ast.ext:
        is_func = isinstance(item, c_ast.FuncDef) or (
            isinstance(item, c_ast.Decl) and isinstance(item.type, c_ast.FuncDecl))
        for name in sorted(cfront.defines(item)):
            if name in ids or name.startswith("__builtin") or (name in KEEP_NAMES and name not in defined_funcs):
                continue
            if " " in name:
                tag = name.split(" ", 1)[1]
                if tag not in tags:
                    tags[tag] = fresh("s")
            elif name == mutant.symbol:
                ids[name] = symbol
            elif is_func:
                ids[name] = fresh("fn")
            elif getattr(item, "name", None) != name:
                ids[name] = fresh("e")  # enumeration constant
            elif isinstance(item, c_ast.Typedef):
                ids[name] = fresh("t")
            else:
                ids[name] = fresh("d")
    fields: dict[str, str] = {}
    for n in cfront.walk(ast):
        if isinstance(n, (c_ast.Struct, c_ast.Union)) and n.decls:
            for d in n.decls:
                if d.name and d.name not in fields:
                    fields[d.name] = f"f{len(fields)}"
    cfront.rename(ast, ids=ids, tags=tags, fields=fields)

    # The header keeps the original order with each definition replaced by its prototype,
    # so items that refer to a function (tables of function pointers) still see it declared.
    header_items: list[c_ast.Node] = []
    funcs: list[c_ast.FuncDef] = []
    for e in ast.ext:
        if isinstance(e, c_ast.FuncDef):
            funcs.append(e)
            header_items.append(cfront.prototype_of(e))
        else:
            header_items.append(e)
    for n in cfront.walk(c_ast.FileAST(header_items)):
        if isinstance(n, c_ast.FuncDecl) and n.args is not None:
            for p in n.args.params:  # parameter names in declarations would only leak the original source
                if isinstance(p, c_ast.Decl):
                    p.name = None
                    set_declname(p.type, None)
    header = cfront.generate(header_items)
    body = cfront.generate(funcs)
    helpers = [fd.decl.name for fd in funcs if fd.decl.name != symbol]
    return Stripped(symbol, header, body, helpers)


# --------------------------------------------------------------------------- gates and tasks


@dataclass
class Task:
    """A Proving Ground task. Only `public()` is ever sent to a miner."""

    task_id: str
    symbol: str
    tier: str
    flags: list[str]
    object: bytes
    context_header: str
    n_insns: int
    helpers: list[str]
    secret: dict = field(repr=False)

    def public(self) -> dict:
        d = asdict(self)
        d.pop("secret")
        d["object"] = self.object.hex()
        return d


class Rejected(Exception):
    def __init__(self, reason: str, detail: str = ""):
        super().__init__(reason)
        self.reason = reason
        self.detail = detail


def issue(mutant: Mutant, tier: str, task_hash: str, toolchain: Toolchain, host_image: Image,
          nn: NearestNeighbours) -> Task:
    """Strip and gate a mutant at one tier. Raises Rejected with the failing gate's name."""
    s = strip(mutant, task_hash)
    obj = toolchain.compile(s.body, tier, context_header=s.header)
    if obj is None:
        raise Rejected("compile")
    img = toolchain.image(obj, s.symbol)
    if img is None:
        raise Rejected("no_symbol")
    if img.n_insns < MIN_INSNS:
        raise Rejected("too_short", str(img.n_insns))
    if img.n_insns > MAX_INSNS:
        raise Rejected("too_long", str(img.n_insns))
    if img.code == host_image.code:
        raise Rejected("bytes_equal")
    sim_host = toolchain.similarity(img, host_image)
    if sim_host > MAX_SIM_TO_ORIGINAL:
        raise Rejected("close_to_original", f"{sim_host:.3f}")
    nn_id, nn_sim = nn.query(img, must=[mutant.host, *mutant.donors])
    if nn_sim >= NN_THRESHOLD:
        raise Rejected("close_to_corpus", f"{nn_id} {nn_sim:.3f}")
    task_id = hashlib.sha256(
        b"\0".join([s.symbol.encode(), tier.encode(), s.header.encode(), obj])
    ).hexdigest()[:24]
    return Task(
        task_id=task_id,
        symbol=s.symbol,
        tier=tier,
        flags=tier_flags(tier),
        object=obj,
        context_header=s.header,
        n_insns=img.n_insns,
        helpers=s.helpers,
        secret={
            "source": s.body,
            "host": mutant.host,
            "donors": mutant.donors,
            "ops": mutant.ops,
            "sim_to_host": round(sim_host, 4),
            "nn_id": nn_id,
            "nn_sim": round(nn_sim, 4),
        },
    )
