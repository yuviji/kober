"""Strip: rename everything searchable, then split a mutant into secret source and context header.

- Locals and parameters become `v0, v1, ...` and labels `L0, ...`, per function.
- The target becomes `fn_<hash>`, other functions `fn_<hash>_<k>`, file-scope
  data `d_<hash>_<k>`, typedefs `t<k>`, tags `s<k>` (every tag, including ones
  only referenced or forward-declared), enumeration constants `E<k>`, struct
  and union members `f<k>`. Each namespace is numbered densely in a
  seed-drawn order. Members are numbered by original name across all structs,
  so two members that shared an upstream name share a number. C standard types and libc entry
  points keep their names, because a real binary shows them anyway.
- Only what the target reaches survives: the closure of the target's
  references over functions, data, prototypes and types. Everything else the
  fused units carried is dropped.
- The secret source is `#include "context.h"` followed by the surviving data
  definitions (with their initial values), prototypes and function definitions.
- The context header holds only types (typedefs, struct, union and enum
  definitions) and the prototypes of the target, of the helpers that survive
  in the object, and of the external functions and data the object refers to,
  with parameter names removed. It never holds data or initial values. Its
  items come in a seed-shuffled topological order.
"""

from __future__ import annotations

import bisect
import copy
from dataclasses import dataclass, field

from pycparser import c_ast

from kober.taskgen import cfront
from kober.taskgen.core import Rng, label_names, local_names, set_declname
from kober.taskgen.toolchain import with_context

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




@dataclass
class Stripped:
    symbol: str
    source: str  # the secret source; starts with #include "context.h"
    functions: list[str]  # every function the source defines
    types: list[tuple[int, c_ast.Node]] = field(repr=False)  # (original position, header type item)
    protos: dict[str, tuple[int, c_ast.Node]] = field(repr=False)  # name -> (position, header declaration)
    header_needs_data: bool = False

    def header(self, names: set[str] = frozenset(), rng: Rng | None = None) -> str:
        """The context header: every type, plus declarations of `names`, shuffled by `rng` (None keeps order)."""
        items = list(self.types) + [self.protos[n] for n in sorted(names) if n in self.protos]
        return cfront.generate(topo_order(items, rng))


def _is_type_item(e: c_ast.Node) -> bool:
    return isinstance(e, c_ast.Typedef) or (isinstance(e, c_ast.Decl) and e.name is None)


def _defines(e: c_ast.Node) -> set[str]:
    out = cfront.defines(e)
    fwd = cfront.is_tag_forward(e)
    return out | {fwd} if fwd else out


def _no_param_names(node: c_ast.Node) -> c_ast.Node:
    for n in cfront.walk(node):
        if isinstance(n, c_ast.FuncDecl) and n.args is not None:
            for p in n.args.params:
                if isinstance(p, c_ast.Decl):
                    p.name = None
                    set_declname(p.type, None)
    return node


def topo_order(items: list[tuple[int, c_ast.Node]], rng: Rng | None) -> list[c_ast.Node]:
    """A random topological order of items: an item follows every earlier item whose names it uses."""
    items = sorted(items, key=lambda x: x[0])
    defs = [_defines(e) for _, e in items]
    refs = [cfront.references(e) for _, e in items]
    # A typedef name stands for everything its definition names (a struct member of a typedef'd
    # struct type needs that struct complete), so expand references through typedefs.
    typedef_refs = {e.name: refs[i] for i, (_, e) in enumerate(items) if isinstance(e, c_ast.Typedef)}
    for r in refs:
        todo = [x for x in r if x in typedef_refs]
        while todo:
            new = typedef_refs[todo.pop()] - r
            r |= new
            todo += [x for x in new if x in typedef_refs]
    indegree = [0] * len(items)
    succ: list[list[int]] = [[] for _ in items]
    for j in range(len(items)):
        for i in range(j):
            if defs[i] & refs[j]:
                succ[i].append(j)
                indegree[j] += 1
    out: list[c_ast.Node] = []
    ready = [j for j in range(len(items)) if not indegree[j]]
    while ready:
        j = ready.pop(rng.below(len(ready)) if rng is not None else 0)
        out.append(items[j][1])
        for k in succ[j]:
            indegree[k] -= 1
            if not indegree[k]:
                bisect.insort(ready, k)
    return out


