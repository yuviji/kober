"""The agent loop: prompt, compile in the checker's sandbox, score m, feed the diff back, then climb."""

from __future__ import annotations

import hashlib
import re
import time
from collections.abc import Callable
from concurrent.futures import FIRST_COMPLETED, Future, wait
from dataclasses import asdict, dataclass, field, replace

from rapidfuzz.distance import Levenshtein

from kober.agent import listing
from kober.agent.budget import BudgetExceeded
from kober.agent.model import ChatModel, ModelError
from kober.agent.polish import Polisher
from kober.checker import ExtractError, FunctionImage, check, compile_source, extract
from kober.checker.compare import instruction_tokens
from kober.floor.permute import neighbour
from kober.floor.task import FloorTask
from kober.taskgen import cfront
from kober.taskgen.core import Rng
from kober.taskgen.toolchain import Image

CONTEXT_INCLUDE = '#include "context.h"\n'
NOT_EXACT = 0.9999
CHECK_TRIES = 3

SYSTEM = """You are a matching-decompilation expert. You write C11 source that, compiled with the exact \
gcc 13.3.0 flags given, reproduces a target x86-64 function byte for byte: same instructions, same registers, same \
stack layout, same relocations.

Rules for the file:
- It starts with #include "context.h" and includes nothing else.
- Define the target symbol with the prototype from context.h. Define the TU-local functions the target calls as static \
functions, matching their listings too (their names are free; __attribute__((noinline)) keeps one from being inlined).
- No inline asm, no pragmas, no attributes other than noinline, unused, aligned and packed, no intrinsics. Plain C and \
the common __builtin_ functions (memcpy, bswap, expect and similar) are fine.
- Functions called through relocations by name are external: call them, do not define them.
- Read-only data the function reaches is shown as hex. Reproduce those exact bytes, as static const objects, string \
literals, floating constants or a switch, whichever makes the compiler emit the same reference.

How to work:
- You are in a loop with the real compiler: each answer is compiled and you get the exact instruction diff back, for \
several attempts. Do not simulate the compiler or verify register allocation in your head. Work out structure and \
types, write the most natural C for it, answer, and let the diff say what to change.
- Undo what the compiler did: multiply-and-shift back to / or %, lea and shift chains back to a multiplication, cmov \
and setcc back to ?: or comparisons, rep stos back to an initialised array or a memset, rol back to \
(x << n) | (x >> (64 - n)), byte swaps back to the shifts that load big-endian bytes, duplicated loop tests back to \
while or for.
- Signedness and width decide sar or shr, movsx or movzx, jl or jb: read each variable's type off those.
- Order matters: operand order, evaluation order, declaration order (it fixes the stack slots at -O0), if/else \
orientation and the position of each return decide register choice and block layout.
- When a diff comes back, find the one source-level cause behind each cluster of differences, starting with missing \
or extra instructions, then block order, then registers. Keep what already matches.

Answer with one ```c code block holding the whole file, then nothing else."""


