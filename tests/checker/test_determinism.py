"""Two runs, or two validators, must produce byte-identical results."""

from __future__ import annotations

import json
import statistics
import time

from helpers import build

from kober.checker import TOOLCHAIN_ID, Verdict, check, checker_version

SRC = """
#include <stdint.h>
uint32_t crc_step(uint32_t crc, const uint8_t *p, int n)
{
    while (n-- > 0) {
        crc ^= *p++;
        for (int k = 0; k < 8; k++)
            crc = (crc >> 1) ^ (0xEDB88320u & -(crc & 1));
    }
    return crc;
}
"""
NEAR = SRC.replace("0xEDB88320u", "0x82F63B78u")


def test_compile_is_deterministic():
    assert build(SRC) == build(SRC)


def test_verdict_json_is_byte_identical_across_runs():
    target = build(SRC)
    for candidate in (SRC, NEAR, 'int crc_step(void) { __asm__("nop"); return 0; }'):
        first = check(target, "crc_step", candidate, "O2", task_id="t-1", hotkey="5F3sa2TJ")
        second = check(target, "crc_step", candidate, "O2", task_id="t-1", hotkey="5F3sa2TJ")
        assert first.to_json() == second.to_json()
        assert Verdict.from_json(first.to_json()) == first


def test_verdict_json_shape():
    verdict = check(build(SRC), "crc_step", NEAR, "O2", task_id="t-1", hotkey="hk")
    text = verdict.to_json()
    assert text.startswith('{"checker_version":')
    assert " " not in text.replace(checker_version(), "")
    assert verdict.judged
    assert sorted(json.loads(text)) == sorted(["task_id", "hotkey", "exact", "m", "reject_reason", "checker_version"])
    assert TOOLCHAIN_ID in verdict.checker_version
    assert len(repr(verdict.m).split(".")[1]) <= 6


def test_single_function_check_time(record_property):
    target = build(SRC)
    times = []
    for _ in range(9):
        start = time.perf_counter()
        check(target, "crc_step", SRC, "O2")
        times.append(time.perf_counter() - start)
    median = statistics.median(times)
    record_property("median_check_seconds", median)
    print(f"\nmedian single-function check: {median * 1000:.0f} ms (n=9, min {min(times) * 1000:.0f} ms)")
    assert median < 5.0
