"""Relay probe: sign a task batch and a poll as a miner (kober-local-miner1) and send them to another miner.

miner1 holds a validator permit and a growing stake, and serves an axon (it is a
miner); it must be refused (403) whatever its stake. The probe then prints who
the caller gate trusts as the chain stands, and who it would trust if miner1
had just set weights, with and without its axon: a second hotkey with no axon
and enough stake passes the gate (docs/attacks.md, "relay through a second
staked hotkey").
Localnet only. Usage: python relay_probe.py [endpoint] [netuid]
"""

import asyncio
import json
import sys
from types import SimpleNamespace

import aiohttp
import bittensor as bt
from kober_subnet.miner import CallerPolicy, max_validators, trusted_validators

TASKS = "/kober/v1/tasks"
ANSWERS = "/kober/v1/answers"
FIELDS = ("hotkey", "validator_permit", "alpha_stake", "axon", "last_update")


def short(hotkeys) -> list[str]:
    return sorted(h[:8] for h in hotkeys)


async def main(endpoint: str, netuid: int) -> None:
    sender = bt.Wallet("kober-local-miner1", "default")
    target = bt.Wallet("kober-local-miner2", "default").hotkey.ss58_address
    async with bt.Client(endpoint, fallback_endpoints=[], archive_endpoints=[]) as client:
        mg = await client.subnets.metagraph(netuid, commitments=False)
        status = await client.read("epoch_status", netuid=netuid)
        cap = await max_validators(client, netuid)
    for n in mg.neurons:
        print(n.uid, n.hotkey[:8], "permit", n.validator_permit, "alpha", round(n.alpha_stake.alpha, 2),
              "axon", n.axon, "last_update", n.last_update)

    axon = mg.by_hotkey(target).axon
    task = {"task_id": "deadbeef", "round": 1, "object_b64": "AA==", "symbol": "f", "tier": "O0", "flags": [],
            "context_header": "", "deadline_block": 1}
    calls = ((TASKS, json.dumps({"tasks": [task]}).encode()), (ANSWERS, b'{"task_ids": ["deadbeef"]}'))
    async with aiohttp.ClientSession() as s:
        for path, body in calls:
            headers = bt.http_auth.sign(sender, method="POST", path=path, body=body, receiver_ss58=target)
            async with s.post(f"http://{axon}{path}", data=body, headers=headers) as r:
                print(f"miner1 -> {path}", r.status, (await r.text())[:160])

    policy, block, tempo = CallerPolicy(), status["block"], status["tempo"]
    m1 = sender.hotkey.ss58_address

    def as_if(**changes):
        return [SimpleNamespace(**{**{k: getattr(n, k) for k in FIELDS}, **(changes if n.hotkey == m1 else {})})
                for n in mg.neurons]

    print(f"policy {policy}, MaxAllowedValidators {cap}, block {block}, tempo {tempo}")
    print("trusted as on chain:", short(trusted_validators(mg.neurons, block, tempo, policy, cap)))
    print("miner1 if it had set weights just now (axon kept):",
          short(trusted_validators(as_if(last_update=block), block, tempo, policy, cap)))
    print("miner1 if it also dropped its axon:",
          short(trusted_validators(as_if(last_update=block, axon=None), block, tempo, policy, cap)))


if __name__ == "__main__":
    asyncio.run(main(sys.argv[1] if len(sys.argv) > 1 else "ws://127.0.0.1:9944", int(sys.argv[2]) if len(sys.argv) > 2 else 2))
