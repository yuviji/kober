"""Allow-list, then sandboxed compile (proposal 4.2 steps 1 and 2)."""

from __future__ import annotations

from dataclasses import dataclass

from kober.checker import allowlist
from kober.checker.flags import CONTEXT_HEADER_NAME, SOURCE_NAME, compile_flags, normalize_tier
from kober.checker.sandbox import DEFAULT_LIMITS, Limits, RunResult, run_gcc

OBJECT_NAME = "out.o"
PREPROCESSED_NAME = "pp.i"
DEPS_NAME = "deps.d"
# Diagnostics only; these do not change generated code.
_DIAGNOSTIC_FLAGS = ["-fmax-errors=20"]


@dataclass(frozen=True)
class CompileResult:
    obj: bytes | None
    reject_reason: str | None
    stderr: str = ""

    @property
    def ok(self) -> bool:
        return self.obj is not None


def _failure_reason(run: RunResult, stage: str) -> str:
    """Map a failed run to a stable code. Limits are checked before plain errors."""
    err = run.stderr
    if run.timed_out:
        return "limit_wallclock"
    if "out of memory" in err or "virtual memory exhausted" in err or "Cannot allocate memory" in err:
        return "limit_memory"
    if "File size limit exceeded" in err or "File too large" in err or "signal 25" in err:
        return "limit_output"
    if "CPU time limit exceeded" in err or "signal 24" in err:
        return "limit_cpu"
    if "signal terminated program" in err or run.returncode < 0:
        return "limit_killed"
    return f"{stage}_error"


def compile_source(
    source: str,
    flags_tier: str,
    context_header: str | None = None,
    limits: Limits = DEFAULT_LIMITS,
) -> CompileResult:
    """Check ``source`` against the allow-list and compile it with the pinned toolchain.

    Returns the relocatable object bytes, or a reject reason. Never runs the result.
    """
    tier = normalize_tier(flags_tier)
    flags = compile_flags(tier)

    reason = allowlist.check_text(source)
    if reason is None and context_header is not None:
        reason = allowlist.check_text(context_header, what="context_header")
    if reason:
        return CompileResult(None, reason)

    files = {SOURCE_NAME: source}
    if context_header is not None:
        files[CONTEXT_HEADER_NAME] = context_header

    # Preprocess first, inside the sandbox and its limits, so a macro bomb
    # never reaches libclang in this process.
    pp_args = [a for a in flags if a != "-c"]
    pp = run_gcc(
        [*pp_args, *_DIAGNOSTIC_FLAGS, "-E", "-P", "-MD", "-MF", DEPS_NAME, "-o", PREPROCESSED_NAME, SOURCE_NAME],
        files,
        [PREPROCESSED_NAME, DEPS_NAME],
        limits,
    )
    if pp.returncode != 0 or PREPROCESSED_NAME not in pp.outputs:
        code = _failure_reason(pp, "preprocess")
        if code == "preprocess_error":
            # Name the banned construct if there is one (a missing banned
            # include fails here before any scan would see it).
            code = allowlist.scan_raw(source, context_header) or code
        return CompileResult(None, code, pp.stderr)

    reason = (
        allowlist.scan_raw(source, context_header)
        or allowlist.check_dependencies(pp.outputs.get(DEPS_NAME, b"").decode(), context_header is not None)
        or allowlist.scan_preprocessed(pp.outputs[PREPROCESSED_NAME].decode("utf-8", errors="replace"))
    )
    if reason:
        return CompileResult(None, reason, pp.stderr)

    cc = run_gcc([*flags, *_DIAGNOSTIC_FLAGS, "-o", OBJECT_NAME, SOURCE_NAME], files, [OBJECT_NAME], limits)
    if cc.returncode != 0 or OBJECT_NAME not in cc.outputs:
        return CompileResult(None, _failure_reason(cc, "compile"), cc.stderr)
    return CompileResult(cc.outputs[OBJECT_NAME], None, cc.stderr)
