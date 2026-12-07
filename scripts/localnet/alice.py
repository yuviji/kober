"""Act as //Alice on the LOCALNET only: sudo AdminUtils calls and funding transfers.

Localnet genesis makes the public dev account //Alice the sudo key and gives
it 1,000,000 TAO. The key is derived from the //Alice URI at runtime; no seed
is stored anywhere. Refuses any endpoint that is not a loopback websocket to a
dev chain (sudo //Alice, genesis neither testnet's nor finney's).

Usage:
  python alice.py <endpoint> sudo <admin_utils_fn> key=value [key=value ...]
  python alice.py <endpoint> transfer <dest_ss58> <amount_tao>
e.g.
  python alice.py ws://127.0.0.1:9944 sudo sudo_set_tempo netuid=2 tempo=360
  python alice.py ws://127.0.0.1:9944 transfer 5F...xyz 100
"""

from __future__ import annotations

import asyncio
import sys

import bittensor as bt
from bittensor.keyfiles import Keypair
from kober_subnet.dev import NotLocalnet, require_dev_chain


def _parse(value: str):
    if value.lower() in ("true", "false"):
        return value.lower() == "true"
    try:
        return int(value)
    except ValueError:
        return value


async def sudo(client: bt.Client, alice: Keypair, fn: str, kwargs: dict) -> bt.ExtrinsicResult:
    inner = await client.compose(getattr(bt.calls.AdminUtils, fn)(**kwargs))
    return await client.submit_call(bt.calls.Sudo.sudo(call=inner), alice)


async def main(endpoint: str, action: str, rest: list[str]) -> None:
    alice = Keypair.create_from_uri("//Alice")
    async with bt.Client(endpoint, fallback_endpoints=[], archive_endpoints=[]) as client:
        try:
            await require_dev_chain(client, endpoint, "acting as //Alice")
        except NotLocalnet as e:
            raise SystemExit(str(e)) from None
        if action == "sudo":
            fn, kwargs = rest[0], {k: _parse(v) for k, v in (a.split("=", 1) for a in rest[1:])}
            result = await sudo(client, alice, fn, kwargs)
            label = f"{fn} {kwargs}"
        elif action == "transfer":
            dest, amount = rest
            result = await client.execute(bt.Transfer(dest_ss58=dest, amount_tao=float(amount)), alice)
            label = f"transfer {amount} TAO to {dest}"
        else:
            raise SystemExit(__doc__)
        print(f"{label}: success={result.success} {result.message or ''}".rstrip())
        if not result.success:
            raise SystemExit(1)


if __name__ == "__main__":
    if len(sys.argv) < 4:
        raise SystemExit(__doc__)
    asyncio.run(main(sys.argv[1], sys.argv[2], sys.argv[3:]))
