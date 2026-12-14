"""Validator side of the miner protocol: issue a batch, poll for signed answers.

Kept apart from the validator loop so it can be driven against an in-process
miner without a chain.
"""

from __future__ import annotations

import ipaddress
import logging
from dataclasses import dataclass, field

import aiohttp
import bittensor as bt

from .protocol import (
    ANSWERS_PATH,
    RESPONSE_METHOD,
    TASKS_PATH,
    AnswerQuery,
    AnswerSet,
    TaskBatch,
    TaskRequest,
    max_answer_body,
)

log = logging.getLogger("kober.link")

# Per request: connect within 5 s, no 15 s gap between reads, 30 s overall.
# The pool is unbounded overall and 4 connections per miner address, so a
# hundred axons that accept and hang cannot hold the slots honest miners need.
REQUEST_TIMEOUT = aiohttp.ClientTimeout(total=30, sock_connect=5, sock_read=15)
CONNECTIONS_PER_MINER = 4
AUTH_HEADERS = (
    bt.http_auth.HEADER_VERSION,
    bt.http_auth.HEADER_HOTKEY,
    bt.http_auth.HEADER_RECEIVER,
    bt.http_auth.HEADER_NONCE,
    bt.http_auth.HEADER_CRYPTO,
    bt.http_auth.HEADER_SIGNATURE,
)


def new_session() -> aiohttp.ClientSession:
    return aiohttp.ClientSession(connector=aiohttp.TCPConnector(limit=0, limit_per_host=CONNECTIONS_PER_MINER))


class BodyTooLarge(ValueError):
    pass


async def read_capped(resp: aiohttp.ClientResponse, cap: int) -> bytes:
    """Read at most `cap` bytes of a response body; raise BodyTooLarge past that, without buffering the rest."""
    if resp.content_length is not None and resp.content_length > cap:
        raise BodyTooLarge(f"declared {resp.content_length} bytes > cap {cap}")
    buf = bytearray()
    async for chunk in resp.content.iter_chunked(64 * 1024):
        buf += chunk
        if len(buf) > cap:
            raise BodyTooLarge(f"body passed the {cap}-byte cap")
    return bytes(buf)


@dataclass(frozen=True)
class SignedAnswers:
    """Answers to the polled ids, plus the miner-signed response they came in (kept for audit)."""

    answers: dict[str, str]
    notes: dict
    headers: dict[str, str] = field(default_factory=dict)
    body: bytes = b""


def audit_response(headers: dict[str, str], body: bytes, miner_hotkey: str, validator_hotkey: str) -> bool:
    """True if `body` is exactly what `miner_hotkey` signed for `validator_hotkey`.

    Checks the signature only, at the time it was made (freshness and replay
    are the live link's job), so anyone holding a stored response can verify
    which hotkey sent each answer in it.
    """
    try:
        nonce = int({k.lower(): v for k, v in headers.items()}[bt.http_auth.HEADER_NONCE.lower()])
        signer = bt.http_auth.verify(
            headers, body, method=RESPONSE_METHOD, path=ANSWERS_PATH, self_hotkey_ss58=validator_hotkey,
            expected_crypto_type=bt.CRYPTO_SR25519, now_ns=nonce, nonce_store=bt.http_auth.InMemoryNonceStore(),
        )
    except (KeyError, ValueError, bt.http_auth.AuthError):
        return False
    return signer.hotkey_ss58 == miner_hotkey


def public_axon(axon: str) -> bool:
    """True if `axon` ("ip:port", IPv6 as "[ip]:port") is a public IP literal the validator may POST to.

    Private, loopback, link-local, multicast, reserved, unspecified and
    otherwise non-global addresses (and hostnames) are refused, so a miner
    cannot point the validator at hosts inside its own network.
    """
    host, sep, port = str(axon).rpartition(":")
    if not sep or not port.isdigit() or not 0 < int(port) < 65536:
        return False
    try:
        ip = ipaddress.ip_address(host.strip("[]"))
    except ValueError:
        return False
    if isinstance(ip, ipaddress.IPv6Address) and ip.ipv4_mapped:
        ip = ip.ipv4_mapped
    return ip.is_global and not (ip.is_multicast or ip.is_reserved or ip.is_unspecified or getattr(ip, "is_site_local", False))


