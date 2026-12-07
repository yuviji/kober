"""Non-local operators of the mutation grammar.

Each takes `(fd, rng, ctx)` like the operators in `mutate`, rewrites the
function `fd` in place (outlining also adds a function to `ctx["unit"]`) and
returns whether it found a site. Semantics need not be preserved (the task is
whatever the mutant compiles to), but every rewrite keeps the code valid C
that GCC compiles without help.
"""

from __future__ import annotations

import copy

from pycparser import c_ast

from kober.taskgen import cfront
from kober.taskgen.core import (
    Rng,
    all_names,
    as_block,
    block,
    fresh_name,
    has_own_break,
    has_own_continue,
    int_const,
    int_vars,
    is_field_position,
    is_int_expr,
    label_names,
    local_names,
    mentions,
    mk_decl,
    param_type,
    params,
    parent_links,
    return_type,
    set_child,
    set_declname,
    side_effect_free,
    stmt_slots,
    typename,
    var_types,
)


def _compounds(fd: c_ast.FuncDef) -> list[c_ast.Compound]:
    return [n for n in cfront.walk(fd.body) if isinstance(n, c_ast.Compound) and n.block_items]


def _plain_assign(n: c_ast.Node) -> bool:
    """`x op= e` with a plain variable x and e free of side effects and memory accesses."""
    return (isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID) and side_effect_free(n.rvalue)
            and not any(isinstance(x, (c_ast.ArrayRef, c_ast.StructRef)) or (isinstance(x, c_ast.UnaryOp) and x.op == "*")
                        for x in cfront.walk(n.rvalue)))


