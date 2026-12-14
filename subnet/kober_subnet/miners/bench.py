"""Score the reference strategies on the 32 public sample tasks.

    uv run --project subnet python -m kober_subnet.miners.bench --out docs/miners.md

The LLM row always uses the scripted provider. A paid endpoint is not called,
even when ``KOBER_LLM_API_KEY`` is set. Each answer is checked with
``kober.checker.check``. ``secret.c`` is read only here, afterwards, to count
answers that equal the hidden source; the strategies do not open it.

``s`` is ``kober_subnet.scoring.task_score`` (1 exact, the near-miss curve
from m = 0.9, otherwise 0). ``B`` is the Season batch score over each demo
hotkey's eight tasks.
"""

from __future__ import annotations

import argparse
import platform
import sys
import time
from dataclasses import dataclass
from pathlib import Path

from ..scoring import ScoredTask, batch_score, task_score, task_weight
from .baseline import BaselineStrategy
from .llm import LlmStrategy, ScriptedProvider
from .samples import load_samples, repo_root, samples_dir


@dataclass
class Row:
    strategy: str
    task_id: str
    hotkey: str
    tier: str
    n_insns: int
    exact: bool | None
    m: float | None
    score: float | None
    reject: str | None
    judged: bool | None
    seconds: float
    secret_match: bool


def strategies_for_benchmark(rounds: int = 4):
    """The two reference strategies. The model is the local scripted provider."""
    return (
        ("baseline", BaselineStrategy()),
        ("llm", LlmStrategy(model=ScriptedProvider(), rounds=rounds)),
    )


def score_strategy(name: str, strategy, samples, root: Path) -> list[Row]:
    rows = []
    for sample in samples:
        task = sample.request
        started = time.perf_counter()
        source = strategy.solve(task, "bench")
        elapsed = time.perf_counter() - started
        verdict = _judge(task, source)
        secret_path = root / task.task_id / "secret.c"
        secret = secret_path.read_text() if secret_path.is_file() else None
        exact = m = score = None
        reject = None
        judged = None
        if verdict is None:
            reject = "not_scored"
        else:
            judged = bool(getattr(verdict, "judged", True))
            reject = getattr(verdict, "reject_reason", None)
            if judged:
                exact = bool(verdict.exact) and not reject
                m = 0.0 if reject else float(verdict.m)
                score = task_score(bool(verdict.exact), float(verdict.m), rejected=bool(reject))
        rows.append(Row(
            name, task.task_id, sample.hotkey, sample.request.tier, sample.n_insns,
            exact, m, score, reject, judged, elapsed, bool(secret is not None and source == secret),
        ))
        print(
            f"{name} {task.task_id} exact={exact} m={m} s={score} {reject or ''} {elapsed:.1f}s",
            file=sys.stderr, flush=True,
        )
    return rows


def _judge(task, source):
    try:
        from kober.checker import check
        from kober.checker.toolchain import ToolchainError
    except Exception:
        return None
    try:
        return check(
            task.object_bytes, task.symbol, source, task.tier,
            context_header=task.context_header or None, task_id=task.task_id,
        )
    except ToolchainError:
        return None


def host_facts() -> dict:
    cpu = platform.machine()
    try:
        for line in Path("/proc/cpuinfo").read_text().splitlines():
            if line.startswith("model name"):
                cpu = line.split(":", 1)[1].strip()
                break
    except OSError:
        pass
    toolchain = "unavailable"
    checker = "unavailable"
    try:
        from kober.checker import checker_version
        from kober.checker.toolchain import TOOLCHAIN_ID, root_dir

        root_dir()
        toolchain = TOOLCHAIN_ID
        checker = checker_version()
    except Exception as exc:
        toolchain = f"unavailable ({type(exc).__name__})"
    return {
        "cpu": cpu,
        "machine": platform.machine(),
        "python": platform.python_version(),
        "toolchain": toolchain,
        "checker": checker,
    }


