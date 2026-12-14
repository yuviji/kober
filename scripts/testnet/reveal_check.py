"""Read-only: has the chain revealed the timelocked weight commits for an epoch on NetUID 691?"""
import asyncio, json, sys
import bittensor as bt

EPOCH = int(sys.argv[1]) if len(sys.argv) > 1 else 122


async def main():
    async with bt.Client("test") as c:
        block = await c.block()
        r = await c.query_map(("SubtensorModule", "TimelockedWeightCommits"), [691])
        pending = {int(k): [(x[0], x[1], x[3]) for x in v] for k, v in (r.items() if hasattr(r, "items") else r)}
        out = {"block": block, "pending_epochs": {k: v for k, v in pending.items()},
               "epoch_pending": EPOCH in pending,
               "last_step": await c.query(("SubtensorModule", "LastMechansimStepBlock"), [691]),
               "weights": {u: await c.query(("SubtensorModule", "Weights"), [691, u]) for u in (2, 3)},
               "last_update": await c.query(("SubtensorModule", "LastUpdate"), [691]),
               "incentive": await c.query(("SubtensorModule", "Incentive"), [691]),
               "emission": await c.query(("SubtensorModule", "Emission"), [691]),
               "dividends": await c.query(("SubtensorModule", "Dividends"), [691])}
        print(json.dumps(out, default=str))


asyncio.run(main())
