"""Kober miner neuron: publish ip:port on chain, answer signed solve requests.

    python -m kober_subnet.miner --strategy echo_oracle --wallet kober-local-miner1 \
        --netuid 2 --network ws://127.0.0.1:9944 --ip 172.30.0.2 --port 8101

Only requests signed by a hotkey holding a validator permit on the subnet are
answered. The solving itself is a pluggable strategy (kober_subnet.miners.*).
"""

from __future__ import annotations

import argparse
import asyncio
import importlib
import logging
import subprocess
import time

import bittensor as bt
from aiohttp import web

from .protocol import SOLVE_PATH, TaskRequest, TaskResponse

log = logging.getLogger("kober.miner")
VALIDATOR_REFRESH_S = 30


def default_ip() -> str:
    """First non-loopback address; the chain rejects 127.0.0.1 in serve_axon."""
    return subprocess.run(["hostname", "-I"], capture_output=True, text=True).stdout.split()[0]


class Miner:
    def __init__(self, args: argparse.Namespace):
        self.args = args
        self.wallet = bt.Wallet(args.wallet, args.hotkey)
        self.hotkey = self.wallet.hotkey.ss58_address
        self.strategy = importlib.import_module(f"kober_subnet.miners.{args.strategy}")
        self.validators: set[str] = set()
        self.validators_at = 0.0
        self.client: bt.Client | None = None

    async def refresh_validators(self, client: bt.Client) -> None:
        if time.monotonic() - self.validators_at < VALIDATOR_REFRESH_S:
            return
        mg = await client.subnets.metagraph(self.args.netuid, commitments=False)
        self.validators = {n.hotkey for n in mg.neurons if n.validator_permit}
        bt.http_auth.configure_verifier(
            self.hotkey, trusted_sender_schemes={hk: bt.CRYPTO_SR25519 for hk in self.validators}
        )
        self.validators_at = time.monotonic()

    async def handle(self, request: web.Request) -> web.Response:
        body = await request.read()
        await self.refresh_validators(self.client)
        try:
            caller = bt.http_auth.verify(
                request.headers, body, method="POST", path=request.raw_path, self_hotkey_ss58=self.hotkey
            )
        except Exception as e:  # AuthError subclasses carry caller-safe messages
            return web.json_response({"error": str(e)}, status=401)
        if caller.hotkey_ss58 not in self.validators:
            return web.json_response({"error": "caller has no validator permit"}, status=403)
        task = TaskRequest.from_json(body)
        started = time.monotonic()
        source = await asyncio.to_thread(self.strategy.solve, task, self.hotkey)
        log.info(
            "task %s %s %s from %s -> %d bytes in %.2fs",
            task.task_id, task.symbol, task.tier, caller.hotkey_ss58[:8], len(source), time.monotonic() - started,
        )
        resp = TaskResponse(task_id=task.task_id, source=source, notes={"strategy": self.args.strategy})
        return web.Response(body=resp.to_json(), content_type="application/json")

    async def serve_axon(self, client: bt.Client) -> None:
        mg = await client.subnets.metagraph(self.args.netuid, commitments=False)
        me = mg.by_hotkey(self.hotkey)
        if me is None:
            raise SystemExit(f"{self.hotkey} is not registered on netuid {self.args.netuid}")
        want = f"{self.args.ip}:{self.args.port}"
        if me.axon == want:
            log.info("uid %d axon already published at %s", me.uid, want)
            return
        result = await client.execute(
            bt.ServeAxon(netuid=self.args.netuid, ip=self.args.ip, port=self.args.port), self.wallet
        )
        log.info("uid %d serve_axon %s: success=%s %s", me.uid, want, result.success, result.message)
        if not result.success:
            raise SystemExit(f"serve_axon failed: {result.message}")

    async def run(self) -> None:
        async with bt.Client(self.args.network) as client:
            self.client = client
            await self.serve_axon(client)
            await self.refresh_validators(client)
            app = web.Application(client_max_size=4 << 20)
            app.router.add_post(SOLVE_PATH, self.handle)
            runner = web.AppRunner(app, access_log=None)
            await runner.setup()
            await web.TCPSite(runner, self.args.ip, self.args.port).start()
            log.info(
                "miner %s strategy=%s listening on %s:%d", self.hotkey, self.args.strategy, self.args.ip, self.args.port
            )
            await asyncio.Event().wait()


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--strategy", required=True, help="module in kober_subnet.miners")
    p.add_argument("--wallet", required=True)
    p.add_argument("--hotkey", default="default")
    p.add_argument("--netuid", type=int, required=True)
    p.add_argument("--network", default="ws://127.0.0.1:9944")
    p.add_argument("--ip", default=None)
    p.add_argument("--port", type=int, required=True)
    args = p.parse_args()
    args.ip = args.ip or default_ip()
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(name)s %(message)s")
    asyncio.run(Miner(args).run())


if __name__ == "__main__":
    main()