# What docs/taskgen.md and kober/taskgen/synth.py publish about how every task is written. Any miner can read it there.
GRAMMAR_NOTES = """

How these targets are written (the task grammar is public). Ordinary C library code (musl, BearSSL, Monocypher, zlib) \
was fused and edited: a second function's body may be spliced in, with its parameters as locals set to a small constant, \
one of the target's parameters or a zeroed buffer (`long buf[64] = {0};`), and its returns turned into `r = ...; goto L;`. \
Loops, switches and if/else were rewritten into equivalent forms, constants and operators perturbed, blocks moved into \
static helpers that take pointers. Then integer-mixing fragments were inserted. Each fragment declares, at the top of \
its function, `unsigned long acc = <small constant>;`, `T t = <small constant>;` and up to two more temporaries `T e`, \
where T is unsigned int or unsigned long, and has 1 to 3 blocks at different points of the function. S below is a value \
in scope cast to T: `((T)local)`, `((T)(unsigned long)pointer)`, `((T)((const unsigned char *)pointer)[k])`, \
`((T)pointer->field)`, `((T)earlier_acc)`. K is a constant, with suffix u or ul. A fragment starts with \
`t = S ^ K;` (or + or -), likewise for each e, and each block then has statements of these exact forms:
  t = t + (S ^ K);                                  t = (t << n) | (t >> (W - n));      t ^= t >> n;  (or <<)
  t = t * K;                                        t = t * K ^ S;                      t = (t / K) ^ (S % K);
  t = (t > S) ? t - S : S - t;  (or S ^ t)          t = (t >> n) & MASK;                t = (t & K) | (S & ~K);
  if (t & (((T)1) << n)) t = t * K; else t = t ^ K;
  for (unsigned int j = 0; j < 5u; j++) t = t * K + (t >> n);
  for (unsigned int j = 0; j < 5u; j++) { t = t * K + (t >> n); if ((t & 7u) == 3u) break; }
  for (...) for (...) t = (t ^ (t << n)) + (T)(j + k) * K;
  t = t + (t < S) * K;                              t = t ^ ((signedT)S < (signedT)t ? K : K);
  t = (T)(((signedT)t) >> n) + S;                   t = (T)(((signedT)t) / K) ^ S;      t = (T)((signed char)t) ^ S;
  switch (t & 3u) { case 0: t = ...; break; case 1: ...; default: ...; }
  local = local ^ t;                                t = t ^ (nested expression of the operators above);
It ends with `acc = acc ^ (unsigned long)t;` (or +, -, or with (t ^ e)). Then either every return value gets \
`^ (type)acc` (or +, -), or `if ((acc & 0xff) == K) return ...;` follows at once. A later condition c may become \
`((c) != 0) ^ ((acc >> n) & 1)`. Write the fragments in these forms: they are what the compiler was given."""


@dataclass(frozen=True)
class AgentBudget:
    rounds: int = 6  # model calls per task
    climb_evals: int = 150  # permuter compiles from the best model answer
    usd_per_task: float = 0.25  # stop calling the model once a task has spent this
    max_seconds: float = 420.0  # no new model round after this; the climb stops at 1.25x (a batch is due in ~45 min)
    seed: str = "kober-agent-seed-v1"
    history: int = 2  # earlier feedback rounds kept in the prompt
    climb_min_m: float = 0.0  # climb or polish only from an answer at least this close
    polish_seconds: float = 0.0  # parallel local search (`kober.agent.polish`) after the last round; 0: the climb instead
    polish_slice: float = 45.0  # one search while the model works; it restarts from the best answer so far
    polish_lanes: int = 2  # searches at once per task, each with its own seed

    def as_dict(self) -> dict:
        return asdict(self)


@dataclass
class AgentResult:
    task_id: str
    source: str
    exact: bool
    m: float
    stage: str  # model:<round> | climb | polish | none
    rounds: int
    evals: int
    usd: float
    prompt_tokens: int
    completion_tokens: int
    reject_reason: str | None = None
    seconds: float = 0.0
    reasoning_tokens: int = 0
    error: str | None = None  # why the model loop stopped early (budget, model failure), if it did
    trace: list[dict] = field(default_factory=list)  # per round: m, compiled, reject_reason

    def as_dict(self) -> dict:
        return asdict(self)


def extract_code(text: str) -> str | None:
    """The last fenced C block in a reply (or the whole reply if it looks like C)."""
    blocks = re.findall(r"```(?:c|C)?[ \t]*\n(.*?)```", text, re.S)
    code = blocks[-1] if blocks else (text if "{" in text and "}" in text else None)
    if code is None:
        return None
    code = code.strip() + "\n"
    if '#include "context.h"' not in code:
        code = CONTEXT_INCLUDE + code
    return code


@dataclass
class _Eval:
    m: float | None  # None: did not compile or was rejected before compiling
    reject_reason: str | None
    stderr: str
    fn: FunctionImage | None
    exact: bool = False
    obj: bytes = b""  # the compiled candidate, when it compiled


