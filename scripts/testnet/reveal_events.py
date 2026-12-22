"""Read-only chain evidence for one scored round on NetUID 691: both validators' timelocked weight commits, the epoch
step after them, and the chain's own reveals.

    cd subnet && uv run python ../scripts/testnet/reveal_events.py --round 277 \
        --commit 2:8713720-0006 --commit 3:8713721-0007 [--wait] [--out ../logs/testnet-run/reveal-277.json]

--wait polls until every commit is revealed. Without it a round that is still timelocked is reported as pending, with
its drand reveal round. Nothing is signed or sent.
"""

from __future__ import annotations

import argparse
import asyncio
import hashlib
import json
from pathlib import Path

import bittensor as bt

NETUID = 691
LOOKAHEAD = 40  # blocks after the epoch step in which a reveal is looked for


def value(e) -> dict:
    return e.value if hasattr(e, "value") else e


async def commit_evidence(sub, uid: int, ext: str) -> dict:
    block, index = (int(x) for x in ext.split("-"))
    block_hash = await sub.block_hash(block)
    out = {"uid": uid, "extrinsic": ext, "block": block, "block_hash": block_hash}
    for e in map(value, await sub.events(block_hash)):
        if e["extrinsic_idx"] == index and e["event_id"] == "TimelockedWeightsCommitted":
            hotkey, netuid, commit_hash, reveal_round = e["attributes"]
            assert netuid == NETUID
            out.update(hotkey=hotkey, commit_hash=commit_hash, reveal_round=reveal_round)
        elif e["extrinsic_idx"] == index and e["event_id"] == "ExtrinsicSuccess":
            out["success"] = True
    raw = (await sub.raw.rpc_request("chain_getBlock", [block_hash]))["result"]["block"]["extrinsics"][index]
    out["extrinsic_hash"] = "0x" + hashlib.blake2b(bytes.fromhex(raw[2:]), digest_size=32).hexdigest()
    if "hotkey" not in out:
        raise SystemExit(f"{ext} holds no TimelockedWeightsCommitted event for NetUID {NETUID}")
    return out


async def evidence(c: bt.Client, round_: int, commits: list[tuple[int, str]]) -> dict:
    sub = c._substrate
    rows = [await commit_evidence(sub, uid, ext) for uid, ext in commits]
    uid_of = {r["hotkey"]: r["uid"] for r in rows}
    head = await c.block()
    out = {"network": "test", "netuid": NETUID, "round": round_, "checked_at_block": head, "commits": rows,
           "epoch_step_block": None, "reveals": {}, "revealed": False}
    start = max(r["block"] for r in rows) + 1
    step = None
    for b in range(await first_step_candidate(c, start), head + 1):
        if step is not None and (b > step + LOOKAHEAD or len(out["reveals"]) == len(rows)):
            break
        for e in map(value, await sub.events(await sub.block_hash(b))):
            if e["event_id"] == "IncentiveAlphaEmittedToMiners" and e["attributes"]["netuid"] == NETUID and step is None:
                step = out["epoch_step_block"] = b
                out["epoch_step_block_hash"] = await sub.block_hash(b)
                out["miner_emissions_rao_alpha"] = e["attributes"]["emissions"]
            elif e["event_id"] == "TimelockedWeightsRevealed" and e["attributes"][0] == NETUID:
                uid = uid_of.get(e["attributes"][1])
                if uid is not None and b > start:
                    out["reveals"][str(uid)] = {"block": b, "block_hash": await sub.block_hash(b)}
    out["revealed"] = len(out["reveals"]) == len(rows)
    if out["revealed"]:
        out["weights"] = {str(r["uid"]): [list(x) for x in await c.query(("SubtensorModule", "Weights"), [NETUID, r["uid"]])]
                          for r in rows}
    for name in ("Incentive", "Dividends", "Emission", "LastUpdate"):
        out[name.lower()] = [int(x) for x in await c.query(("SubtensorModule", name), [NETUID])]
    return out


async def first_step_candidate(c: bt.Client, start: int) -> int:
    """The first block at or after `start` that can hold the epoch step, so a wait does not scan the whole epoch."""
    s = await c.read("epoch_status", netuid=NETUID)
    last = s["last_epoch_block"]
    while last - s["tempo"] >= start:
        last -= s["tempo"]
    return last if last >= start else s["block"]


async def run(a: argparse.Namespace) -> None:
    commits = [(int(u), e) for u, e in (x.split(":", 1) for x in a.commit)]
    async with bt.Client("test") as c:
        while True:
            out = await evidence(c, a.round, commits)
            if out["revealed"] or not a.wait:
                break
            s = await c.read("epoch_status", netuid=NETUID)
            await asyncio.sleep(min(max(s["blocks_remaining"], 1) * 12, 300) if out["epoch_step_block"] is None else 12)
    text = json.dumps(out, indent=1) + "\n"
    if a.out:
        a.out.write_text(text)
    print(text)


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--round", type=int, required=True)
    p.add_argument("--commit", action="append", required=True, metavar="UID:BLOCK-INDEX")
    p.add_argument("--wait", action="store_true")
    p.add_argument("--out", type=Path)
    asyncio.run(run(p.parse_args()))


if __name__ == "__main__":
    main()