def reorder_stmts(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """Swap two adjacent independent assignments to different plain variables."""
    sites = []
    for c in _compounds(fd):
        items = c.block_items
        for i in range(len(items) - 1):
            a, b = items[i], items[i + 1]
            if (_plain_assign(a) and _plain_assign(b) and a.lvalue.name != b.lvalue.name
                    and not mentions(b, a.lvalue.name) and not mentions(a.rvalue, b.lvalue.name)):
                sites.append((items, i))
    if not sites:
        return False
    items, i = rng.choice(sites)
    items[i], items[i + 1] = items[i + 1], items[i]
    return True


def _jumps(node: c_ast.Node) -> bool:
    return any(isinstance(n, (c_ast.Goto, c_ast.Label, c_ast.Return, c_ast.Case, c_ast.Default))
               for n in cfront.walk(node))


def loop_fission(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """for (i; c; n) { A; B; }  ->  for (i; c; n) { A; } for (i; c; n) { B; }"""
    sites = []
    for s in stmt_slots(fd.body):
        f = s.get()
        if not (isinstance(f, c_ast.For) and f.init is not None and f.next is not None and f.cond is not None
                and side_effect_free(f.cond) and isinstance(f.stmt, c_ast.Compound)):
            continue
        items = f.stmt.block_items or []
        if (len(items) >= 2 and not any(isinstance(x, c_ast.Decl) for x in items)
                and not has_own_break(f.stmt) and not has_own_continue(f.stmt) and not _jumps(f.stmt)):
            sites.append(s)
    if not sites:
        return False
    slot = rng.choice(sites)
    f = slot.get()
    items = f.stmt.block_items
    k = 1 + rng.below(len(items) - 1)
    first = c_ast.For(f.init, f.cond, f.next, c_ast.Compound(items[:k]))
    second = c_ast.For(copy.deepcopy(f.init), copy.deepcopy(f.cond), copy.deepcopy(f.next), c_ast.Compound(items[k:]))
    slot.set(c_ast.Compound([first, second]))
    return True


def _loop_head(f: c_ast.For) -> str:
    return cfront.generate([c_ast.Compound([x for x in (f.init, f.cond, f.next) if x is not None])])


def loop_fusion(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """Two adjacent for loops with the same header become one."""
    sites = []
    for c in _compounds(fd):
        items = c.block_items
        for i in range(len(items) - 1):
            a, b = items[i], items[i + 1]
            if not (isinstance(a, c_ast.For) and isinstance(b, c_ast.For)):
                continue
            if (_loop_head(a) == _loop_head(b) and a.cond is not None and not _jumps(a.stmt) and not _jumps(b.stmt)
                    and not has_own_break(a.stmt) and not has_own_break(b.stmt)
                    and not has_own_continue(a.stmt) and not has_own_continue(b.stmt)):
                sites.append((items, i))
    if not sites:
        return False
    items, i = rng.choice(sites)
    a, b = items[i], items[i + 1]
    items[i : i + 2] = [c_ast.For(a.init, a.cond, a.next, block(as_block(a.stmt), as_block(b.stmt)))]
    return True


def _predicate_options(owner: c_ast.Node, cond: c_ast.Node) -> list:
    """Rewrites available for one condition; None stands for splitting `if (a && b)` into nested ifs."""
    mirror = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}
    negate = {"<": ">=", ">=": "<", ">": "<=", "<=": ">", "==": "!=", "!=": "=="}
    options: list = []
    if isinstance(cond, c_ast.BinaryOp) and cond.op in mirror:
        options.append(lambda: c_ast.BinaryOp(mirror[cond.op], cond.right, cond.left))
        options.append(lambda: c_ast.UnaryOp("!", c_ast.BinaryOp(negate[cond.op], cond.left, cond.right)))
        if cond.op == "!=" and int_const(cond.right) == 0:
            options.append(lambda: cond.left)
    if isinstance(cond, c_ast.BinaryOp) and cond.op in ("&&", "||"):
        flip = "||" if cond.op == "&&" else "&&"
        options.append(lambda: c_ast.UnaryOp("!", c_ast.BinaryOp(flip, c_ast.UnaryOp("!", cond.left),
                                                                 c_ast.UnaryOp("!", cond.right))))
        if isinstance(owner, c_ast.If) and owner.iffalse is None and cond.op == "&&":
            options.append(None)
    if (isinstance(cond, c_ast.UnaryOp) and cond.op == "!" and isinstance(cond.expr, c_ast.BinaryOp)
            and cond.expr.op in ("&&", "||")):
        inner = cond.expr
        flip = "||" if inner.op == "&&" else "&&"
        options.append(lambda: c_ast.BinaryOp(flip, c_ast.UnaryOp("!", inner.left), c_ast.UnaryOp("!", inner.right)))
    if isinstance(cond, (c_ast.ID, c_ast.StructRef, c_ast.ArrayRef, c_ast.FuncCall)) or (
            isinstance(cond, c_ast.BinaryOp) and cond.op in ("&", "|", "^", "+", "-", "*")):
        options.append(lambda: c_ast.BinaryOp("!=", cond, c_ast.Constant("int", "0")))
    return options


def predicate_rewrite(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """Rewrite a condition: mirror or negate a comparison, De Morgan, `e` <-> `e != 0`, split `&&` into nested ifs."""
    sites = []
    for n in cfront.walk(fd.body):
        if isinstance(n, (c_ast.If, c_ast.While, c_ast.DoWhile, c_ast.For, c_ast.TernaryOp)) and n.cond is not None:
            options = _predicate_options(n, n.cond)
            if options:
                sites.append((n, options))
    if not sites:
        return False
    owner, options = rng.choice(sites)
    pick = rng.choice(options)
    cond = owner.cond
    if pick is None:
        owner.iftrue = c_ast.Compound([c_ast.If(cond.right, owner.iftrue, None)])
        owner.cond = cond.left
    else:
        owner.cond = pick()
    return True


def reassociate(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """(a op b) op c  <->  a op (b op c) for an associative operator on integer operands."""
    ints = int_vars(fd, ctx["typedefs"])
    sites = []
    for n in cfront.walk(fd.body):
        if isinstance(n, c_ast.BinaryOp) and n.op in ("+", "*", "^", "|", "&") and is_int_expr(n, ints):
            if isinstance(n.left, c_ast.BinaryOp) and n.left.op == n.op:
                sites.append((n, "left"))
            if isinstance(n.right, c_ast.BinaryOp) and n.right.op == n.op:
                sites.append((n, "right"))
    if not sites:
        return False
    n, side = rng.choice(sites)
    if side == "left":
        a, b, c = n.left.left, n.left.right, n.right
        n.left, n.right = a, c_ast.BinaryOp(n.op, b, c)
    else:
        a, b, c = n.left, n.right.left, n.right.right
        n.left, n.right = c_ast.BinaryOp(n.op, a, b), c
    return True


def strength_form(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """x * 2^k  <->  x << k on integer expressions."""
    ints = int_vars(fd, ctx["typedefs"])
    sites = []
    for n in cfront.walk(fd.body):
        if not isinstance(n, c_ast.BinaryOp):
            continue
        if n.op == "*":
            for x, k in ((n.left, n.right), (n.right, n.left)):
                v = int_const(k)
                if v and v >= 2 and v & (v - 1) == 0 and v < 1 << 30 and is_int_expr(x, ints):
                    sites.append((n, x, v.bit_length() - 1, "<<"))
                    break
        elif n.op == "<<" and is_int_expr(n.left, ints):
            v = int_const(n.right)
            if v is not None and 1 <= v <= 30:
                sites.append((n, n.left, v, "*"))
    if not sites:
        return False
    n, x, k, op = rng.choice(sites)
    n.op, n.left = op, x
    n.right = c_ast.Constant("int", str(k) if op == "<<" else str(1 << k))
    return True


_TEMP_TYPES = (["int"], ["unsigned", "int"], ["long"], ["unsigned", "long"])


def introduce_temp(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """Hoist an integer subexpression into a fresh local of a drawn width, declared just before its statement."""
    ints = int_vars(fd, ctx["typedefs"])
    sites = []
    for c in _compounds(fd):
        for i, st in enumerate(c.block_items):
            if isinstance(st, c_ast.Assignment) and side_effect_free(st.rvalue):
                root = st
            elif isinstance(st, c_ast.Return) and st.expr is not None and side_effect_free(st.expr):
                root = st
            else:
                continue
            for parent, name, child in parent_links(root):
                if (isinstance(child, c_ast.BinaryOp) and is_int_expr(child, ints)
                        and any(isinstance(x, c_ast.ID) for x in cfront.walk(child))
                        and not (parent is st and name == "lvalue")):
                    sites.append((c.block_items, i, parent, name, child))
    if not sites:
        return False
    items, i, parent, name, child = rng.choice(sites)
    tmp = fresh_name("tmp", all_names(ctx["unit"]))
    decl = mk_decl(tmp, c_ast.TypeDecl(tmp, [], None, c_ast.IdentifierType(list(rng.choice(_TEMP_TYPES)))), child)
    set_child(parent, name, c_ast.ID(tmp))
    items.insert(i, decl)
    return True


# --------------------------------------------------------------------------- outlining and inlining


def _free_vars(run: list[c_ast.Node], fd: c_ast.FuncDef) -> list[str] | None:
    """Locals and parameters of `fd` the statements use, or None if the run cannot be outlined."""
    inner = {n.name for s in run for n in cfront.walk(s) if isinstance(n, c_ast.Decl) and n.name}
    types = var_types(fd)
    declared = local_names(fd)
    used: set[str] = set()
    for s in run:
        for parent, name, child in parent_links(c_ast.Compound([s])):
            if isinstance(child, c_ast.ID) and not is_field_position(parent, name):
                used.add(child.name)
    if any(n not in types for n in inner):
        return None  # a name the run declares is declared elsewhere too: scoping is ambiguous
    out = []
    for v in sorted(used - inner):
        if v not in declared:
            continue  # a file-scope name
        if v not in types:
            return None  # declared more than once: scoping is ambiguous
        t = types[v]
        if "register" in _storage_of(fd, v) or "va_list" in cfront.type_text(t):
            return None
        if any(isinstance(n, (c_ast.Struct, c_ast.Union)) and n.decls is not None
               or isinstance(n, c_ast.Enum) and n.values is not None for n in cfront.walk(t)):
            return None  # a type defined in place has no name a helper's parameter could use
        out.append(v)
    return out


def _storage_of(fd: c_ast.FuncDef, name: str) -> list[str]:
    for d in [*params(fd), *[n for n in cfront.walk(fd.body) if isinstance(n, c_ast.Decl)]]:
        if d.name == name:
            return list(d.storage or [])
    return []


def outline_block(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """Move 1-3 statements into a new static helper that takes the variables they use by pointer."""
    unit = ctx["unit"]
    sites = []
    for c in _compounds(fd):
        items = c.block_items
        for i in range(len(items)):
            for k in (1, 2, 3):
                run = items[i : i + k]
                if len(run) < k or any(isinstance(x, (c_ast.Decl, c_ast.Pragma)) for x in run):
                    continue
                if any(_jumps(x) or has_own_break(x) or has_own_continue(x) for x in run):
                    continue
                if any(isinstance(n, c_ast.UnaryOp) and n.op == "sizeof" for x in run for n in cfront.walk(x)):
                    continue
                if not any(isinstance(n, (c_ast.Assignment, c_ast.FuncCall)) for x in run for n in cfront.walk(x)):
                    continue
                sites.append((items, i, k))
    while sites:
        items, i, k = sites.pop(rng.below(len(sites)))
        run = items[i : i + k]
        free = _free_vars(run, fd)
        if free is None:
            continue
        types = var_types(fd)
        taken = all_names(unit)
        name = fresh_name("part", taken)
        body = copy.deepcopy(run)
        pnames = {v: fresh_name(f"p_{v}", taken) for v in free}
        param_decls, args = [], []
        for v in free:
            t = types[v]
            if isinstance(t, c_ast.ArrayDecl):  # pass the decayed pointer; uses stay v[i]
                pt = c_ast.PtrDecl([], copy.deepcopy(t.type))
                args.append(c_ast.ID(v))
                repl = c_ast.ID(pnames[v])
            else:
                pt = c_ast.PtrDecl([], copy.deepcopy(t))
                args.append(c_ast.UnaryOp("&", c_ast.ID(v)))
                repl = c_ast.UnaryOp("*", c_ast.ID(pnames[v]))
            set_declname(pt, pnames[v])
            param_decls.append(c_ast.Decl(pnames[v], [], [], [], [], pt, None, None))
            for s in body:
                _subst(s, v, repl)
        if not param_decls:
            param_decls = [c_ast.Typename(None, [], None, c_ast.TypeDecl(None, [], None, c_ast.IdentifierType(["void"])))]
        ftype = c_ast.FuncDecl(c_ast.ParamList(param_decls), c_ast.TypeDecl(name, [], None, c_ast.IdentifierType(["void"])))
        spec = ["__attribute__((noinline))"] if rng.chance(0.5) else []
        helper = c_ast.FuncDef(c_ast.Decl(name, [], [], ["static"], spec, ftype, None, None), None, c_ast.Compound(body))
        items[i : i + k] = [c_ast.FuncCall(c_ast.ID(name), c_ast.ExprList(args) if args else None)]
        unit.ext.insert(unit.ext.index(fd), helper)
        return True
    return False


def _subst(root: c_ast.Node, name: str, repl: c_ast.Node) -> None:
    for parent, cname, child in list(parent_links(c_ast.Compound([root]))):
        if isinstance(child, c_ast.ID) and child.name == name and not is_field_position(parent, cname):
            set_child(parent, cname, copy.deepcopy(repl))


def inline_call(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """Inline a statement-level call `f(a, b);` or `x = f(a, b);` to a helper the unit defines."""
    unit = ctx["unit"]
    defined = {e.decl.name: e for e in unit.ext if isinstance(e, c_ast.FuncDef)}
    sites = []
    for c in _compounds(fd):
        for i, st in enumerate(c.block_items):
            call = st if isinstance(st, c_ast.FuncCall) else (
                st.rvalue if isinstance(st, c_ast.Assignment) and st.op == "=" and isinstance(st.lvalue, c_ast.ID)
                and isinstance(st.rvalue, c_ast.FuncCall) else None)
            if call is None or not isinstance(call.name, c_ast.ID):
                continue
            callee = defined.get(call.name.name)
            if callee is None or callee is fd or callee.decl.name == ctx.get("symbol"):
                continue
            args = call.args.exprs if call.args else []
            ps = params(callee)
            ptypes = callee.decl.type.args.params if callee.decl.type.args else []
            if len(ps) != len(args) or any(isinstance(p, c_ast.EllipsisParam) for p in ptypes):
                continue
            if mentions(callee.body, callee.decl.name):
                continue  # recursive
            if any(isinstance(n, c_ast.Decl) and "static" in (n.storage or []) for n in cfront.walk(callee.body)):
                continue
            rk = cfront.classify(return_type(callee), ctx["typedefs"])
            if rk not in ("int", "float", "ptr", "void") or (rk == "void" and st is not call):
                continue
            sites.append((c.block_items, i, st, call, callee, rk))
    if not sites:
        return False
    items, i, st, call, callee, rk = rng.choice(sites)
    taken = all_names(unit)
    tag = fresh_name("in", taken)
    body = copy.deepcopy(callee.body)
    lmap = {n: fresh_name(f"{n}_{tag}", taken) for n in sorted(local_names(callee))}
    labmap = {n: fresh_name(f"{n}_{tag}", taken) for n in sorted(label_names(body))}
    cfront.rename(body, ids=lmap, labels=labmap)
    bindings = []
    for p, a in zip(params(callee), call.args.exprs if call.args else []):
        pt = param_type(p)
        d = mk_decl(lmap[p.name], pt, c_ast.Cast(typename(pt), a))
        bindings.append(d)
    end = fresh_name(f"end_{tag}", taken)
    res = fresh_name(f"res_{tag}", taken) if rk != "void" else None
    for slot in list(stmt_slots(body)):
        node = slot.get()
        if isinstance(node, c_ast.Return):
            if res is None or node.expr is None:
                slot.set(c_ast.Goto(end))
            else:
                slot.set(block(c_ast.Assignment("=", c_ast.ID(res), c_ast.Cast(typename(return_type(callee)), node.expr)),
                               c_ast.Goto(end)))
    inlined = c_ast.Compound([*bindings, body, c_ast.Label(end, c_ast.EmptyStatement())])
    out: list[c_ast.Node] = []
    if res is not None:
        out.append(mk_decl(res, return_type(callee), c_ast.Constant("int", "0")))
    out.append(inlined)
    if st is not call:
        out.append(c_ast.Assignment("=", st.lvalue, c_ast.ID(res)))
    items[i : i + 1] = [c_ast.Compound(out)]
    return True


STRUCTURAL = {
    "reorder_stmts": (reorder_stmts, 2),
    "loop_fission": (loop_fission, 2),
    "loop_fusion": (loop_fusion, 1),
    "outline_block": (outline_block, 2),
    "inline_call": (inline_call, 2),
    "predicate_rewrite": (predicate_rewrite, 2),
    "reassociate": (reassociate, 2),
    "strength_form": (strength_form, 1),
    "introduce_temp": (introduce_temp, 3),
}
