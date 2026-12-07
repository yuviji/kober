"""Allow-list, then sandboxed compile (proposal 4.2 steps 1 and 2)."""

from __future__ import annotations

from dataclasses import dataclass

from kober.checker import allowlist
from kober.checker.flags import CONTEXT_HEADER_NAME, SOURCE_NAME, compile_flags, normalize_tier
from kober.checker.sandbox import DEFAULT_LIMITS, Limits, RunResult, run_gcc

# Legitimate preprocessing takes milliseconds; 2 s of CPU is a 1000x margin.
# Output past the preprocessed cap stops cpp at once (SIGXFSZ), so a macro
# bomb costs at most this much before it is the reject preprocessed_too_large.
PREPROCESS_LIMITS = Limits(
    cpu_seconds=2,
    wall_seconds=10.0,
    output_bytes=allowlist.MAX_PREPROCESSED_BYTES + 1,
)
# Task targets must preprocess to at most half the candidate cap, so an honest
# candidate always has 2x headroom.
MAX_TARGET_PREPROCESSED_BYTES = allowlist.MAX_PREPROCESSED_BYTES // 2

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
    preprocessed_bytes: int = 0

    @property
    def ok(self) -> bool:
        return self.obj is not None


def _failure_reason(run: RunResult, stage: str) -> str:
    """Map a failed run to a stable code. Limits are checked before plain errors."""
    err = run.stderr
    if "out of memory" in err or "virtual memory exhausted" in err or "Cannot allocate memory" in err:
        return "limit_memory"
    if "File size limit exceeded" in err or "File too large" in err or "signal 25" in err:
        return "limit_output"
    if "CPU time limit exceeded" in err or "signal 24" in err:
        return "limit_cpu"
    if "signal terminated program" in err or run.returncode < 0:
        return "limit_killed"
    if "[-Werror=date-time]" in err:
        return "banned_macro:date_time"
    return f"{stage}_error"


def compile_source(
    source: str,
    flags_tier: str,
    context_header: str | None = None,
    limits: Limits = DEFAULT_LIMITS,
    preprocess_limits: Limits = PREPROCESS_LIMITS,
) -> CompileResult:
    """Check ``source`` against the allow-list and compile it with the pinned toolchain.

    Returns the relocatable object bytes, or a reject reason. Never runs the
    result. Raises ``HostFault`` if the host fails the run (see sandbox.py).
    """
    tier = normalize_tier(flags_tier)
    flags = compile_flags(tier)

    reason = (
        allowlist.check_text(source)
        or (context_header is not None and allowlist.check_text(context_header, what="context_header"))
        or allowlist.scan_raw(source, context_header)
    )
    if reason:
        return CompileResult(None, reason)

    files = {SOURCE_NAME: source}
    if context_header is not None:
        files[CONTEXT_HEADER_NAME] = context_header

    # Macro expansion happens only here, inside the sandbox and its limits.
    pp_args = [a for a in flags if a != "-c"]
    pp = run_gcc(
        [*pp_args, *_DIAGNOSTIC_FLAGS, "-E", "-P", "-MD", "-MF", DEPS_NAME, "-o", PREPROCESSED_NAME, SOURCE_NAME],
        files,
        [PREPROCESSED_NAME, DEPS_NAME],
        preprocess_limits,
    )
    if pp.returncode != 0 or PREPROCESSED_NAME not in pp.outputs:
        reason = _failure_reason(pp, "preprocess")
        # Only pp.i can grow past the output limit, which sits at the preprocessed cap.
        return CompileResult(None, "preprocessed_too_large" if reason == "limit_output" else reason, pp.stderr)

    preprocessed = pp.outputs[PREPROCESSED_NAME]
    reason = allowlist.check_dependencies(
        pp.outputs.get(DEPS_NAME, b"").decode(), context_header is not None
    ) or allowlist.scan_preprocessed(preprocessed.decode("utf-8", errors="replace"))
    if reason:
        return CompileResult(None, reason, pp.stderr, len(preprocessed))

    cc = run_gcc([*flags, *_DIAGNOSTIC_FLAGS, "-o", OBJECT_NAME, SOURCE_NAME], files, [OBJECT_NAME], limits)
    if cc.returncode != 0 or OBJECT_NAME not in cc.outputs:
        return CompileResult(None, _failure_reason(cc, "compile"), cc.stderr, len(preprocessed))
    return CompileResult(cc.outputs[OBJECT_NAME], None, cc.stderr, len(preprocessed))


def compile_target(source: str, flags_tier: str, context_header: str | None = None) -> CompileResult:
    """``compile_source`` for task targets, which must also preprocess to at most 32 KiB.

    The task generator should build every target through this, so an honest
    candidate of the same size has 2x headroom under the 64 KiB candidate cap.
    A larger target comes back with the reason ``target_too_large``.
    """
    result = compile_source(source, flags_tier, context_header)
    if result.ok and result.preprocessed_bytes > MAX_TARGET_PREPROCESSED_BYTES:
        return CompileResult(None, "target_too_large", result.stderr, result.preprocessed_bytes)
    return result
