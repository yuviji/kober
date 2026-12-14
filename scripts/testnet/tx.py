"""Testnet-only helper for NetUID 691: create hotkeys, burned-register, stake. Logs every tx to a JSONL file.

Never prints or stores mnemonics: hotkeys are created with on_mnemonic discarding the phrase.
Usage (from subnet/):
  uv run python ../scripts/testnet/tx.py new-hotkey NAME...
  uv run python ../scripts/testnet/tx.py register NAME...
  uv run python ../scripts/testnet/tx.py stake NAME TAO
"""
import asyncio, json, sys, time
from pathlib import Path
import bittensor as bt

NETWORK, NETUID, WALLET = "test", 691, "kober-test"
COLDKEY = "5Chdxn6vb4PRPNjfy3g1MkdCB2pWKv3V8aomXAwZv36web4b"
LOG = Path(__file__).resolve().parents[2] / "logs" / "testnet-run" / "tx.jsonl"


def record(row: dict) -> None:
    LOG.parent.mkdir(parents=True, exist_ok=True)
    with LOG.open("a") as f:
        f.write(json.dumps(row, default=str) + "\n")
    print(json.dumps(row, default=str))


def new_hotkey(names):
    for name in names:
        w = bt.Wallet(WALLET, name)
        if Path(w.hotkey_file.path if hasattr(w.hotkey_file, "path") else "").exists():
            print(f"{name}: exists")
            continue
        try:
            w.create_new_hotkey(n_words=12, use_password=False, overwrite=False, suppress=True,
                                on_mnemonic=lambda _m: None)
        except Exception as e:  # noqa: BLE001
            print(f"{name}: {type(e).__name__}: {str(e)[:200]}")
            continue
        print(f"{name}: {bt.Wallet(WALLET, name).hotkeypub.ss58_address}")


async def tx(intent_factory, names_or_args, kind):
    async with bt.Client(NETWORK) as client:
        for item in names_or_args:
            name, extra = item if isinstance(item, tuple) else (item, None)
            w = bt.Wallet(WALLET, name)
            hk = w.hotkeypub.ss58_address
            before = await client.balances.get(COLDKEY)
            block = await client.block()
            burn = await client.query(("SubtensorModule", "Burn"), [NETUID])
            intent = intent_factory(hk, extra)
            t0 = time.time()
            try:
                res = await client.execute(intent, w)
                ok, msg, xid, fee, err = res.success, res.message, res.extrinsic_id, res.fee, res.error
                data = res.data
            except Exception as e:  # noqa: BLE001
                ok, msg, xid, fee, err, data = False, f"{type(e).__name__}: {str(e)[:300]}", None, None, None, None
            after = await client.balances.get(COLDKEY)
            uid = None
            try:
                uid = await client.query(("SubtensorModule", "Uids"), [NETUID, hk])
            except Exception:  # noqa: BLE001
                pass
            record({"kind": kind, "hotkey_name": name, "hotkey": hk, "netuid": NETUID, "network": NETWORK,
                    "arg": extra, "block_before": block, "burn_before_rao": burn, "success": ok, "message": msg,
                    "extrinsic_id": xid, "fee": fee, "error": err, "data": data, "uid": uid,
                    "balance_before": str(before), "balance_after": str(after),
                    "cost_tao": float(before.tao - after.tao) if hasattr(before, "tao") else None,
                    "seconds": round(time.time() - t0, 1)})


def main():
    cmd, args = sys.argv[1], sys.argv[2:]
    if cmd == "new-hotkey":
        new_hotkey(args)
    elif cmd == "register":
        asyncio.run(tx(lambda hk, _x: bt.intents.REGISTRY["burned_register"](netuid=NETUID, hotkey_ss58=hk), args, "burned_register"))
    elif cmd == "stake":
        name, amount = args[0], float(args[1])
        asyncio.run(tx(lambda hk, a: bt.intents.REGISTRY["add_stake"](hotkey_ss58=hk, netuid=NETUID, amount_tao=bt.tao(a), rate_tolerance=0.2),
                       [(name, amount)], "add_stake"))
    else:
        raise SystemExit(__doc__)


main()
