"""Relay probe: sign a task batch as a miner (kober-local-miner1) and send it to another miner.

miner1 holds a validator permit and a growing stake, and serves an axon (it is a
miner); it must be refused (403) whatever its stake.
Localnet only. Usage: python relay_probe.py [endpoint] [netuid]
"""

import asyncio
import sys

import aiohttp
import bittensor as bt

TASKS = "/kober/v1/tasks"


async def main(endpoint: str, netuid: int) -> None:
    sender = bt.Wallet("kober-local-miner1", "default")
    target = bt.Wallet("kober-local-miner2", "default").hotkey.ss58_address
    async with bt.Client(endpoint, fallback_endpoints=[], archive_endpoints=[]) as client:
        axon = (await client.subnets.metagraph(netuid, commitments=False)).by_hotkey(target).axon
    body = b'{"tasks": []}'
    headers = bt.http_auth.sign(sender, method="POST", path=TASKS, body=body, receiver_ss58=target)
    async with aiohttp.ClientSession() as s, s.post(f"http://{axon}{TASKS}", data=body, headers=headers) as r:
        print("miner1 -> miner2:", r.status, await r.text())


if __name__ == "__main__":
    asyncio.run(main(sys.argv[1] if len(sys.argv) > 1 else "ws://127.0.0.1:9944", int(sys.argv[2]) if len(sys.argv) > 2 else 2))
