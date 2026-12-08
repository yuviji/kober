"""Grammar-inversion attacker.

It assumes the attacker has retrieved the task's host and donors (the header
attack ranks them highly), then:

1. draws the published grammar `--draws` times on them with fresh randomness;
2. hill-climbs `--climb` steps from the best draw: one published grammar edit
   per step, kept if m rises;
3. runs a greedy constant solver: every small-perturbation value at
   every integer constant site of the target function, up to 3 rounds
   (`--solver-min-m` limits it to tasks whose climb reached that m).

It reports exact matches (the checker's rule), m and mnemonic-only similarity.

Two attacker models:

- `blind`: every draw re-randomises everything.
- `oracle` (default): every draw also gets the task's visible seed (struct
  layouts, data values, string literals) and function signatures. A real
  miner reads all of these off `context.h` and the object's data, so this is
  an upper bound on that work, given for free.
- `e2e`: the public layout is given for free, as in `oracle` (the visible seed, which fixes struct field order,
  data and literals, and the signatures; a real miner reads all of this off `context.h` and the object), but the
  true host, donors and fragment stream stay hidden: the host is the header attack's top-ranked unit and the donors
  are drawn from the next-ranked ones, and every draw re-randomises everything else. Half of the climb steps
  propose a fresh fragment from the published `synth.py` grammar instead of a host edit. The immediate-harvest
  solver then reads the constants off the object. It has no template-matching lifter: a fragment is found only if
  a random proposal happens to improve m. Each row records `host_guess_correct` (was the header top-1 the true
  host) and `donor_guesses_hit`, computed from `secret.json` after the attack, for analysis only. With a wrong host
  guess an exact match is out of reach whatever the fragments are, so read criterion (ii) together with the
  `host_guess_correct` rate.
- `fragments`: `oracle`, plus the task's true synthesised fragments (the
  stream they are drawn from is handed over, so every draw carries the same
  fragment text the task has). This models a miner who lifted the fragments
  out of the object's immediates and only has the host edits left to find.

    uv run python -m kober.taskgen.attacks.invert --tasks corpus/sample-tasks --out /tmp/invert.json
"""

from __future__ import annotations

import argparse
import copy
import hashlib
import json
import multiprocessing
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from pycparser import c_ast

from kober.checker import check
from kober.taskgen import cfront
from kober.taskgen.attacks.harvest import harvest
from kober.taskgen.attacks.header import idf_of, items_of, ranking, unit_items
from kober.taskgen.corpus import Corpus
from kober.taskgen.gate import strip
from kober.taskgen.mutate import Rng, edit_once, find_funcdef, int_const, mutate, suffix_of
from kober.taskgen.pipeline import fragment_seed, mutant_for
from kober.taskgen.synth import synth_fragment
from kober.taskgen.toolchain import Toolchain, available_cpus, mnemonic_similarity, similarity
from kober.taskgen.visible import adopt_signatures, signatures, sync_prototypes

CORPUS: Corpus | None = None


def load_task(td: Path) -> dict:
    pub = json.loads((td / "task.json").read_text())
    sec = json.loads((td / "secret.json").read_text())
    return {"id": td.name, "dir": str(td), "pub": pub, "sec": sec}


def score_full(m, task_hash: str, tier: str, target, tc: Toolchain):
    s = strip(m, task_hash)
    obj = tc.compile(s.source, tier, s.header())
    img = tc.image(obj, s.symbol) if obj else None
    if img is None:
        return None
    return img.same_as(target), similarity(img, target), mnemonic_similarity(img, target), img


def score(m, task_hash: str, tier: str, target, tc: Toolchain):
    r = score_full(m, task_hash, tier, target, tc)
    return r[:3] if r else None


def attack(job: tuple) -> dict:
    try:
        return _attack(job)
    except Exception as exc:  # reported in the row, so one bad task cannot sink the run
        t = load_task(Path(job[0]))
        return {"task": t["id"], "tier": t["pub"]["tier"], "n_insns": t["pub"]["n_insns"], "error": repr(exc),
                "exact": False, "best_m": 0.0, "best_mnemonic": 0.0, "seconds": 0.0}