class _Search:
    def __init__(self, task: FloorTask):
        self.task = task
        self.target = extract(task.object, task.symbol)
        self.helpers = listing.helpers(task.object, task.symbol)
        self.target_img = Image.of(self.target)
        self.cache: dict[str, _Eval] = {}
        self.evals = 0
        self.best_m, self.best_src, self.best_stage = -1.0, "", "none"
        self.exact = False

    def score(self, source: str, stage: str) -> _Eval:
        key = hashlib.sha256(source.encode()).hexdigest()
        if key in self.cache:
            return self.cache[key]
        self.evals += 1
        t = self.task
        res = compile_source(source, t.tier, t.context_header)  # the checker's own compile, allow-list included
        if not res.ok:
            ev = _Eval(None, res.reject_reason, res.stderr or "", None)
        else:
            try:
                fn = extract(res.obj, t.symbol)
            except ExtractError as exc:
                ev = _Eval(None, f"extract:{exc}", "", None)
            else:
                img = Image.of(fn)
                m = min(edit_similarity(fn, self.target), NOT_EXACT)
                exact = False
                if img.same_as(self.target_img):
                    v = self._check(source)
                    exact = bool(v is not None and v.judged and v.exact)
                    if exact:
                        m = 1.0
                ev = _Eval(m, None, "", fn, exact, res.obj)
        self.cache[key] = ev
        if ev.m is not None and ev.m > self.best_m:
            self.best_m, self.best_src, self.best_stage = ev.m, source, stage
        if ev.exact:
            self.exact = True
        return ev

    def _check(self, source: str):
        t, v = self.task, None
        for _ in range(CHECK_TRIES):
            v = check(t.object, t.symbol, source, t.tier, t.context_header, t.task_id)
            if v.judged:
                return v
        return v


def edit_similarity(a: FunctionImage, b: FunctionImage) -> float:
    """1 - edit distance / longer length, over the checker's normalized instruction tokens.

    The checker's m (what pays) equals this when the instruction counts are within 10% of each other; outside
    that window the checker returns the length bound 1 - gap/longest instead, which a search would climb by
    parking just outside the window (true similarity ~0.1, m ~0.899). The agent ranks by this instead; the
    submitted source's score is always the checker's own verdict.
    """
    longest = max(len(a.instructions), len(b.instructions))
    if longest == 0:
        return 1.0
    return 1.0 - Levenshtein.distance(instruction_tokens(a), instruction_tokens(b)) / longest


def task_prompt(task: FloorTask, target: FunctionImage, flags: list[str], helpers: dict[str, FunctionImage] | None = None,
                draft: str | None = None) -> str:
    """Everything the model starts from: only what the task ships (object, symbol, tier, header) and views of it."""
    text = (f"Target symbol: `{task.symbol}` ({len(target.instructions)} instructions), optimization tier "
            f"{task.tier}.\nCompile command: gcc {' '.join(flags)} source.c\n\ncontext.h:\n```c\n"
            f"{task.context_header.strip()}\n```\n\nTarget listing (offset: instruction ; relocations):\n```\n"
            f"{listing.render(target)}\n```\n\n")
    for k, (name, fn) in enumerate((helpers or {}).items()):
        text += (f"TU-local function fn#{k} (`{name}`, {len(fn.instructions)} instructions), which must match too:\n"
                 f"```\n{listing.render(fn)}\n```\n\n")
    if draft:
        text += ("Ghidra's decompilation of the same object, as a draft. Its control flow and constants are a good start; "
                 "its types, names and variable reuse are guesses, `//` lines and `global.0x...` names are artefacts, and "
                 f"it does not compile as it is:\n```c\n{draft.strip()}\n```\n\n")
    return text + "Write the C file."


def _foreign_data(target: FunctionImage, cand: FunctionImage) -> str:
    """The read-only objects only one side reaches, as hex: what a differing `ro:` digest in a diff stands for."""
    out = []
    for name, fn, other in (("target", target, cand), ("yours", cand, target)):
        out += [f"{name} {ln}" for ln in listing.data(fn) if ln[3:].split(" ", 1)[0] not in other.data]
    return "\nRead-only data that differs:\n```\n" + "\n".join(out) + "\n```" if out else ""


def _helper_diffs(target: dict[str, FunctionImage], cand: dict[str, FunctionImage]) -> str:
    if len(target) != len(cand):
        note = f"\nThe target reaches {len(target)} TU-local functions, yours {len(cand)}."
    else:
        note = ""
    for k, (t, c) in enumerate(zip(target.values(), cand.values(), strict=False)):
        d = listing.aligned_diff(t, c)
        if d:
            note += f"\nDiff of TU-local function fn#{k} (- target, + yours):\n```diff\n{d}\n```"
    return note