def loopback_axon(axon: str) -> bool:
    """True if `axon` is a loopback IP literal with a valid port (a miner on the validator's own host)."""
    host, sep, port = str(axon).rpartition(":")
    if not sep or not port.isdigit() or not 0 < int(port) < 65536:
        return False
    try:
        return ipaddress.ip_address(host.strip("[]")).is_loopback
    except ValueError:
        return False


class MinerLink:
    def __init__(self, signer, session: aiohttp.ClientSession):
        """`signer` is anything bt.resolve_signer accepts (a Wallet, a Keypair)."""
        self.signer = signer
        self.hotkey = bt.resolve_signer(signer, role="hotkey").ss58_address
        self.session = session
        self.answer_nonces = bt.http_auth.InMemoryNonceStore()

    def _post(self, axon: str, path: str, body: bytes, miner_hotkey: str):
        headers = bt.http_auth.sign(self.signer, method="POST", path=path, body=body, receiver_ss58=miner_hotkey)
        headers["Content-Type"] = "application/json"
        return self.session.post(
            f"http://{axon}{path}",
            data=body,
            headers=headers,
            timeout=REQUEST_TIMEOUT,
        )

    async def issue(self, axon: str, miner_hotkey: str, tasks: list[TaskRequest]) -> bool:
        """Send the batch; True if the miner accepted it (HTTP 202)."""
        try:
            async with self._post(axon, TASKS_PATH, TaskBatch(tuple(tasks)).to_json(), miner_hotkey) as resp:
                if resp.status != 202:
                    log.warning("%s refused the batch: HTTP %d", miner_hotkey[:8], resp.status)
                    return False
                return True
        except (TimeoutError, aiohttp.ClientError) as e:
            log.warning("%s unreachable for the batch: %s", miner_hotkey[:8], type(e).__name__)
            return False

    async def poll(self, axon: str, miner_hotkey: str, task_ids: list[str]) -> SignedAnswers | None:
        """Ask for answers to `task_ids`. Returns only answers to those ids, or None on any failure.

        The response must be signed by `miner_hotkey` over its exact body and
        fit in max_answer_body(len(task_ids)); otherwise it is dropped.
        """
        try:
            async with self._post(axon, ANSWERS_PATH, AnswerQuery(tuple(task_ids)).to_json(), miner_hotkey) as resp:
                if resp.status != 200:
                    log.warning("%s answered the poll with HTTP %d", miner_hotkey[:8], resp.status)
                    return None
                body = await read_capped(resp, max_answer_body(len(task_ids)))
                signer = bt.http_auth.verify(
                    resp.headers,
                    body,
                    method=RESPONSE_METHOD,
                    path=ANSWERS_PATH,
                    self_hotkey_ss58=self.hotkey,
                    expected_crypto_type=bt.CRYPTO_SR25519,
                    nonce_store=self.answer_nonces,
                )
                if signer.hotkey_ss58 != miner_hotkey:
                    log.warning("%s answers signed by %s: dropped", miner_hotkey[:8], signer.hotkey_ss58[:8])
                    return None
                answers = AnswerSet.from_json(body)
                auth = {h: resp.headers[h] for h in AUTH_HEADERS if h in resp.headers}
        except (TimeoutError, aiohttp.ClientError, ValueError, bt.http_auth.AuthError) as e:
            log.warning("%s poll failed: %s %s", miner_hotkey[:8], type(e).__name__, e)
            return None
        wanted = set(task_ids)
        return SignedAnswers({k: v for k, v in answers.answers.items() if k in wanted}, answers.notes, auth, body)