def _attack(job: tuple) -> dict:
    td, draws, climb, mode, solver_min_m, solver_seconds, harvest_seconds, guesses = job
    t = load_task(Path(td))
    pub, sec = t["pub"], t["sec"]
    tc = Toolchain()
    sym, tier = pub["symbol"], pub["tier"]
    h = sym[3:]
    target = tc.image((Path(td) / "target.o").read_bytes(), sym)
    visible = sigs = frag = None
    if mode == "e2e":  # the header attack's ranking supplies host and donors; secret.json is not read for them
        ranked = [CORPUS.by_id[u] for u in guesses]
        host = ranked[0]
        configs = [[ranked[1]], [ranked[1], ranked[2]], [ranked[2]], [ranked[3]]]
    else:
        host = CORPUS.by_id[sec["host"]]
        configs = [[CORPUS.by_id[d] for d in sec["donors"]]]
    if mode in ("oracle", "fragments", "e2e"):
        # What context.h and the object's data show (public layout, given for free). In e2e the mutant is rebuilt
        # from the true host only to read these two values off it; the attack's own host and donors stay the guess.
        if mode == "e2e":
            own = mutant_for(sec, CORPUS.by_id[sec["host"]], [CORPUS.by_id[d] for d in sec["donors"]])
        else:
            own = mutant_for(sec, host, configs[0])
        visible, sigs = own.visible, signatures(own.unit)
        if mode == "fragments":
            frag = fragment_seed(sec)
    started = time.perf_counter()

    def draw(i: int):
        rng = Rng(hashlib.sha256(f"attacker-{t['id']}-{i}".encode()).digest())
        donors = configs[i % len(configs)]
        m = mutate(host.id, (host.ast, host.function), [(d.id, d.ast, d.function) for d in donors], rng,
                   visible=visible, sigs=sigs, fragment_seed=frag)
        if m is None:
            return None
        r = score(m, h, tier, target, tc)
        return (r, m) if r else None

    res = [r for r in (draw(i) for i in range(draws)) if r]
    out = {"task": t["id"], "tier": tier, "n_insns": pub["n_insns"], "mode": mode, "draws_compiled": len(res),
           "draw_exact": sum(1 for r, _ in res if r[0])}
    if mode == "e2e":
        out["host_guess_correct"] = guesses[0] == sec["host"]
        out["donor_guesses_hit"] = len(set(guesses[1:]) & set(sec["donors"]))
    if not res:
        out.update(exact=False, best_m=0.0, best_mnemonic=0.0, seconds=round(time.perf_counter() - started, 1))
        return out
    ms = sorted(r[1] for r, _ in res)
    out["draw_best_m"] = round(ms[-1], 4)
    out["draw_median_m"] = round(ms[len(ms) // 2], 4)
    out["draw_best_mnemonic"] = round(max(r[2] for r, _ in res), 4)
    cur_r, cur = max(res, key=lambda x: x[0][1])
    for step in range(climb):
        if cur_r[0]:
            break
        cand = copy.deepcopy(cur)
        ctx = {"typedefs": cfront.typedef_map(cand.unit), "unit": cand.unit, "symbol": cand.symbol}
        srng = Rng(hashlib.sha256(f"climb-{t['id']}-{step}".encode()).digest())
        if mode == "e2e" and step % 2:  # a fresh fragment proposed from the published grammar
            synth_fragment(find_funcdef(cand.unit, cand.symbol), srng, ctx)
        else:
            edit_once(cand.unit, cand.symbol, srng, ctx, cand.ops)
        if sigs is not None:
            adopt_signatures(cand.unit, sigs)
        sync_prototypes(cand.unit)
        r = score(cand, h, tier, target, tc)
        if r and r[1] > cur_r[1]:
            cur_r, cur = r, cand
    out["climb_m"] = round(cur_r[1], 4)

    def const_sites(m):
        fd = find_funcdef(m.unit, m.symbol)
        return [n for n in cfront.walk(fd.body) if isinstance(n, c_ast.Constant) and int_const(n) is not None]

    out["solver_ran"] = cur_r[1] >= solver_min_m
    deadline = time.perf_counter() + solver_seconds if solver_seconds else None
    n_sites = len(const_sites(cur))
    srng = Rng(hashlib.sha256(f"solver-{t['id']}".encode()).digest())
    sites_tried = 0
    capped = False
    for _ in range(3 if out["solver_ran"] else 0):
        if cur_r[0] or capped:
            break
        improved = False
        order = list(range(n_sites))  # a fixed shuffle, so a time cap covers sites spread over the function
        for i in range(len(order) - 1, 0, -1):
            j = srng.below(i + 1)
            order[i], order[j] = order[j], order[i]
        for k in order:
            if deadline is not None and time.perf_counter() > deadline:
                capped = True
                break
            sites_tried += 1
            old = int_const(const_sites(cur)[k])
            opts = ({old ^ (1 << b) for b in range(16)} | {max(0, old + d) for d in (-3, -2, -1, 1, 2, 3, 5, 7)}
                    | {old ^ (1 << b) ^ (1 << c) for b in range(12) for c in range(b)})
            opts.discard(old)
            best = None
            for v in sorted(opts):
                cand = copy.deepcopy(cur)
                c = const_sites(cand)[k]
                c.value = (hex(v) if c.value.lower().startswith("0x") else str(v)) + suffix_of(c)
                r = score(cand, h, tier, target, tc)
                if r and (best is None or r[1] > best[0][1]):
                    best = (r, cand)
            if best and best[0][1] > cur_r[1]:
                cur_r, cur, improved = best[0], best[1], True
                if cur_r[0]:
                    break
        if not improved:
            break
    if out["solver_ran"]:
        out.update(solver_sites=n_sites, solver_sites_tried=sites_tried, solver_capped=capped)
    if harvest_seconds > 0 and not cur_r[0]:
        full = score_full(cur, h, tier, target, tc)
        if full:
            hrng = Rng(hashlib.sha256(f"harvest-{t['id']}".encode()).digest())

        def shuffled(xs: list[int]) -> list[int]:
            xs = list(xs)
            for i in range(len(xs) - 1, 0, -1):
                j = hrng.below(i + 1)
                xs[i], xs[j] = xs[j], xs[i]
            return xs

        def with_value(m, k: int, v: int):
            cand = copy.deepcopy(m)
            c = const_sites(cand)[k]
            c.value = (hex(v) if c.value.lower().startswith("0x") else str(v)) + suffix_of(c)
            return cand

        if full:
            cur, full, hres = harvest(
                cur, full, target.fn, harvest_seconds, lambda m: len(const_sites(m)), with_value,
                lambda m, k: int_const(const_sites(m)[k]), lambda m: score_full(m, h, tier, target, tc), shuffled)
            cur_r = full[:3]
            out["harvest"] = hres.asdict()
    out.update(exact=bool(cur_r[0]), best_m=round(cur_r[1], 4), best_mnemonic=round(cur_r[2], 4),
               seconds=round(time.perf_counter() - started, 1))
    if cur_r[0]:
        out.update(verify(cur, h, Path(td), pub))
    return out


def verify(m, task_hash: str, td: Path, pub: dict) -> dict:
    """Submit the attacker's source as a miner would and let the checker judge it.

    The submission is self-contained (its own type definitions and prototypes
    first), compiled with the task's context.h available, exactly like a miner's.
    """
    s = strip(m, task_hash)
    body = s.source.split("\n", 1)[1]  # drop the attacker's own #include "context.h"
    submission = s.header(set(s.protos)) + "\n" + body
    v = check((td / "target.o").read_bytes(), pub["symbol"], submission, pub["tier"], (td / "context.h").read_text())
    return {"verified_exact": v.exact, "verdict": json.loads(v.to_json()), "submission": submission}


def main() -> None:
    global CORPUS
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tasks", type=Path, required=True)
    ap.add_argument("--draws", type=int, default=64)
    ap.add_argument("--climb", type=int, default=300)
    ap.add_argument("--mode", choices=("oracle", "blind", "fragments", "e2e"), default="oracle")
    ap.add_argument("--solver-min-m", type=float, default=0.0,
                    help="run the constant solver only from this climb m up (default 0: always)")
    ap.add_argument("--solver-seconds", type=float, default=0,
                    help="stop the constant solver after this many seconds per task (default 0: no cap)")
    ap.add_argument("--harvest-seconds", type=float, default=600,
                    help="wall-clock budget per task (per worker) for the immediate-harvest solver, run after the climb and the "
                         "bit-flip solver (default 600; 0 disables)")
    ap.add_argument("--workers", type=int, default=available_cpus())
    ap.add_argument("--out", type=Path)
    args = ap.parse_args()
    CORPUS = Corpus()
    dirs = sorted(str(p) for p in args.tasks.iterdir() if (p / "task.json").exists())
    guesses: dict[str, tuple] = {}
    if args.mode == "e2e":
        units = unit_items(CORPUS)
        idf = idf_of(units)
        for d in dirs:
            guesses[d] = tuple(ranking(units, idf, items_of((Path(d) / "context.h").read_text()))[:4])
    jobs = [(d, args.draws, args.climb, args.mode, args.solver_min_m, args.solver_seconds, args.harvest_seconds,
             guesses.get(d, ())) for d in dirs]
    rows = []
    with ProcessPoolExecutor(args.workers, mp_context=multiprocessing.get_context("fork")) as pool:
        for row in pool.map(attack, jobs):
            rows.append(row)
            print(json.dumps(row), flush=True)
    summary = {
        "tasks": len(rows),
        "mode": args.mode,
        "draws": args.draws,
        "climb": args.climb,
        "solver_min_m": args.solver_min_m,
        "solver_seconds": args.solver_seconds,
        "harvest_seconds": args.harvest_seconds,
        "harvest_ran": sum("harvest" in r for r in rows),
        "host_guess_correct": sum(bool(r.get("host_guess_correct")) for r in rows) if args.mode == "e2e" else None,
        "harvest_all_sites_tried": sum("harvest" in r and r["harvest"]["sites_tried"] == r["harvest"]["sites_total"]
                                       for r in rows),
        "harvest_sites_tried_share": round(
            sum(r["harvest"]["sites_tried"] for r in rows if "harvest" in r)
            / max(1, sum(r["harvest"]["sites_total"] for r in rows if "harvest" in r)), 4),
        "solver_capped": sum(r.get("solver_capped", False) for r in rows),
        "solver_ran": sum(r.get("solver_ran", False) for r in rows),
        "errors": sum("error" in r for r in rows),
        "exact": sum(r["exact"] for r in rows),
        "exact_tasks": [r["task"] for r in rows if r["exact"]],
        "best_m": sorted(r["best_m"] for r in rows),
        "best_m_at_least_0.9": sum(r["best_m"] >= 0.9 for r in rows),
        "best_m_at_least_0.6": sum(r["best_m"] >= 0.6 for r in rows),
        "best_mnemonic_at_least_0.8": sum(r["best_mnemonic"] >= 0.8 for r in rows),
        "rows": rows,
    }
    print(json.dumps({k: v for k, v in summary.items() if k != "rows"}, indent=1))
    if args.out:
        tmp = args.out.with_name(args.out.name + ".tmp")  # a half-written report must never look finished
        tmp.write_text(json.dumps(summary, indent=1) + "\n")
        tmp.replace(args.out)


if __name__ == "__main__":
    main()