def feedback(ev: _Eval, target: FunctionImage, best_m: float, helpers: dict[str, FunctionImage] | None = None,
             symbol: str | None = None, best_round: str | None = None) -> str:
    if ev.m is None:
        err = "\n".join((ev.stderr or "").splitlines()[:30])
        return (f"That did not compile or was rejected ({ev.reject_reason}).\n```\n{err}\n```\n"
                "Fix it and answer with the whole file again.")
    n_t, n_c = len(target.instructions), len(ev.fn.instructions)
    window = "" if 10 * abs(n_t - n_c) <= max(n_t, n_c) else (
        " Your instruction count is more than 10% away from the target's, so nothing can pay yet: get the count "
        "close first.")
    if best_round and ev.m < best_m:
        window += f" This is worse than your {best_round}: go back to that version and try a different change."
    diff = listing.aligned_diff(target, ev.fn)
    if not diff:
        diff = "(no instruction differs; what differs is alignment, a jump encoding, data or a TU-local function)"
    more = _foreign_data(target, ev.fn)
    if symbol and (helpers or listing.local_callees(ev.obj, symbol)):
        more += _helper_diffs(helpers or {}, listing.helpers(ev.obj, symbol))
    return (f"Compiled. Edit similarity = {ev.m:.4f} (best so far {best_m:.4f}; 1.0 is an exact match, "
            f"pay starts above 0.90). Target has {n_t} instructions, yours {n_c}.{window} Diff of instruction listings "
            f"(- target, + yours; `-> x` is a branch target, and branches that only moved with their code are left out):\n"
            f"```diff\n{diff}\n```{more}\nChange the C so the compiler emits the target's code; answer with the whole file "
            "again.")


class _Lanes:
    """The local searches of one task: started from its best source, scored by its `_Search` when they end."""

    def __init__(self, polisher: Polisher, s: _Search, budget: AgentBudget, trace: list[dict]):
        self.polisher, self.s, self.b, self.trace = polisher, s, budget, trace
        self.jobs: dict[Future, str] = {}  # search -> the source it started from
        self.stuck = ""  # a source the search cannot move from (C its parser does not know)
        self.started = 0
        self.told = ""  # the last polished source the model was shown

    def start(self, seconds: float) -> None:
        """Fill the free lanes with searches from the best source so far."""
        s = self.s
        if s.exact or s.best_src in ("", self.stuck) or s.best_m < self.b.climb_min_m:
            return
        while len(self.jobs) < self.b.polish_lanes:
            self.started += 1
            self.jobs[self.polisher.start(s.task, s.best_src, seconds, f"{self.b.seed}/{self.started}")] = s.best_src

    def collect(self) -> bool:
        """Score what the finished searches found; True if the task is solved."""
        for j in [j for j in self.jobs if j.done()]:
            source = self.jobs.pop(j)
            try:
                p = j.result()
            except Exception as exc:  # noqa: BLE001  (a dead worker only costs its search)
                self.trace.append({"round": "polish", "error": type(exc).__name__})
                self.stuck = source
                continue
            if p.evals <= 1:
                self.stuck = source
            self.s.evals += p.evals
            before = self.s.best_m
            ev = self.s.score(p.source, "polish")
            self.trace.append({"round": "polish", "m": ev.m, "from": round(before, 4), "evals": p.evals})
        return self.s.exact

    def news(self) -> str:
        """What to tell the model when a search, not one of its answers, holds the best source."""
        s = self.s
        if s.best_stage != "polish" or s.best_src == self.told:
            return ""
        self.told = s.best_src
        ev = s.score(s.best_src, "polish")  # cached
        return (f"\n\nA random local search over small rewrites of your answers has meanwhile reached similarity {s.best_m:.4f} with "
                f"the version below. Go on from it, or take over what it changed. Some of its changes are accidents.\n"
                f"```c\n{s.best_src.strip()}\n```\nIts diff (- target, + this version):\n```diff\n"
                f"{listing.aligned_diff(s.target, ev.fn)}\n```")

    def finish(self, until: float) -> None:
        """Search until an exact match or the `time.perf_counter()` instant `until`, then drop what still runs."""
        while not self.collect() and time.perf_counter() < until:
            self.start(min(self.b.polish_slice / 2, until - time.perf_counter()))
            if not self.jobs:
                break
            wait(self.jobs, timeout=max(0.0, until - time.perf_counter()) + 5.0, return_when=FIRST_COMPLETED)
        for j in self.jobs:
            j.cancel()


