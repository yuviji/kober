"""C front end for task generation: parse, regenerate, and walk names.

pycparser parses ISO C, while the corpus and the compiler speak GCC C. This
module holds the small compatibility layer between the two, so every other
module can treat a unit as "text that GCC compiles and pycparser round-trips".
"""

from __future__ import annotations

import copy
import re
from collections.abc import Iterable

from pycparser import c_ast, c_generator, c_parser

# Parsed before every unit so GCC's builtin va_list type is a known type name.
# These items are never emitted again (see `generate`).
_PRELUDE = "typedef int __builtin_va_list;\n"
_PRELUDE_NAMES = frozenset({"__builtin_va_list"})

_OFFSETOF_IN = re.compile(r"\b__builtin_offsetof\b")
_OFFSETOF_OUT = re.compile(r"\boffsetof\(")

BASE_TYPE_WORDS = frozenset(
    {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "_Bool", "_Complex"}
)
INT_WORDS = frozenset({"char", "short", "int", "long", "signed", "unsigned", "_Bool"})


class ParseError(Exception):
    pass


def parse(text: str) -> c_ast.FileAST:
    """Parse one translation unit of GCC-flavoured C into a pycparser AST."""
    src = _PRELUDE + _OFFSETOF_IN.sub("offsetof", text)
    try:
        ast = c_parser.CParser().parse(src, "unit.c")
    except Exception as exc:  # pycparser raises ParseError plus assorted internals
        raise ParseError(str(exc)) from exc
    ast.ext = [e for e in ast.ext if not (isinstance(e, c_ast.Typedef) and e.name in _PRELUDE_NAMES)]
    return ast


def generate(items: c_ast.FileAST | Iterable[c_ast.Node]) -> str:
    ast = items if isinstance(items, c_ast.FileAST) else c_ast.FileAST(list(items))
    text = c_generator.CGenerator().visit(ast)
    return _OFFSETOF_OUT.sub("__builtin_offsetof(", text)


def canon_int(names: list[str]) -> list[str]:
    """Canonical spelling of a builtin arithmetic type: ['long','unsigned','int'] -> ['unsigned','long']."""
    if not names or not set(names) <= BASE_TYPE_WORDS or "_Complex" in names or "void" in names:
        return names
    longs = names.count("long")
    if "float" in names:
        return ["float"]
    if "double" in names:
        return ["long", "double"] if longs else ["double"]
    if "_Bool" in names:
        return ["_Bool"]
    unsigned = "unsigned" in names
    if "char" in names:
        if unsigned:
            return ["unsigned", "char"]
        return ["signed", "char"] if "signed" in names else ["char"]
    core = ["short"] if "short" in names else (["long"] * longs or ["int"])
    return (["unsigned"] if unsigned else []) + core


def canonicalize_types(node: c_ast.Node) -> None:
    for n in walk(node):
        if isinstance(n, c_ast.IdentifierType):
            n.names = canon_int(list(n.names))


def walk(node: c_ast.Node | None) -> Iterable[c_ast.Node]:
    if node is None:
        return
    stack = [node]
    while stack:
        n = stack.pop()
        yield n
        stack.extend(child for _, child in reversed(n.children()))


def tag_key(n: c_ast.Struct | c_ast.Union | c_ast.Enum) -> str:
    kind = {c_ast.Struct: "struct", c_ast.Union: "union", c_ast.Enum: "enum"}[type(n)]
    return f"{kind} {n.name}"


def defines(item: c_ast.Node) -> set[str]:
    """Names (ordinary identifiers and 'struct X' style tags) a top-level item defines."""
    out: set[str] = set()
    if isinstance(item, c_ast.FuncDef):
        out.add(item.decl.name)
        return out
    if isinstance(item, (c_ast.Typedef, c_ast.Decl)) and item.name:
        out.add(item.name)
    for n in walk(item.type if isinstance(item, (c_ast.Typedef, c_ast.Decl)) else item):
        if isinstance(n, (c_ast.Struct, c_ast.Union)) and n.name and n.decls is not None:
            out.add(tag_key(n))
        elif isinstance(n, c_ast.Enum) and n.values is not None:
            if n.name:
                out.add(tag_key(n))
            out.update(e.name for e in n.values.enumerators)
        elif isinstance(n, c_ast.FuncDecl):
            break  # parameter types of a prototype define nothing at file scope
    return out


def is_tag_forward(item: c_ast.Node) -> str | None:
    """'struct X' if the item is a bare forward declaration `struct X;`."""
    if isinstance(item, c_ast.Decl) and item.name is None and isinstance(item.type, (c_ast.Struct, c_ast.Union)):
        if item.type.decls is None and item.type.name:
            return tag_key(item.type)
    return None


def references(node: c_ast.Node) -> set[str]:
    """Ordinary identifiers, typedef names and tags a node mentions (struct member names excluded)."""
    out: set[str] = set()
    skip: set[int] = set()
    for n in walk(node):
        if id(n) in skip:
            continue
        if isinstance(n, c_ast.StructRef):
            skip.add(id(n.field))
        elif isinstance(n, c_ast.ID):
            out.add(n.name)
        elif isinstance(n, c_ast.IdentifierType):
            out.update(x for x in n.names if x not in BASE_TYPE_WORDS)
        elif isinstance(n, (c_ast.Struct, c_ast.Union, c_ast.Enum)) and n.name:
            out.add(tag_key(n))
        elif isinstance(n, c_ast.NamedInitializer):
            skip.update(id(x) for x in n.name)
        elif isinstance(n, c_ast.FuncCall) and isinstance(n.name, c_ast.ID) and n.name.name == "offsetof":
            # offsetof(type, member): the member designator is not an identifier reference
            if n.args and len(n.args.exprs) == 2:
                skip.update(id(x) for x in walk(n.args.exprs[1]) if isinstance(x, c_ast.ID))
    return out


