"""KoberChecker: the Season's real checker (kober.checker) behind the validator's Checker seam.

It needs the pinned x86-64 GCC 13 toolchain, so it only constructs on a Season host.
Validator-side faults (no toolchain, an unusable target object) are raised, never
returned as a miner's zero: the validator records a raised check as NOT_JUDGED.
"""

from __future__ import annotations

import base64

from kober import checker as kc

from .interfaces import JUDGED, NOT_JUDGED, Task, Verdict


class KoberChecker:
    dev_only = False

    def __init__(self) -> None:
        # Raises ToolchainError on a host without the pinned toolchain.
        self.version = kc.checker_version()

    def check(self, task: Task, source: str) -> Verdict:
        req = task.request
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
