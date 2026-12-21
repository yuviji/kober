"""The agent loop: prompt, compile in the checker's sandbox, score m, feed the diff back, then climb."""

from __future__ import annotations

import hashlib

from rapidfuzz.distance import Levenshtein
import re
import time
from collections.abc import Callable
from dataclasses import asdict, dataclass, field

from kober.agent import listing
from kober.agent.budget import BudgetExceeded
from kober.agent.model import ChatModel, ModelError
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
gcc 13.3.0 flags given, reproduces a target x86-64 function byte for byte (same instructions, same \
relocations). Rules: the file starts with #include "context.h" and includes nothing else; no inline asm, no \
__attribute__ tricks, no pragmas, no builtins beyond plain C; define the target symbol with the prototype from \
context.h; you may define static helper functions and static const data; functions called through relocations \
are external and already declared in context.h, call them, do not define them. Read-only data the function \
reaches is shown as hex: reproduce it as static const arrays with those exact bytes. Answer with one ```c code \
block holding the whole file, then nothing else."""


@dataclass(frozen=True)
class AgentBudget:
    rounds: int = 6  # model calls per task
    climb_evals: int = 150  # permuter compiles from the best model answer
    usd_per_task: float = 0.25  # stop calling the model once a task has spent this
    max_seconds: float = 420.0  # no new model round after this; the climb stops at 1.25x (a batch is due in ~45 min)
    seed: str = "kober-agent-seed-v1"
    history: int = 2  # earlier feedback rounds kept in the prompt

    def as_dict(self) -> dict:
        return asdict(self)


@dataclass
class AgentResult:
    task_id: str
    source: str
    exact: bool
    m: float
    stage: str  # model:<round> | climb | none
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


class _Search:
    def __init__(self, task: FloorTask):
        self.task = task
        self.target = extract(task.object, task.symbol)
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
                ev = _Eval(m, None, "", fn, exact)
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


def task_prompt(task: FloorTask, target: FunctionImage, flags: list[str]) -> str:
    return (f"Target symbol: `{task.symbol}` ({len(target.instructions)} instructions), optimization tier "
            f"{task.tier}.\nCompile command: gcc {' '.join(flags)} source.c\n\ncontext.h:\n```c\n"
            f"{task.context_header.strip()}\n```\n\nTarget listing (offset: instruction ; relocations):\n```\n"
            f"{listing.render(target)}\n```\n\nWrite the C file.")


def feedback(ev: _Eval, target: FunctionImage, best_m: float) -> str:
    if ev.m is None:
        err = "\n".join((ev.stderr or "").splitlines()[:30])
        return (f"That did not compile or was rejected ({ev.reject_reason}).\n```\n{err}\n```\n"
                "Fix it and answer with the whole file again.")
    n_t, n_c = len(target.instructions), len(ev.fn.instructions)
    window = "" if 10 * abs(n_t - n_c) <= max(n_t, n_c) else (
        " Your instruction count is more than 10% away from the target's, so nothing can pay yet: get the count "
        "close first.")
    return (f"Compiled. Edit similarity = {ev.m:.4f} (best so far {best_m:.4f}; 1.0 is an exact match, "
            f"pay starts at 0.90). Target has {n_t} instructions, yours {n_c}.{window} Diff of instruction listings "
            f"(- target, + yours):\n```diff\n{listing.diff(target, ev.fn)}\n```\nChange the C so the compiler emits "
            "the target's code; answer with the whole file again.")


class AgentMiner:
    """`seed` (optional): a function giving a starting source for a task, e.g. the public floor miner's best answer.
    It is scored first; the model then sees it with its m and diff and is asked to improve it."""

    def __init__(self, model: ChatModel, budget: AgentBudget = AgentBudget(),
                 seed: Callable[[FloorTask], str | None] | None = None):
        self.model, self.budget, self.seed = model, budget, seed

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

    def solve(self, task: FloorTask) -> AgentResult:
        from kober.checker import compile_flags

        started = time.perf_counter()
        b = self.budget
        try:
            s = _Search(task)
        except ExtractError:
            return AgentResult(task.task_id, "", False, 0.0, "none", 0, 0, 0.0, 0, 0, "target_unreadable")
        trace: list[dict] = []
        head_start = self._seeded(s, task, trace)
        first = [{"role": "system", "content": SYSTEM},
                 {"role": "user", "content": task_prompt(task, s.target, compile_flags(task.tier)) + head_start}]
        turns: list[dict] = []
        usd = 0.0
        ptok = ctok = rtok = rounds = 0
        error = None
        model = self.model.for_task(task.task_id) if hasattr(self.model, "for_task") else self.model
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
            if code is None:
                turns += [{"role": "assistant", "content": reply.text[:2000]},
                          {"role": "user", "content": "Answer with one ```c code block holding the whole file."}]
                trace.append({"round": r, "m": None, "reject_reason": "no_code"})
                continue
            ev = s.score(code, f"model:{r}")
            trace.append({"round": r, "m": ev.m, "reject_reason": ev.reject_reason})
            turns += [{"role": "assistant", "content": f"```c\n{code}```"},
                      {"role": "user", "content": feedback(ev, s.target, max(s.best_m, 0.0))}]
        if not s.exact and s.best_src and b.climb_evals:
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
