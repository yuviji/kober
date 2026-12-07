"""The Kober checker: allow-list, sandboxed compile, ELF compare, fuzzy score, verdict.

Public API (other components code against exactly these names):

    compile_source(source, flags_tier, context_header=None) -> CompileResult
    compile_target(source, flags_tier, context_header=None) -> CompileResult
    compile_flags(flags_tier) -> list[str]
    extract(obj_bytes, symbol, max_code_bytes=None) -> FunctionImage
    check(target_obj, symbol, source, flags_tier, context_header=None, task_id="", hotkey="") -> Verdict
    Verdict.judged  (False: the host stopped the check; never publish it as a record)
    similarity(a, b) -> float
"""

from kober.checker.compare import Verdict, check, checker_version, similarity
from kober.checker.compile import MAX_TARGET_PREPROCESSED_BYTES, CompileResult, compile_source, compile_target
from kober.checker.elf import ExtractError, FunctionImage, Reloc, extract
from kober.checker.flags import OPT_TIERS, compile_flags
from kober.checker.sandbox import HostFault, Limits
from kober.checker.toolchain import TOOLCHAIN_ID, ToolchainError

__all__ = [
    "MAX_TARGET_PREPROCESSED_BYTES",
    "OPT_TIERS",
    "TOOLCHAIN_ID",
    "CompileResult",
    "ExtractError",
    "FunctionImage",
    "HostFault",
    "Limits",
    "Reloc",
    "ToolchainError",
    "Verdict",
    "check",
    "checker_version",
    "compile_flags",
    "compile_source",
    "compile_target",
    "extract",
    "similarity",
]
