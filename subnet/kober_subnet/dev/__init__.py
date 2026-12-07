"""Dev-only stand-ins for kober.taskgen and kober.checker, usable on a local dev chain only.

The dev task source draws from a tiny public template set with a public seed,
and the dev checker screens sources with a token blacklist. Either one on a
real network would hand all miner emission to whoever inverts the seed or
smuggles target bytes past the blacklist.

Two conditions, both necessary:

1. At build time, the endpoint is a loopback ws:// (`require_local`).
2. Once connected, the chain itself is a dev chain (`require_dev_chain`): its
   sudo key is //Alice and its genesis hash is neither testnet's nor finney's.
   A loopback endpoint alone proves nothing: the usual validator setup is a
   local lite node synced to testnet or finney on ws://127.0.0.1:9944.
"""

from __future__ import annotations

from urllib.parse import urlsplit

from bittensor.keyfiles import Keypair
from bittensor.settings import resolve_endpoint

LOOPBACK_HOSTS = frozenset({"127.0.0.1", "localhost", "::1"})

# Read Dec 6, 2026 with chain_getBlockHash(0) from test.finney.opentensor.ai and
# entrypoint-finney.opentensor.ai.
PUBLIC_GENESIS = {
    "0x8f9cf856bf558a14440e75569c9e58594757048d7b3a84b5d25f6bd978263105": "testnet",
    "0x2f0555cc76fc2840a25a6ea3b9637146806f1f44b090c175ffde2a7e5ab36c03": "finney",
}


class NotLocalnet(RuntimeError):
    pass


def alice_ss58() -> str:
    return Keypair.create_from_uri("//Alice").ss58_address


def is_local_endpoint(network: str) -> bool:
    """True only for ws:// on a loopback host (network names like 'local' are resolved first)."""
    try:
        _, url = resolve_endpoint(network)
    except ValueError:
        return False
    parts = urlsplit(url)
    return parts.scheme == "ws" and parts.hostname in LOOPBACK_HOSTS


def require_local(network: str, what: str) -> None:
    if not is_local_endpoint(network):
        raise NotLocalnet(f"{what} is dev-only and refuses to run against {network!r}; use a loopback ws:// endpoint")


async def require_dev_chain(client, network: str, what: str) -> None:
    """Raise NotLocalnet unless `client` is connected over loopback to a dev chain whose sudo is //Alice."""
    require_local(network, what)
    try:
        genesis = str(await client.query(("System", "BlockHash"), [0]))
        sudo = await client.query(("Sudo", "Key"), [])
    except Exception as e:
        raise NotLocalnet(f"{what}: could not identify the chain behind {network!r}: {e}") from e
    if genesis.lower() in PUBLIC_GENESIS:
        raise NotLocalnet(f"{what} is dev-only; {network!r} is a node of {PUBLIC_GENESIS[genesis.lower()]}")
    if sudo is None or str(sudo) != alice_ss58():
        raise NotLocalnet(f"{what} is dev-only; the chain behind {network!r} has sudo {sudo}, not //Alice")
