"""Kober miner neuron: publish ip:port on chain, take signed batches, answer signed polls.

    python -m kober_subnet.miner --strategy llm_stub --wallet kober-local-miner2 \
        --netuid 2 --network ws://127.0.0.1:9944 --ip 172.30.0.2 --port 8102

Only requests signed by a hotkey that holds a validator permit AND at least
--min-validator-stake alpha on the subnet are served. A permit alone is not
enough: on a small subnet every staked neuron, miners included, holds one,
and a miner could relay its own private tasks to other miners.

The solving itself is a pluggable strategy (kober_subnet.miners.*).
"""

from __future__ import annotations

import argparse
import asyncio
import importlib
import logging
import subprocess
import time
from collections import OrderedDict
from collections.abc import Iterable

import bittensor as bt
from aiohttp import web

from .protocol import ANSWERS_PATH, RESPONSE_METHOD, TASKS_PATH, AnswerQuery, AnswerSet, TaskBatch, TaskRequest

log = logging.getLogger("kober.miner")
VALIDATOR_REFRESH_S = 30
DEFAULT_MIN_VALIDATOR_STAKE = 1000.0  # alpha; see docs/localnet.md
MAX_JOBS = 1024  # remembered (validator, task_id) answers; oldest dropped first
SOLVE_CONCURRENCY = 4


def default_ip() -> str:
    """First non-loopback address; the chain rejects 127.0.0.1 in serve_axon."""
    return subprocess.run(["hostname", "-I"], capture_output=True, text=True).stdout.split()[0]


def trusted_validators(neurons: Iterable, min_stake: float) -> set[str]:
    """Hotkeys allowed to send tasks: a validator permit and at least min_stake alpha."""
    return {n.hotkey for n in neurons if n.validator_permit and n.alpha_stake.alpha >= min_stake}


class Miner:
    def __init__(self, signer, netuid: int, strategy, strategy_name: str, min_validator_stake: float):
        """`signer` is anything bt.resolve_signer accepts; `strategy` has solve(TaskRequest, hotkey) -> str."""
        self.signer = signer
        self.hotkey = bt.resolve_signer(signer, role="hotkey").ss58_address
        self.netuid = netuid
        self.strategy = strategy
        self.strategy_name = strategy_name
        self.min_validator_stake = min_validator_stake
        self.validators: set[str] = set()
        self.validators_at = float("-inf")
        self.client = None
        self.jobs: OrderedDict[tuple[str, str], asyncio.Task] = OrderedDict()
        self.solving = asyncio.Semaphore(SOLVE_CONCURRENCY)

    async def refresh_validators(self) -> None:
        """Re-read the metagraph at most every VALIDATOR_REFRESH_S; keep the last set if the chain is away."""
        if time.monotonic() - self.validators_at < VALIDATOR_REFRESH_S:
            return
        try:
            mg = await self.client.subnets.metagraph(self.netuid, commitments=False)
        except Exception as e:
            log.warning("metagraph refresh failed (%s); keeping %d known validators", type(e).__name__, len(self.validators))
            return
        self.validators = trusted_validators(mg.neurons, self.min_validator_stake)
        self.validators_at = time.monotonic()

    async def authenticate(self, request: web.Request, path: str) -> tuple[str | None, bytes, web.Response | None]:
        """(caller hotkey, body, None) for a trusted validator, else (None, body, error response)."""
        body = await request.read()
        await self.refresh_validators()
        try:
            caller = bt.http_auth.verify(
                request.headers, body, method="POST", path=path, self_hotkey_ss58=self.hotkey,
                expected_crypto_type=bt.CRYPTO_SR25519,
            )
        except bt.http_auth.AuthError as e:  # caller-safe messages
            return None, body, web.json_response({"error": str(e)}, status=401)
        if caller.hotkey_ss58 not in self.validators:
            return None, body, web.json_response(
                {"error": f"caller needs a validator permit and >= {self.min_validator_stake:g} alpha stake"}, status=403
            )
        return caller.hotkey_ss58, body, None

    async def _solve(self, task: TaskRequest, validator: str) -> str:
        async with self.solving:
            started = time.monotonic()
            source = await asyncio.to_thread(self.strategy.solve, task, self.hotkey)
        log.info(
            "task %s %s %s from %s -> %d bytes in %.2fs",
            task.task_id, task.symbol, task.tier, validator[:8], len(source), time.monotonic() - started,
        )
        return source

    async def handle_tasks(self, request: web.Request) -> web.Response:
        validator, body, error = await self.authenticate(request, TASKS_PATH)
        if error:
            return error
        try:
            batch = TaskBatch.from_json(body)
        except (ValueError, KeyError, TypeError) as e:
            return web.json_response({"error": f"bad batch: {e}"}, status=400)
        for task in batch.tasks:
            key = (validator, task.task_id)
            if key not in self.jobs:
                self.jobs[key] = asyncio.create_task(self._solve(task, validator))
        while len(self.jobs) > MAX_JOBS:
            _, oldest = self.jobs.popitem(last=False)
            oldest.cancel()
        return web.json_response({"accepted": len(batch.tasks)}, status=202)

    async def handle_answers(self, request: web.Request) -> web.Response:
        validator, body, error = await self.authenticate(request, ANSWERS_PATH)
        if error:
            return error
        try:
            query = AnswerQuery.from_json(body)
        except (ValueError, KeyError, TypeError) as e:
            return web.json_response({"error": f"bad query: {e}"}, status=400)
        ready = {}
        for task_id in query.task_ids:
            job = self.jobs.get((validator, task_id))
            if job is not None and job.done() and not job.cancelled() and job.exception() is None:
                ready[task_id] = job.result()
        out = AnswerSet(ready, {"strategy": self.strategy_name}).to_json()
        headers = bt.http_auth.sign(self.signer, method=RESPONSE_METHOD, path=ANSWERS_PATH, body=out, receiver_ss58=validator)
        return web.Response(body=out, content_type="application/json", headers=headers)

    def app(self) -> web.Application:
        app = web.Application(client_max_size=4 << 20)
        app.router.add_post(TASKS_PATH, self.handle_tasks)
        app.router.add_post(ANSWERS_PATH, self.handle_answers)
        return app


