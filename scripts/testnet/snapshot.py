"""Read-only snapshot of a Kober subnet on Bittensor testnet (public chain data only)."""
import asyncio, json, sys
import bittensor as bt

NETUID = int(sys.argv[1]) if len(sys.argv) > 1 else 691
NET = "test"
PER_NET = [
    "SubnetOwner", "SubnetOwnerHotkey", "Tempo", "CommitRevealWeightsEnabled", "RevealPeriodEpochs",
    "WeightsSetRateLimit", "MinAllowedWeights", "MaxAllowedUids", "MaxAllowedValidators", "Burn", "MinBurn",
    "MaxBurn", "Difficulty", "ImmunityPeriod", "NetworkRegistrationAllowed", "SubnetworkN", "FirstEmissionBlockNumber",
    "SubtokenEnabled", "NetworkRegisteredAt", "RegistrationsThisInterval", "TargetRegistrationsPerInterval",
    "WeightsVersionKey", "StakeThreshold", "ActivityCutoff", "RecycleOrBurn", "BlocksSinceLastStep", "LastMechansimStepBlock",
    "SubnetAlphaIn", "SubnetTAO", "PendingEmission",
]
VEC = ["ValidatorPermit", "Active", "LastUpdate", "Incentive", "Dividends", "Emission", "Consensus", "Rank", "Trust",
       "ValidatorTrust", "PruningScores"]


def plain(v):
    try:
        json.dumps(v)
        return v
    except TypeError:
        if hasattr(v, "value"):
            return plain(v.value)
        if isinstance(v, (list, tuple)):
            return [plain(x) for x in v]
        if isinstance(v, dict):
            return {str(k): plain(x) for k, x in v.items()}
        return str(v)


async def q(client, item, params):
    try:
        return plain(await client.query(("SubtensorModule", item), params))
    except Exception as e:  # noqa: BLE001
        return f"ERR {type(e).__name__}: {str(e)[:120]}"


async def main():
    out = {"netuid": NETUID, "network": NET}
    async with bt.Client(NET) as client:
        out["block"] = await client.block()
        for k in PER_NET:
            out[k] = await q(client, k, [NETUID])
        for k in VEC:
            out[k] = await q(client, k, [NETUID])
        n = out["SubnetworkN"] if isinstance(out["SubnetworkN"], int) else 0
        neurons = []
        for uid in range(n):
            hk = await q(client, "Keys", [NETUID, uid])
            row = {"uid": uid, "hotkey": hk}
            row["owner_coldkey"] = await q(client, "Owner", [hk])
            row["axon"] = await q(client, "Axons", [NETUID, hk])
            row["weights"] = await q(client, "Weights", [NETUID, uid])
            row["registered_at"] = await q(client, "BlockAtRegistration", [NETUID, uid])
            row["alpha_stake"] = await q(client, "TotalHotkeyAlpha", [hk, NETUID])
            neurons.append(row)
        out["neurons"] = neurons
        try:
            out["coldkey_free_tao"] = str(await client.balances.get("5Chdxn6vb4PRPNjfy3g1MkdCB2pWKv3V8aomXAwZv36web4b"))
        except Exception as e:  # noqa: BLE001
            out["coldkey_free_tao"] = f"ERR {e}"
    print(json.dumps(out, indent=1, default=str))


asyncio.run(main())
