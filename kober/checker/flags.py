"""Season 1 compiler flags. Changing anything here changes the manifest hash."""

from __future__ import annotations

# Paths as seen inside the sandbox.
SANDBOX_INCLUDE = "/kober/include"
SANDBOX_WORK = "/work"
SOURCE_NAME = "src.c"
CONTEXT_HEADER_NAME = "context.h"

OPT_TIERS = {
    "O0": ["-O0"],
    "O1": ["-O1"],
    "O2": ["-O2"],
    "Os": ["-Os"],
}

# Every flag is explicit, so nothing depends on distro spec-file defaults
# (Debian's GCC defaults to PIE, for example).
FIXED_FLAGS = [
    "-std=c11",
    "-nostdinc",
    "-isystem",
    SANDBOX_INCLUDE,
    "-march=x86-64",
    "-mtune=generic",
    # Position-dependent code (Debian's gcc-13 defaults to PIE): indexed data
    # references are absolute R_X86_64_32S, the rest PC32, calls PLT32, and
    # nothing goes through the GOT.
    "-fno-pie",
    # One section per function and per data object: a symbol's bytes are its
    # whole section, and each referenced rodata object is its own section.
    "-ffunction-sections",
    "-fdata-sections",
    # Keep each function in one contiguous body; no `fn.cold` split into
    # .text.unlikely that would sit outside the compared bytes.
    "-fno-reorder-blocks-and-partition",
    # String literals and FP constants go to mergeable sections at every tier
    # (GCC only does this from -O1 by default), so each one is a separately
    # addressable object the checker can compare by content even at -O0.
    "-fmerge-constants",
    # Hardening that some distros switch on by default; off and explicit.
    "-fno-stack-protector",
    "-fno-stack-clash-protection",
    "-fcf-protection=none",
    # No .eh_frame, no debug info, no .comment: nothing path- or
    # version-dependent in the object.
    "-fno-asynchronous-unwind-tables",
    "-fno-unwind-tables",
    "-g0",
    "-fno-ident",
    # __DATE__, __TIME__ and __TIMESTAMP__, also built by token pasting, are
    # compile errors, so a verdict can never depend on the validator's clock.
    # GCC skips the check inside system headers; the raw scan bans the
    # linemarkers that could declare one.
    "-Werror=date-time",
]


def compile_flags(tier: str) -> list[str]:
    if tier not in OPT_TIERS:
        raise ValueError(f"unknown flags tier {tier!r}; Season 1 tiers: {', '.join(OPT_TIERS)}")
    return ["-c", *OPT_TIERS[tier], *FIXED_FLAGS]


def normalize_tier(tier: str) -> str:
    """Accept 'O2', '-O2' or 'o2' style spellings."""
    t = tier.lstrip("-")
    if t[:1] in "oO":
        t = "O" + t[1:]
    return t
