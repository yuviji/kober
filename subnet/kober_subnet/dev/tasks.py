"""DevTaskSource: a tiny, hand-written task family for the localnet loop.

Eight small C functions with integer constants drawn per task from
H(seed || hotkey || tempo || index), so every miner gets different object
bytes each tempo and every task is a real GCC 13 compile. This is NOT the
Proving Ground generator (kober.taskgen): the template grammar is public and
tiny, so anyone holding the seed (or enumerating the constants) inverts it.
It exists to drive the validator end to end until taskgen lands.
"""

from __future__ import annotations

import base64
import hashlib
from dataclasses import dataclass

from ..config import SEASON_1, SeasonConfig
from ..interfaces import Task
from ..protocol import TaskRequest
from . import require_local
from .gcc import CONTEXT_HEADER, compile_c, extract_function, flags_for

DEV_SEED = b"kober-dev-seed-v1"  # public on purpose: dev tasks are not secret

DEV_CONTEXT = "struct kp { int a; int b; };\n"
MAX_ATTEMPTS = 8  # re-draws per task slot before giving up on the instruction gate


@dataclass(frozen=True)
class Template:
    name: str
    body: str  # str.format with {name} and k0..k3
    ranges: tuple[tuple[int, int], ...]  # inclusive bounds for k0, k1, ...


TEMPLATES: tuple[Template, ...] = (
    Template(
        "rolling_hash",
        "unsigned {name}(const unsigned char *p, unsigned long n)\n{{\n"
        "    unsigned h = {k0}u;\n"
        "    for (unsigned long i = 0; i < n; i++)\n"
        "        h = h * {k1}u + p[i];\n"
        "    return h;\n}}\n",
        ((1, 5000), (3, 257)),
    ),
    Template(
        "clamp_mix",
        "int {name}(int a, int b)\n{{\n"
        "    int s = a + b * {k0};\n"
        "    if (s > {k1})\n        return {k1};\n"
        "    if (s < -{k1})\n        return -{k1};\n"
        "    return s ^ {k2};\n}}\n",
        ((2, 40), (100, 9000), (1, 255)),
    ),
    Template(
        "pair_sum",
        '#include "' + CONTEXT_HEADER + '"\n\n'
        "long {name}(const struct kp *v, int n)\n{{\n"
        "    long t = 0;\n"
        "    for (int i = 0; i < n; i++)\n"
        "        t += v[i].a * {k0} - v[i].b;\n"
        "    return t >> {k1};\n}}\n",
        ((2, 60), (1, 7)),
    ),
    Template(
        "weighted_popcount",
        "int {name}(unsigned long x)\n{{\n"
        "    int c = 0;\n"
        "    while (x) {{\n        x &= x - 1;\n        c += {k0};\n    }}\n"
        "    return c - {k1};\n}}\n",
        ((2, 30), (1, 99)),
    ),
    Template(
        "find_shifted",
        "int {name}(const int *a, int n, int key)\n{{\n"
        "    for (int i = 0; i < n; i++)\n"
        "        if (a[i] == key + {k0})\n            return i * {k1};\n"
        "    return -{k2};\n}}\n",
        ((1, 500), (2, 9), (1, 64)),
    ),
    Template(
        "mod_pow",
        "unsigned {name}(unsigned b, unsigned e)\n{{\n"
        "    unsigned r = 1;\n"
        "    b %= {k0}u;\n"
        "    while (e) {{\n"
        "        if (e & 1)\n            r = r * b % {k0}u;\n"
        "        b = b * b % {k0}u;\n"
        "        e >>= 1;\n    }}\n"
        "    return r;\n}}\n",
        ((1009, 65521),),
    ),
    Template(
        "count_range",
        "int {name}(const char *s)\n{{\n"
        "    int n = 0;\n"
        "    for (; *s; s++)\n"
        "        if (*s >= 'a' && *s <= 'a' + {k0})\n            n += {k1};\n"
        "    return n;\n}}\n",
        ((3, 25), (1, 12)),
    ),
    Template(
        "op_switch",
        "int {name}(int op, int x)\n{{\n"
        "    switch (op) {{\n"
        "    case 0:\n        return x + {k0};\n"
        "    case 1:\n        return x * {k1};\n"
        "    case 2:\n        return x ^ {k2};\n"
        "    case 3:\n        return (x << 3) - {k3};\n"
        "    default:\n        return -1;\n    }}\n}}\n",
        ((1, 999), (3, 97), (1, 4095), (1, 77)),
    ),
)


def _digest(*parts: bytes) -> bytes:
    h = hashlib.sha256()
    for p in parts:
        h.update(len(p).to_bytes(4, "big"))
        h.update(p)
    return h.digest()


def render(template: Template, symbol: str, ks: tuple[int, ...]) -> str:
    return template.body.format(name=symbol, **{f"k{i}": k for i, k in enumerate(ks)})


def derive(seed: bytes, cfg: SeasonConfig, hotkey: str, tempo: int, index: int, attempt: int = 0):
    """Deterministic choice of template, tier, constants, symbol name and task id."""
    d = _digest(seed, hotkey.encode(), str(tempo).encode(), str(index).encode(), str(attempt).encode())
    template = TEMPLATES[d[0] % len(TEMPLATES)]
    tier = cfg.flag_tiers[d[1] % len(cfg.flag_tiers)]
    ks = tuple(
        lo + int.from_bytes(d[2 + 4 * i : 6 + 4 * i], "big") % (hi - lo + 1)
        for i, (lo, hi) in enumerate(template.ranges)
    )
    symbol = "fn_" + d[20:26].hex()
    task_id = d[26:32].hex() + f"{tempo:x}"
    return template, tier, ks, symbol, task_id


class DevTaskSource:
    """Per-(hotkey, tempo) batches of real GCC 13 compiles of the dev templates. Localnet only."""

    dev_only = True

    def __init__(self, network: str, seed: bytes = DEV_SEED, cfg: SeasonConfig = SEASON_1):
        require_local(network, "DevTaskSource")
        self.seed = seed
        self.cfg = cfg

    def task(self, hotkey: str, tempo: int, index: int) -> Task:
        for attempt in range(MAX_ATTEMPTS):
            template, tier, ks, symbol, task_id = derive(self.seed, self.cfg, hotkey, tempo, index, attempt)
            source = render(template, symbol, ks)
            obj = compile_c(source, tier, DEV_CONTEXT)
            image = extract_function(obj, symbol)
            if image.instruction_count < self.cfg.min_task_instructions:
                continue  # gate: too short to be worth paying for
            request = TaskRequest(
                task_id=task_id,
                round=tempo,
                object_b64=base64.b64encode(obj).decode(),
                symbol=symbol,
                tier=tier,
                flags=flags_for(tier),
                context_header=DEV_CONTEXT,
                deadline_block=0,  # stamped by the validator when it sends the task
            )
            return Task(request=request, instruction_count=image.instruction_count, source=source)
        raise RuntimeError(f"no task above the instruction gate for {hotkey} {tempo} {index}")

    def batch(self, hotkey: str, tempo: int) -> list[Task]:
        return [self.task(hotkey, tempo, i) for i in range(self.cfg.batch_size)]
