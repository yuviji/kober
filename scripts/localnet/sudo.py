"""Run one AdminUtils call as chain sudo on the LOCALNET only.

Localnet genesis makes the public dev account //Alice the sudo key. This is
how we set root-only knobs (tempo outside owner bounds, stake threshold,
admin freeze window) that a subnet owner cannot set on testnet.

Usage: python sudo.py <endpoint> <admin_utils_fn> key=value [key=value ...]
  e.g. python sudo.py ws://127.0.0.1:9944 sudo_set_tempo netuid=2 tempo=360
"""

from __future__ import annotations

import asyncio
import sys

import bittensor as bt
from bittensor.keyfiles import Keypair


def _parse(value: str):
    if value.lower() in ("true", "false"):
        return value.lower() == "true"
    try:
        return int(value)
    except ValueError:
        return value


async def main(endpoint: str, fn: str, kwargs: dict) -> None:
    if not endpoint.startswith(("ws://127.0.0.1", "ws://localhost")):
        raise SystemExit("refusing to send sudo calls anywhere but a local chain")
    alice = Keypair.create_from_uri("//Alice")
    async with bt.Client(endpoint) as client:
        inner = await client.compose(getattr(bt.calls.AdminUtils, fn)(**kwargs))
        result = await client.submit_call(bt.calls.Sudo.sudo(call=inner), alice)
        print(f"{fn} {kwargs}: success={result.success} {result.message or ''}".rstrip())
        if not result.success:
            raise SystemExit(1)


if __name__ == "__main__":
    if len(sys.argv) < 3:
        raise SystemExit(__doc__)
    args = dict(a.split("=", 1) for a in sys.argv[3:])
    asyncio.run(main(sys.argv[1], sys.argv[2], {k: _parse(v) for k, v in args.items()}))
