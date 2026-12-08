"""KoberChecker: the Season's real checker (kober.checker) behind the validator's Checker seam.

It needs the pinned x86-64 GCC 13 toolchain, so it only constructs on a Season host.
Validator-side faults (no toolchain, an unusable target object) are raised, never
returned as a miner's zero: the validator records a raised check as NOT_JUDGED.
"""

from __future__ import annotations

import base64
import sys

from kober import checker as kc
from kober.checker import flags as kflags
from kober.checker import toolchain

from .interfaces import JUDGED, NOT_JUDGED, Task, Verdict


PROBE_SYMBOL = "kober_probe"
PROBE_SOURCE = "int kober_probe(int x) { return x * 3 + 1; }\n"
PROBE_TIER = "O2"


def _is_linux() -> bool:
    return sys.platform == "linux"


class KoberChecker:
    dev_only = False

    def __init__(self) -> None:
        """Refuse (ToolchainError) unless this host can compile: Linux, the toolchain fetched and
        verified now rather than mid-round, and a probe function that checks exact against itself."""
        if not _is_linux():
            raise kc.ToolchainError(f"the Season checker runs on x86-64 Linux, not {sys.platform}")
        toolchain.root_dir()
        self.version = kc.checker_version()
        try:
            built = kc.compile_target(PROBE_SOURCE, PROBE_TIER)
            if not built.ok:
                raise kc.ToolchainError(f"the probe function does not compile here ({built.reject_reason}): {built.stderr[:200]}")
            v = kc.check(built.obj, PROBE_SYMBOL, PROBE_SOURCE, PROBE_TIER, task_id="probe")
        except kc.HostFault as e:
            raise kc.ToolchainError(f"the sandbox cannot run the probe here ({e}); see docs/testnet.md") from e
        if not (v.judged and v.exact):
            raise kc.ToolchainError(f"the probe function did not check exact against itself (judged={v.judged}, reject={v.reject_reason})")

    def check(self, task: Task, source: str) -> Verdict:
        req = task.request
        expected = kc.compile_flags(kflags.normalize_tier(req.tier))
        if list(req.flags) != expected:
            raise kc.ToolchainError(
                f"task {task.task_id} advertises flags {list(req.flags)} but the Season flags for {req.tier} are {expected}"
            )
        v = kc.check(
            base64.b64decode(req.object_b64),  # target images are cached by kober.checker
            req.symbol,
            source,
            req.tier,
            context_header=req.context_header,
            task_id=task.task_id,
        )
        status = JUDGED if v.judged else NOT_JUDGED
        return Verdict(v.exact, v.m, v.reject_reason, v.checker_version, status)
