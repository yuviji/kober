"""Immediate-harvest constant solver.

A miner who has found the shape of a function's code but not its constants can
read every constant off the object: each immediate operand and each memory
displacement of the target is a value some source constant may have produced.
This solver tries those values (and small perturbations of them) at the source
constants of the best candidate, accepting a change when m rises.

Order of work. The target's immediates are compared with the candidate's: the
ones the target has and the candidate lacks ("missing") are tried first, at
source constants whose own value shows up in the candidate but not the target
("suspects") first. Every source constant is visited once per pass: the
per-site number of values is sized from the remaining time so that the pass
covers every site, and the report says how many values that left untried.

The result is reported as `sites_tried / sites_total` (the share of source
constants visited at least once; the pass criterion needs 100%) and
`values_tried / values_total` (the share of the full candidate lists).
"""

from __future__ import annotations

import time
from collections import Counter
from collections.abc import Callable
from dataclasses import dataclass, field

import capstone
from capstone import x86_const

from kober.checker.elf import FunctionImage

M32, M64 = (1 << 32) - 1, (1 << 64) - 1
PERTURB = (-3, -2, -1, 1, 2, 3, 4, 8, 16)


def immediates(code: bytes) -> list[int]:
    """Every immediate operand and memory displacement of straight-line code, in order, branch targets excluded."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    md.skipdata = True
    out: list[int] = []
    for ins in md.disasm(code, 0):
        if ins.mnemonic.startswith(("j", "call", ".byte")):
            continue
        for op in ins.operands:
            if op.type == x86_const.X86_OP_IMM:
                out.append(op.imm)
            elif op.type == x86_const.X86_OP_MEM and op.mem.disp:
                out.append(op.mem.disp)
    return out


def source_values(v: int) -> list[int]:
    """Non-negative source constants that could have produced the immediate `v`, most likely first."""
    out = [v & M64 if v >= 0 else v & M32, abs(v), v & M64, v & M32]
    return list(dict.fromkeys(x for x in out if x >= 0))


def ranked_values(target: list[int], have: Counter, old: int) -> list[int]:
    """Candidate values for one source constant: missing immediates, then their perturbations, then old's."""
    want = Counter(target)
    missing = [v for v in dict.fromkeys(target) if want[v] > have[v]]
    out: list[int] = []
    for v in missing:
        out += source_values(v)
    out += [x for v in dict.fromkeys(target) if v not in missing for x in source_values(v)]
    for v in missing:
        out += [s + d for s in source_values(v)[:1] for d in PERTURB if s + d >= 0]
    out += [old + d for d in PERTURB if old + d >= 0]
    return [v for v in dict.fromkeys(out) if v != old and v <= M64]


@dataclass
class HarvestResult:
    sites_total: int = 0
    sites_tried: int = 0
    values_total: int = 0
    values_tried: int = 0
    passes: int = 0
    capped: bool = False
    seconds: float = 0.0
    log: list = field(default_factory=list)

    def asdict(self) -> dict:
        return {"sites_total": self.sites_total, "sites_tried": self.sites_tried,
                "values_total": self.values_total, "values_tried": self.values_tried, "passes": self.passes,
                "capped": self.capped, "seconds": round(self.seconds, 1)}


def harvest(cur, cur_r: tuple, target: FunctionImage, seconds: float,
            n_sites: Callable[[object], int], with_value: Callable[[object, int, int], object],
            value_at: Callable[[object, int], int], evaluate: Callable[[object], tuple | None],
            order: Callable[[list[int]], list[int]] = lambda xs: xs) -> tuple[object, tuple, HarvestResult]:
    """Greedy harvest from candidate `cur` (score `cur_r` = (exact, m, mnemonic similarity, image)).

    `evaluate(m)` returns (exact, m, mnemonic, image) or None; `with_value(m, k, v)` is a copy of `m` with source
    constant k set to v; `value_at(m, k)` reads it; `n_sites(m)` counts the constants.
    """
    res = HarvestResult()
    started = time.perf_counter()
    deadline = started + seconds
    tgt = immediates(target.code)
    res.sites_total = n_sites(cur)
    visited: set[int] = set()
    avg = 0.3  # seconds per evaluation, refined as we go
    n_eval = 0
    while time.perf_counter() < deadline and not cur_r[0]:
        res.passes += 1
        have = Counter(immediates(cur_r[3].fn.code))
        extra = {x for x in have if have[x] > Counter(tgt)[x]}
        sites = list(range(n_sites(cur)))
        old_vals = {k: value_at(cur, k) for k in sites}
        if res.passes == 1:  # every site's candidate count up front, so a pass-1 cap cannot overstate the share tried
            res.values_total = sum(len(ranked_values(tgt, have, old_vals[k])) for k in sites)
        suspect = [k for k in sites if any(old_vals[k] in source_values(x) for x in extra)]
        rest = order([k for k in sites if k not in set(suspect)])
        improved = False
        todo = [*suspect, *rest]
        for pos, k in enumerate(todo):
            left = deadline - time.perf_counter()
            if left <= 0:
                res.capped = True
                break
            cap = max(1, int(left / max(1, len(todo) - pos) / avg))
            old = value_at(cur, k)
            vals = ranked_values(tgt, have, old)
            best = None
            for v in vals[:cap]:
                t0 = time.perf_counter()
                r = evaluate(with_value(cur, k, v))
                n_eval += 1
                avg += (time.perf_counter() - t0 - avg) / min(n_eval + 1, 50)
                res.values_tried += 1
                if r and (best is None or r[1] > best[0][1]):
                    best = (r, v)
                    if r[0]:
                        break
            visited.add(k)
            if best and best[0][1] > cur_r[1]:
                cur, cur_r = with_value(cur, k, best[1]), best[0]
                have = Counter(immediates(cur_r[3].fn.code))
                improved = True
                if cur_r[0]:
                    break
        res.sites_tried = len(visited)
        if not improved or res.capped:
            break
    res.sites_tried = len(visited)
    res.seconds = time.perf_counter() - started
    return cur, cur_r, res
