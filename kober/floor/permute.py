"""Stage b: a bounded decomp-permuter-style hill-climb.

The moves are the published mutation grammar's own edits (`kober.taskgen.mutate.edit_once`: loop forms,
if/switch forms, expression splitting and merging through temporaries, compound assignment, local retyping,
constant and operator perturbation) plus the generic permuter moves a decompilation hobbyist reaches for:
swap the operands of a commutative operator, mirror a comparison, reorder adjacent statements, flip
prefix and postfix increments. Each step applies one move to a copy of the current best, compiles it and keeps
it if m does not fall. Every random choice comes from a counter-mode SHA-256 stream, so a run is a function
of (seed, task, candidate).
"""

from __future__ import annotations

import copy
from collections.abc import Callable

from pycparser import c_ast

from kober.taskgen import cfront
from kober.taskgen.core import Rng, find_funcdef, unit_functions
from kober.taskgen.mutate import edit_once, statement_count

Move = Callable[[c_ast.FuncDef, Rng], bool]

COMMUTATIVE = ("+", "*", "&", "|", "^", "==", "!=")
MIRROR = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
BARRIERS = (c_ast.Label, c_ast.Case, c_ast.Default)


def _binops(fd: c_ast.FuncDef, ops) -> list[c_ast.BinaryOp]:
    return [n for n in cfront.walk(fd.body) if isinstance(n, c_ast.BinaryOp) and n.op in ops]


def swap_commutative(fd: c_ast.FuncDef, rng: Rng) -> bool:
    sites = _binops(fd, COMMUTATIVE)
    if not sites:
        return False
    n = rng.choice(sites)
    n.left, n.right = n.right, n.left
    return True


def mirror_comparison(fd: c_ast.FuncDef, rng: Rng) -> bool:
    sites = _binops(fd, MIRROR)
    if not sites:
        return False
    n = rng.choice(sites)
    n.left, n.right, n.op = n.right, n.left, MIRROR[n.op]
    return True


def reorder_statements(fd: c_ast.FuncDef, rng: Rng) -> bool:
    sites = []
    for n in cfront.walk(fd.body):
        if isinstance(n, c_ast.Compound) and n.block_items:
            items = n.block_items
            sites += [(items, i) for i in range(len(items) - 1)
                      if not isinstance(items[i], BARRIERS) and not isinstance(items[i + 1], BARRIERS)
                      and not isinstance(items[i], (c_ast.Return, c_ast.Break, c_ast.Continue, c_ast.Goto))]
    if not sites:
        return False
    items, i = rng.choice(sites)
    items[i], items[i + 1] = items[i + 1], items[i]
    return True


def flip_increment(fd: c_ast.FuncDef, rng: Rng) -> bool:
    flip = {"p++": "++", "p--": "--", "++": "p++", "--": "p--"}
    sites = [n for n in cfront.walk(fd.body) if isinstance(n, c_ast.UnaryOp) and n.op in flip]
    if not sites:
        return False
    n = rng.choice(sites)
    n.op = flip[n.op]
    return True


GENERIC: dict[str, Move] = {
    "swap_commutative": swap_commutative,
    "mirror_comparison": mirror_comparison,
    "reorder_statements": reorder_statements,
    "flip_increment": flip_increment,
}
GENERIC_SHARE = 0.5  # of steps; the rest are the grammar's own edits


def step(unit: c_ast.FileAST, symbol: str, rng: Rng) -> str | None:
    """Apply one move to `unit` in place. Returns the move's name, or None if nothing applied."""
    funcs = unit_functions(unit)
    if rng.chance(GENERIC_SHARE):
        fd = rng.weighted([(f, statement_count(f.body) + 1) for f in funcs])
        names = list(GENERIC)
        while names:
            name = names.pop(rng.below(len(names)))
            if GENERIC[name](fd, rng):
                return name
    log: list[str] = []
    ctx = {"typedefs": cfront.typedef_map(unit), "unit": unit, "symbol": symbol}
    edit_once(unit, symbol, rng, ctx, log)
    return log[0] if log else None


def neighbour(unit: c_ast.FileAST, symbol: str, rng: Rng) -> tuple[c_ast.FileAST, str] | None:
    """A copy of `unit` one move away, with the move's name."""
    cand = copy.deepcopy(unit)
    try:
        find_funcdef(cand, symbol)
        move = step(cand, symbol, rng)
    except (KeyError, ValueError, IndexError, AttributeError):  # a move that does not fit this unit costs nothing
        return None
    return (cand, move) if move else None