def strip(mutant, task_hash: str) -> Stripped:
    """Rename everything a miner could search for and split the unit (see the module docstring)."""
    ast = copy.deepcopy(mutant.unit)
    for fd in (e for e in ast.ext if isinstance(e, c_ast.FuncDef)):
        locs = sorted(local_names(fd))
        labs = sorted(label_names(fd.body))
        cfront.rename(fd, ids={n: f"v{i}" for i, n in enumerate(locs)},
                      labels={n: f"L{i}" for i, n in enumerate(labs)})

    symbol = f"fn_{task_hash}"
    defined_funcs = {e.decl.name for e in ast.ext if isinstance(e, c_ast.FuncDef)}
    # Collect every name to rename, by namespace, in unit order.
    kinds: dict[str, list[str]] = {k: [] for k in ("fn", "d", "t", "e", "s", "f")}

    def add(kind: str, name: str) -> None:
        if name not in kinds[kind]:
            kinds[kind].append(name)

    kind_of: dict[str, str] = {}
    for item in ast.ext:
        is_func = isinstance(item, c_ast.FuncDef) or (
            isinstance(item, c_ast.Decl) and isinstance(item.type, c_ast.FuncDecl))
        for name in sorted(cfront.defines(item)):
            if name in kind_of or name.startswith("__builtin") or (name in KEEP_NAMES and name not in defined_funcs):
                continue
            if " " in name:
                continue  # tags are collected by the walk below
            if name == mutant.symbol:
                kind_of[name] = "target"
            elif is_func:
                kind_of[name] = "fn"
            elif getattr(item, "name", None) != name:
                kind_of[name] = "e"  # enumeration constant
            elif isinstance(item, c_ast.Typedef):
                kind_of[name] = "t"
            else:
                kind_of[name] = "d"
            if kind_of[name] != "target":
                add(kind_of[name], name)
    for n in cfront.walk(ast):  # every tag, defined, forward-declared or only referenced
        if isinstance(n, (c_ast.Struct, c_ast.Union, c_ast.Enum)) and n.name:
            add("s", n.name)
        if isinstance(n, (c_ast.Struct, c_ast.Union)) and n.decls:
            for d in n.decls:
                if d.name:
                    add("f", d.name)
    # Number each namespace densely in a seed-drawn order, so neither the numbers nor their gaps
    # say anything about the order or the number of items in the unit.
    names_rng = Rng(mutant.visible).child("names")
    prefix = {"fn": f"fn_{task_hash}_", "d": f"d_{task_hash}_", "t": "t", "e": "E", "s": "s", "f": "f"}
    new_names: dict[str, dict[str, str]] = {}
    for kind, olds in kinds.items():
        order = list(range(1, len(olds) + 1))
        r = names_rng.child(kind)
        for i in range(len(order) - 1, 0, -1):
            j = r.below(i + 1)
            order[i], order[j] = order[j], order[i]
        new_names[kind] = {old: f"{prefix[kind]}{k}" for old, k in zip(olds, order)}
    ids = {name: new_names[k][name] for name, k in kind_of.items() if k != "target"}
    ids[mutant.symbol] = symbol
    tags = new_names["s"]
    fields = new_names["f"]
    cfront.rename(ast, ids=ids, tags=tags, fields=fields)

    items = ast.ext
    by_name: dict[str, list[int]] = {}
    for i, e in enumerate(items):
        for name in sorted(_defines(e)):
            by_name.setdefault(name, []).append(i)
    start = next(i for i, e in enumerate(items) if isinstance(e, c_ast.FuncDef) and e.decl.name == symbol)
    keep: set[int] = set()
    todo = [start]
    while todo:
        i = todo.pop()
        if i in keep:
            continue
        keep.add(i)
        for ref in sorted(cfront.references(items[i])):
            todo += by_name.get(ref, [])
    kept = sorted(keep)
    types = [(i, copy.deepcopy(items[i])) for i in kept if _is_type_item(items[i])]
    rest = [items[i] for i in kept if not _is_type_item(items[i])]
    for e in rest:  # parameter names in a prototype would only leak the original source
        if isinstance(e, c_ast.Decl) and isinstance(e.type, c_ast.FuncDecl):
            _no_param_names(e)
    funcs = [e.decl.name for e in rest if isinstance(e, c_ast.FuncDef)]

    protos: dict[str, tuple[int, c_ast.Node]] = {}
    for i in kept:
        e = items[i]
        if isinstance(e, c_ast.FuncDef):
            protos[e.decl.name] = (i, _no_param_names(cfront.prototype_of(e)))
        elif isinstance(e, c_ast.Decl) and isinstance(e.type, c_ast.FuncDecl):
            protos.setdefault(e.name, (i, _no_param_names(copy.deepcopy(e))))
        elif isinstance(e, c_ast.Decl) and e.name and "static" not in (e.storage or []) and not _defines(e) - {e.name}:
            d = copy.deepcopy(e)  # external linkage: declared by name, never with its value
            d.init = None
            d.storage = ["extern"]
            protos[e.name] = (i, d)
    for _, t in types:
        _no_param_names(t)
    non_type_names = set().union(*(_defines(e) for e in rest)) if rest else set()
    needs_data = any(cfront.references(t) & non_type_names for _, t in types)
    return Stripped(symbol, with_context(cfront.generate(rest)), funcs, types, protos, needs_data)