def render_doc(facts: dict, rows: list[Row], index_seconds: float, rounds: int) -> str:
    names = []
    for row in rows:
        if row.strategy not in names:
            names.append(row.strategy)
    lines = [
        "# Miner strategies",
        "",
        "Two reference miners the subnet neuron can run with `--strategy`.",
        "Both implement `solve(task, hotkey) -> str` (see `kober_subnet.miners.strategy`).",
        "The hotkey is not an input: the same task gets the same answer from either miner.",
        "Neither reads `secret.c` or the dev-task seed.",
        "",
        "## baseline",
        "",
        "Deterministic, no model.",
        "",
        "1. Leaf patterns. A short function with no relocations that GCC 13 compiles",
        "   from a single integer operation (a constant, a parameter, or one add,",
        "   subtract, xor, and, or, shift, or negation) is rewritten as that C.",
        "   `match_leaf` in `kober_subnet.miners.baseline` is the list of shapes.",
        "2. Retrieval. Otherwise the public corpus (`corpus/units`, 1,290 functions)",
        "   is ranked by the header attack's IDF containment of each unit's stripped",
        "   header in the task's `context.h`. The best unit's function is renamed to",
        "   the task symbol and submitted as its own translation unit, without",
        "   including `context.h` (the unit already has its types).",
        "3. A signature-correct `return 0` is always a candidate.",
        "",
        "When this host can compile, each candidate goes through `kober.checker.check`",
        "and the best verdict is the answer. The header index is built once per process.",
        "",
        "## llm",
        "",
        "A model proposes a translation unit, the same checker scores it, and the",
        f"model gets the verdict back, for up to {rounds} rounds. The best verdict",
        "is kept. An exact match stops the loop, and so does a source the model",
        "has already returned.",
        "",
        "The provider is `KOBER_LLM_PROVIDER`: `scripted` (the default, no network",
        "and no key), `openai` (chat completions, `KOBER_LLM_API_KEY`,",
        "`KOBER_LLM_BASE_URL`, `KOBER_LLM_MODEL`), or `anthropic` (messages API,",
        "the same variables). The key is read from the environment and is not stored.",
        "The scripted provider returns a function with the task's signature that",
        "`return`s the first immediate in the disassembly, then, after a clean",
        "compile, replaces that constant with the next immediate.",
        "",
        "## Benchmark",
        "",
        "32 public sample tasks in `corpus/sample-tasks` (demo seed, four hotkeys,",
        "eight tasks each). s is the Season task score: 1 for an exact byte match,",
        "the near-miss curve when m is at least 0.9, otherwise 0. B is that score",
        "weighted across one demo hotkey's eight tasks. m is the checker's similarity.",
        "When the two functions differ in length by more than a tenth, the checker",
        "reports the length-gap bound instead of the edit distance; that bound is",
        "below 0.9, so it does not pay.",
        "",
        "The LLM row is the scripted provider. This command does not call a paid endpoint.",
        "",
        "```sh",
        "uv run --project subnet python -m kober_subnet.miners.bench --out docs/miners.md",
        "```",
        "",
        f"Host: {facts['machine']}, {facts['cpu']}, Python {facts['python']}.",
        f"Toolchain: `{facts['toolchain']}`. Checker: `{facts['checker']}`.",
        f"Header index build: {index_seconds:.1f}s, not included in the solve times.",
        "Solve time includes the strategy's own compiles.",
        "",
        _summary_table(names, rows),
        "",
        _batch_table(names, rows),
        "",
        "Per task:",
        "",
        _task_table(rows),
        "",
        _notes(rows),
        "",
    ]
    return "\n".join(lines)


def _summary_table(names: list[str], rows: list[Row]) -> str:
    header = (
        "| strategy | tasks | exact | partial (0 < s < 1) | mean s | mean m | compiled | rejected | not judged | seconds |"
    )
    sep = "| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |"
    body = [header, sep]
    for name in names:
        mine = [row for row in rows if row.strategy == name]
        judged = [row for row in mine if row.judged]
        compared = [row for row in judged if row.reject is None]
        exact = sum(1 for row in judged if row.exact)
        partial = sum(1 for row in judged if row.score is not None and 0 < row.score < 1)
        mean_s = _mean([row.score for row in judged])
        mean_m = _mean([row.m for row in compared])
        rejected = sum(1 for row in judged if row.reject)
        not_judged = sum(1 for row in mine if row.judged is False or row.judged is None)
        seconds = sum(row.seconds for row in mine)
        body.append(
            f"| {name} | {len(mine)} | {exact} | {partial} | {_fmt(mean_s)} | {_fmt(mean_m)} | "
            f"{len(compared)} | {rejected} | {not_judged} | {seconds:.1f} |"
        )
    return "\n".join(body)


