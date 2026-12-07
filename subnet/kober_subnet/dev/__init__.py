"""Dev-only stand-ins for kober.taskgen and kober.checker, usable on a local chain only.

The dev task source draws from a tiny public template set with a public seed,
and the dev checker screens sources with a token blacklist. Either one on a
real network would hand all miner emission to whoever inverts the seed or
smuggles target bytes past the blacklist, so both refuse to be built for any
endpoint that is not a loopback websocket.
"""

from __future__ import annotations

from urllib.parse import urlsplit

from bittensor.settings import resolve_endpoint

LOOPBACK_HOSTS = frozenset({"127.0.0.1", "localhost", "::1"})


class NotLocalnet(RuntimeError):
    pass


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