class AgentMiner:
    """`seed` (optional): a function giving a starting source for a task, e.g. the public floor miner's best answer.
    It is scored first; the model then sees it with its m and diff and is asked to improve it.
    `draft` (optional): a function giving a decompiler's C for a task. It is shown to the model as a draft, never scored.
    `polisher` (optional, used if `budget.polish_seconds`): local search from the best answer, while the model works on
    the next one and for a while after the last. The model sees what it found and goes on from there."""

    def __init__(self, model: ChatModel, budget: AgentBudget = AgentBudget(),
                 seed: Callable[[FloorTask], str | None] | None = None,
                 draft: Callable[[FloorTask], str | None] | None = None, polisher: Polisher | None = None):
        self.model, self.budget, self.seed, self.draft = model, budget, seed, draft
        self.polisher = polisher if budget.polish_seconds > 0 else None

    def _drafted(self, task: FloorTask, trace: list[dict]) -> str | None:
        if self.draft is None:
            return None
        try:
            text = self.draft(task)
        except Exception as exc:  # noqa: BLE001  (a failed decompiler only costs the draft)
            trace.append({"round": "draft", "error": type(exc).__name__})
            return None
        trace.append({"round": "draft", "chars": len(text or "")})
        return text

    def _seeded(self, s: _Search, task: FloorTask, trace: list[dict]) -> str:
        """Score the seed source; return a prompt addendum showing it (empty if there is none or it is exact)."""
        if self.seed is None:
            return ""
        try:
            src = self.seed(task)
        except Exception as exc:  # noqa: BLE001  (a failed seed only costs the head start)
            trace.append({"round": "seed", "error": type(exc).__name__})
            return ""
        if not src:
            return ""
        ev = s.score(src, "seed")  # a retrieved unit is self-contained (its own typedefs, no context.h)
        if ev.m is None and '#include "context.h"' not in src:
            src = CONTEXT_INCLUDE + src
            ev = s.score(src, "seed")
        trace.append({"round": "seed", "m": ev.m, "reject_reason": ev.reject_reason})
        if ev.m is None or s.exact:
            return ""
        return (f"\n\nA retrieval and permuter search already found this candidate (a self-contained file from a "
                f"public corpus; your answer must still use context.h and its prototype). It compiles with m = {ev.m:.4f} "
                f"(target {len(s.target.instructions)} instructions, candidate {len(ev.fn.instructions)}):\n```c\n"
                f"{src.strip()}\n```\nDiff of instruction listings (- target, + candidate):\n```diff\n"
                f"{listing.diff(s.target, ev.fn)}\n```\nStart from it where it helps and change the C so the "
                "compiler emits exactly the target's code.")

    def solve(self, task: FloorTask, max_seconds: float | None = None) -> AgentResult:
        """Solve one task. `max_seconds` lowers the budget's own limit, for a caller with a deadline."""
        from kober.checker import compile_flags

        started = time.perf_counter()
        b = self.budget if max_seconds is None else replace(self.budget, max_seconds=min(max_seconds, self.budget.max_seconds))
        try:
            s = _Search(task)
        except ExtractError:
            return AgentResult(task.task_id, "", False, 0.0, "none", 0, 0, 0.0, 0, 0, "target_unreadable")
        trace: list[dict] = []
        head_start = self._seeded(s, task, trace)
        first = [{"role": "system", "content": SYSTEM + GRAMMAR_NOTES},
                 {"role": "user", "content": task_prompt(task, s.target, compile_flags(task.tier), s.helpers,
                                                         self._drafted(task, trace)) + head_start}]
        turns: list[dict] = []
        usd = 0.0
        ptok = ctok = rtok = rounds = 0
        error = None
        model = self.model.for_task(task.task_id) if hasattr(self.model, "for_task") else self.model
        if hasattr(model, "deadline"):  # a model that can stop a call in time is told when time is up
            model.deadline = time.monotonic() + b.max_seconds - (time.perf_counter() - started)
        best_round = None
        lanes = _Lanes(self.polisher, s, b, trace) if self.polisher else None
        for r in range(b.rounds):
            if s.exact or usd >= b.usd_per_task or time.perf_counter() - started >= b.max_seconds:
                break
            keep = turns[-2 * b.history:] if b.history else []
            try:
                reply = model.complete(first + keep)
            except (ModelError, BudgetExceeded) as exc:
                error = f"{type(exc).__name__}: {str(exc)[:200]}"
                trace.append({"round": r, "error": error})
                break
            rounds += 1
            usd += reply.usd
            ptok += reply.prompt_tokens
            ctok += reply.completion_tokens
            rtok += reply.reasoning_tokens
            code = extract_code(reply.text)
            if lanes and lanes.collect():
                break
            if code is None:
                turns += [{"role": "assistant", "content": reply.text[:2000]},
                          {"role": "user", "content": "Answer with one ```c code block holding the whole file."}]
                trace.append({"round": r, "m": None, "reject_reason": "no_code"})
                continue
            ev = s.score(code, f"model:{r}")
            trace.append({"round": r, "m": ev.m, "reject_reason": ev.reject_reason,
                          "seconds": round(time.perf_counter() - started, 1)})
            if s.exact:
                break
            if s.best_stage == f"model:{r}":
                best_round = f"attempt {r + 1} (similarity {s.best_m:.4f})"
            text = feedback(ev, s.target, max(s.best_m, 0.0), s.helpers, task.symbol,
                            best_round if b.history >= b.rounds else None)
            if lanes:
                text += lanes.news()
                lanes.start(b.polish_slice)
            turns += [{"role": "assistant", "content": f"```c\n{code}```"}, {"role": "user", "content": text}]
        if getattr(model, "safety_stops", 0):
            trace.append({"round": "safety_stops", "count": model.safety_stops})
        if hasattr(model, "close"):
            model.close()
        if lanes:
            lanes.finish(started + b.max_seconds + b.polish_seconds)
        elif not s.exact and s.best_src and b.climb_evals and s.best_m >= b.climb_min_m:
            self._climb(s, started + 1.25 * b.max_seconds)
        reject = None
        exact, m = s.exact, max(s.best_m, 0.0)
        if s.best_src:  # the verdict that scores is the checker's, on the submitted source
            v = s._check(s.best_src)
            if v is not None and v.judged:
                exact, m, reject = v.exact, (1.0 if v.exact else v.m), v.reject_reason
        return AgentResult(task.task_id, s.best_src, exact, m, s.best_stage, rounds, s.evals, round(usd, 5),
                           ptok, ctok, reject, round(time.perf_counter() - started, 2), rtok, error, trace)

    def _climb(self, s: _Search, until: float) -> None:
        """Permuter moves on the best answer. The header is parsed with it (for its typedefs) and left out of the output."""
        header = s.task.context_header
        body = s.best_src.replace(CONTEXT_INCLUDE, "", 1)
        try:
            n_hdr = len(cfront.parse(header).ext)
            unit = cfront.parse(header + "\n" + body)
        except cfront.ParseError:
            return
        rng = Rng(hashlib.sha256(f"{self.budget.seed}/{s.task.task_id}".encode()).digest()).child("climb")
        cur_m, spent0, steps = s.best_m, s.evals, 0
        while s.evals - spent0 < self.budget.climb_evals and steps < 3 * self.budget.climb_evals and not s.exact:
            if time.perf_counter() >= until:
                break
            steps += 1
            nb = neighbour(unit, s.task.symbol, rng.child(steps))
            if nb is None:
                continue
            cand, _move = nb
            try:
                src = CONTEXT_INCLUDE + cfront.generate(cand.ext[n_hdr:])
            except Exception:  # a move the printer cannot render costs nothing
                continue
            ev = s.score(src, "climb")
            if ev.m is not None and ev.m >= cur_m:
                cur_m, unit = ev.m, cand


# A batch is due 225 blocks (45 min) after the epoch starts. With two validators' 8 tasks each and four at a time, a
# task has about 600 s: 540 s of model rounds, then the last local search.
CLAUDE_BUDGET = {"rounds": 12, "max_seconds": 540.0, "climb_min_m": 0.8, "polish_seconds": 45.0}


def claude_miner(model: dict | None = None, budget: dict | None = None) -> AgentMiner:
    """The Claude Code CLI miner: subscription login, Ghidra draft if r2ghidra is installed, whole history kept, local
    search on the spare cores."""
    from kober.agent.claude_cli import ClaudeCliModel
    from kober.floor.decompiler import R2GhidraDecompiler

    decompiler = R2GhidraDecompiler()
    knobs = {**CLAUDE_BUDGET, **(budget or {})}
    knobs["history"] = knobs["rounds"]
    return AgentMiner(ClaudeCliModel(**(model or {})), AgentBudget(**knobs),
                      draft=decompiler.draft if decompiler.available else None, polisher=Polisher())