def _batch_table(names: list[str], rows: list[Row]) -> str:
    header = "| strategy | hotkey | tasks | B | exact | seconds |"
    sep = "| --- | --- | ---: | ---: | ---: | ---: |"
    body = ["Batch score B = sum(w s) / sum(w), w = sqrt(instructions) * opt factor.", "", header, sep]
    for name in names:
        mine = [row for row in rows if row.strategy == name]
        hotkeys = []
        for row in mine:
            if row.hotkey not in hotkeys:
                hotkeys.append(row.hotkey)
        for hotkey in hotkeys:
            group = [row for row in mine if row.hotkey == hotkey]
            scored = [row for row in group if row.score is not None]
            if len(scored) == len(group) and scored:
                value = batch_score([
                    ScoredTask(task_weight(row.n_insns, row.tier), row.score) for row in scored
                ])
                text = f"{value:.4f}"
            else:
                text = "n/a"
            exact = sum(1 for row in group if row.exact)
            seconds = sum(row.seconds for row in group)
            body.append(
                f"| {name} | {hotkey} | {len(group)} | {text} | {exact} | {seconds:.1f} |"
            )
    return "\n".join(body)


def _task_table(rows: list[Row]) -> str:
    header = "| strategy | task | hotkey | tier | insns | exact | m | s | reject | seconds |"
    sep = "| --- | --- | --- | --- | ---: | --- | ---: | ---: | --- | ---: |"
    body = [header, sep]
    for row in rows:
        exact = "" if row.exact is None else ("yes" if row.exact else "no")
        body.append(
            f"| {row.strategy} | `{row.task_id}` | {row.hotkey} | {row.tier} | {row.n_insns} | "
            f"{exact} | {_fmt(row.m)} | {_fmt(row.score)} | {row.reject or ''} | {row.seconds:.2f} |"
        )
    return "\n".join(body)


def _notes(rows: list[Row]) -> str:
    secrets = sum(1 for row in rows if row.secret_match)
    lines = [
        f"Answers equal to `secret.c`: {secrets}.",
        "A rejected submission scores s = 0 and is left out of mean m.",
        "mean m is over compiled comparisons only.",
    ]
    return "\n".join(lines)


def _mean(values) -> float | None:
    nums = [value for value in values if value is not None]
    if not nums:
        return None
    return sum(nums) / len(nums)


def _fmt(value: float | None) -> str:
    if value is None:
        return ""
    return f"{value:.4f}"


def run(tasks: Path, rounds: int) -> tuple[dict, list[Row], float]:
    samples = load_samples(tasks)
    built = strategies_for_benchmark(rounds)
    index_started = time.perf_counter()
    for _name, strategy in built:
        warm = getattr(strategy, "warm", None)
        if warm is not None:
            warm()
    index_seconds = time.perf_counter() - index_started
    rows: list[Row] = []
    for name, strategy in built:
        rows.extend(score_strategy(name, strategy, samples, tasks))
    return host_facts(), rows, index_seconds


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--tasks", type=Path, default=samples_dir())
    parser.add_argument("--out", type=Path, default=repo_root() / "docs" / "miners.md")
    parser.add_argument("--rounds", type=int, default=4)
    args = parser.parse_args(argv)
    facts, rows, index_seconds = run(args.tasks, args.rounds)
    text = render_doc(facts, rows, index_seconds, args.rounds)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(text)
    secrets = sum(1 for row in rows if row.secret_match)
    print(f"wrote {args.out} ({len(rows)} rows, {secrets} equal to secret.c)")
    return 1 if secrets else 0


if __name__ == "__main__":
    raise SystemExit(main())
