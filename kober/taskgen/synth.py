"""Seed-synthesised code fragments: the part of a task no corpus or code search can supply.

`synth_fragment` writes a small, well-defined block of unsigned arithmetic and
control flow whose shape and constants come from the seed: mixing steps,
rotations, xorshifts, odd multipliers, selects, a data-dependent branch, a
short counted loop and byte loads through pointer parameters. Its inputs are
the function's parameters, so the optimiser cannot fold it away, and its
result feeds the function's return value (or an early exit), so it stays live.
Unsigned arithmetic wraps, every shift count is in range and every loop is
counted, so the fragment has no undefined behaviour of its own.
"""

from __future__ import annotations

from pycparser import c_ast

from kober.taskgen import cfront
from kober.taskgen.core import (
    Rng,
    all_names,
    block,
    fresh_name,
    local_names,
    mk_decl,
    param_type,
    params,
    return_type,
    stmt_slots,
    typename,
)

_WIDTHS = (("unsigned int", 32, "u"), ("unsigned long", 64, "ul"))
_STEPS = [("mix", 4), ("rot", 2), ("xorshift", 2), ("mul", 2), ("select", 2), ("branch", 2), ("loop", 1)]


def _const(rng: Rng, bits: int, suffix: str, odd: bool = False) -> str:
    v = rng.below(1 << bits)
    return f"{hex(v | 1 if odd else v)}{suffix}"


def fragment_text(rng: Rng, inputs: list[tuple[str, str]], acc: str, names: set[str]) -> str:
    """C text of one fragment block. `inputs` are (name, kind) with kind 'int' or 'ptr'."""
    wtype, bits, sfx = rng.choice(_WIDTHS)

    def src() -> str:
        name, kind = rng.choice(inputs)
        return f"(({wtype})(unsigned long){name})" if kind == "ptr" else f"(({wtype}){name})"

    ptrs = [n for n, k in inputs if k == "ptr"]
    t = fresh_name("t", names)
    lines = [f"{wtype} {t} = {src()} {rng.choice(['^', '+', '-'])} {_const(rng, bits, sfx)};"]
    steps = 4 + rng.below(7)
    for _ in range(steps):
        kind = rng.weighted(_STEPS + ([("load", 1)] if ptrs else []))
        s = 1 + rng.below(bits - 1)
        if kind == "mix":
            lines.append(f"{t} = {t} {rng.choice(['+', '-', '^', '|', '&'])} ({src()} {rng.choice(['+', '^'])} "
                         f"{_const(rng, bits, sfx)});")
        elif kind == "rot":
            lines.append(f"{t} = ({t} << {s}) | ({t} >> {bits - s});")
        elif kind == "xorshift":
            lines.append(f"{t} ^= {t} {rng.choice(['>>', '<<'])} {s};")
        elif kind == "mul":
            lines.append(f"{t} = {t} * {_const(rng, bits, sfx, odd=True)};")
        elif kind == "select":
            u = src()
            lines.append(f"{t} = ({t} {rng.choice(['>', '<'])} {u}) ? {t} - {u} : {u} {rng.choice(['-', '^'])} {t};")
        elif kind == "branch":
            bit = rng.below(bits)
            lines.append(f"if ({t} & ((({wtype})1) << {bit})) {t} = {t} * {_const(rng, bits, sfx, odd=True)}; "
                         f"else {t} = {t} ^ {_const(rng, bits, sfx)};")
        elif kind == "loop":
            j = fresh_name("j", names)
            lines.append(f"for (unsigned int {j} = 0; {j} < {2 + rng.below(7)}u; {j}++) "
                         f"{t} = {t} * {_const(rng, bits, sfx, odd=True)} + ({t} >> {s});")
        else:
            lines.append(f"{t} += ((const unsigned char *){rng.choice(ptrs)})[{rng.below(16)}];")
    lines.append(f"{acc} = {acc} {rng.choice(['^', '+', '-'])} (unsigned long){t};")
    return "{ " + " ".join(lines) + " }"


def synth_fragment(fd: c_ast.FuncDef, rng: Rng, ctx: dict) -> bool:
    """Insert one synthesised fragment into `fd` and fold its result into the return value or an early exit."""
    typedefs = ctx["typedefs"]
    shadowed = local_names(fd) - {p.name for p in params(fd)}
    inputs = []
    for p in params(fd):
        if p.name in shadowed:
            continue
        kind = cfront.classify(param_type(p), typedefs)
        if kind in ("int", "ptr"):
            inputs.append((p.name, kind))
    inputs += [(a, "int") for a in ctx.setdefault("synth_accs", {}).get(fd.decl.name, [])]
    rkind = cfront.classify(return_type(fd), typedefs)
    if not inputs or rkind not in ("int", "float", "ptr", "void"):
        return False
    names = all_names(ctx["unit"])
    acc = fresh_name("acc", names)
    text = fragment_text(rng, inputs, acc, names)
    frag = cfront.parse(f"void f(void) {text}").ext[0].body
    body = fd.body.block_items or []
    # Any block of the body except a switch's own block (that would be unreachable code).
    switch_blocks = {id(n.stmt) for n in cfront.walk(fd.body) if isinstance(n, c_ast.Switch)}
    blocks = [n for n in cfront.walk(fd.body)
              if isinstance(n, c_ast.Compound) and n is not fd.body and id(n) not in switch_blocks]
    seed_decl = mk_decl(acc, c_ast.TypeDecl(acc, [], None, c_ast.IdentifierType(["unsigned", "long"])),
                        c_ast.Constant("int", str(rng.below(1 << 16))))
    # Accumulators are declared together at the top, so every fragment sees all of them.
    fd.body.block_items = [seed_decl, *body]
    n_accs = len(ctx["synth_accs"].get(fd.decl.name, [])) + 1
    if blocks and rng.chance(0.5):
        target = rng.choice(blocks)
        items = target.block_items or []
        pos = rng.below(len(items) + 1)
    else:
        target = fd.body
        items = target.block_items
        pos = n_accs + rng.below(len(items) - n_accs + 1)
    fold_returns = rkind in ("int", "float") and rng.chance(0.6)
    insert: list[c_ast.Node] = [frag]
    if not fold_returns:
        if rkind == "void":
            ret = c_ast.Return(None)
        elif rkind == "ptr":
            ret = c_ast.Return(c_ast.Constant("int", "0"))
        else:
            ret = c_ast.Return(c_ast.Cast(typename(return_type(fd)), c_ast.ID(acc)))
        cond = c_ast.BinaryOp("==", c_ast.BinaryOp("&", c_ast.ID(acc), c_ast.Constant("int", hex(0xff))),
                              c_ast.Constant("int", str(rng.below(256))))
        insert.append(c_ast.If(cond, block(ret), None))
    target.block_items = items[:pos] + insert + items[pos:]
    if fold_returns:
        op = "+" if rkind == "float" else rng.choice(["^", "+", "-"])
        for slot in list(stmt_slots(fd.body)):
            node = slot.get()
            if isinstance(node, c_ast.Return) and node.expr is not None:
                node.expr = c_ast.BinaryOp(op, node.expr, c_ast.Cast(typename(return_type(fd)), c_ast.ID(acc)))
    ctx["synth_accs"].setdefault(fd.decl.name, []).append(acc)
    return True