async def serve_axon(client: bt.Client, wallet: bt.Wallet, netuid: int, ip: str, port: int) -> None:
    hotkey = wallet.hotkey.ss58_address
    mg = await client.subnets.metagraph(netuid, commitments=False)
    me = mg.by_hotkey(hotkey)
    if me is None:
        raise SystemExit(f"{hotkey} is not registered on netuid {netuid}")
    want = f"{ip}:{port}"
    if me.axon == want:
        log.info("uid %d axon already published at %s", me.uid, want)
        return
    result = await client.execute(bt.ServeAxon(netuid=netuid, ip=ip, port=port), wallet)
    log.info("uid %d serve_axon %s: success=%s %s", me.uid, want, result.success, result.message)
    if not result.success:
        raise SystemExit(f"serve_axon failed: {result.message}")


async def run(args: argparse.Namespace) -> None:
    wallet = bt.Wallet(args.wallet, args.hotkey)
    strategy = importlib.import_module(f"kober_subnet.miners.{args.strategy}")
    if getattr(strategy, "DEV_ORACLE", False):
        log.warning(
            "strategy %s is a DEV ORACLE: it reads the public dev task seed and decompiles nothing", args.strategy
        )
    miner = Miner(wallet, args.netuid, strategy, args.strategy, args.min_validator_stake)
    async with bt.Client(args.network, retry_forever=True) as client:
        miner.client = client
        await serve_axon(client, wallet, args.netuid, args.ip, args.port)
        await miner.refresh_validators()
        runner = web.AppRunner(miner.app(), access_log=None)
        await runner.setup()
        await web.TCPSite(runner, args.ip, args.port).start()
        log.info(
            "miner %s strategy=%s listening on %s:%d; trusted validators: %d (min stake %g alpha)",
            miner.hotkey, args.strategy, args.ip, args.port, len(miner.validators), args.min_validator_stake,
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
    p.add_argument(
        "--min-validator-stake", type=float, default=DEFAULT_MIN_VALIDATOR_STAKE,
        help="alpha a permit holder must have staked before its tasks are served",
    )
    args = p.parse_args()
    args.ip = args.ip or default_ip()
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(name)s %(message)s")
    asyncio.run(run(args))


if __name__ == "__main__":
    main()