def rename(
    node: c_ast.Node,
    ids: dict[str, str] | None = None,
    tags: dict[str, str] | None = None,
    fields: dict[str, str] | None = None,
    labels: dict[str, str] | None = None,
) -> None:
    """Rename in place: ordinary identifiers and typedef names (`ids`), struct/union/enum
    tags (`tags`, keyed by bare tag name), struct members (`fields`), goto labels (`labels`)."""
    ids = ids or {}
    tags = tags or {}
    fields = fields or {}
    labels = labels or {}

    def visit(n: c_ast.Node | None, member: bool) -> None:
        if n is None:
            return
        if isinstance(n, c_ast.StructRef):
            visit(n.name, False)
            n.field.name = fields.get(n.field.name, n.field.name)
            return
        if isinstance(n, c_ast.NamedInitializer):
            for x in n.name:
                if isinstance(x, c_ast.ID):
                    x.name = fields.get(x.name, x.name)
                else:
                    visit(x, False)
            visit(n.expr, False)
            return
        if isinstance(n, (c_ast.Struct, c_ast.Union)):
            n.name = tags.get(n.name, n.name) if n.name else n.name
            for d in n.decls or []:
                visit(d, True)
            return
        if isinstance(n, c_ast.Enum):
            n.name = tags.get(n.name, n.name) if n.name else n.name
            visit(n.values, False)
            return
        if (isinstance(n, c_ast.FuncCall) and isinstance(n.name, c_ast.ID) and n.name.name == "offsetof"
                and n.args is not None and len(n.args.exprs) == 2):
            visit(n.args.exprs[0], False)
            for x in walk(n.args.exprs[1]):
                if isinstance(x, c_ast.ID):
                    x.name = fields.get(x.name, x.name)
            return
        if isinstance(n, (c_ast.ID, c_ast.Enumerator)):
            n.name = ids.get(n.name, n.name)
        elif isinstance(n, c_ast.IdentifierType):
            n.names = [ids.get(x, x) for x in n.names]
        elif isinstance(n, (c_ast.Decl, c_ast.Typedef)) and n.name:
            n.name = (fields if member else ids).get(n.name, n.name)
        elif isinstance(n, c_ast.TypeDecl) and n.declname:
            n.declname = (fields if member else ids).get(n.declname, n.declname)
        elif isinstance(n, (c_ast.Label, c_ast.Goto)):
            n.name = labels.get(n.name, n.name)
        for _, child in n.children():
            visit(child, member)

    visit(node, False)


def storage(item: c_ast.Node) -> list[str]:
    decl = item.decl if isinstance(item, c_ast.FuncDef) else item
    return list(getattr(decl, "storage", []) or [])


def make_external(fd: c_ast.FuncDef) -> None:
    """Give a function definition external linkage so it survives compilation as a symbol."""
    fd.decl.storage = [s for s in fd.decl.storage if s != "static"]
    fd.decl.funcspec = [s for s in fd.decl.funcspec if s != "inline"]


def prototype_of(fd: c_ast.FuncDef) -> c_ast.Decl:
    decl = copy.deepcopy(fd.decl)
    decl.funcspec = [s for s in decl.funcspec if s != "inline"]
    return decl


def resolve_type(t: c_ast.Node, typedefs: dict[str, c_ast.Node], depth: int = 0) -> c_ast.Node:
    """Follow typedef names until a non-typedef type node (TypeDecl inner, PtrDecl, ...)."""
    while depth < 32:
        depth += 1
        if isinstance(t, c_ast.Typename):
            t = t.type
            continue
        if isinstance(t, c_ast.TypeDecl) and isinstance(t.type, c_ast.IdentifierType):
            names = t.type.names
            if len(names) == 1 and names[0] in typedefs:
                t = typedefs[names[0]]
                continue
        return t
    return t


def classify(t: c_ast.Node, typedefs: dict[str, c_ast.Node]) -> str:
    """'int', 'float', 'ptr', 'void', 'agg' or 'other' for a declared type."""
    t = resolve_type(t, typedefs)
    if isinstance(t, (c_ast.PtrDecl, c_ast.ArrayDecl)):
        if isinstance(t, c_ast.PtrDecl) and isinstance(resolve_type(t.type, typedefs), c_ast.FuncDecl):
            return "other"
        return "ptr"
    if isinstance(t, c_ast.TypeDecl):
        inner = t.type
        if isinstance(inner, c_ast.Enum):
            return "int"
        if isinstance(inner, (c_ast.Struct, c_ast.Union)):
            return "agg"
        if isinstance(inner, c_ast.IdentifierType):
            names = set(inner.names)
            if names == {"void"}:
                return "void"
            if names & {"float", "double"} and "_Complex" not in names:
                return "float"
            if names <= INT_WORDS:
                return "int"
    return "other"


def typedef_map(ast: c_ast.FileAST) -> dict[str, c_ast.Node]:
    return {e.name: e.type for e in ast.ext if isinstance(e, c_ast.Typedef)}


def type_text(t: c_ast.Node) -> str:
    """C spelling of a type with no declarator name, e.g. 'const unsigned char *'."""
    t = copy.deepcopy(t)
    for n in walk(t):
        if isinstance(n, c_ast.TypeDecl):
            n.declname = None
    return c_generator.CGenerator()._generate_type(t, emit_declname=False)  # noqa: SLF001
