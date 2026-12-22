"""Kober miner neuron: publish ip:port on chain, take signed batches, answer signed polls.

    python -m kober_subnet.miner --strategy llm_stub --wallet kober-local-miner2 \
        --netuid 2 --network ws://127.0.0.1:9944 --ip 172.30.0.2 --port 8102

Only requests signed by an active validator are served (`trusted_validators`):
a permit holder that serves no axon, has set weights within the last
--active-tempos tempos, and is among the --top-validators largest such
stakes (default: the subnet's MaxAllowedValidators), holding at least
--min-validator-share of their total and at least --min-validator-stake
alpha. A permit alone is not enough: on a small subnet every staked neuron,
miners included, holds one, and a miner could relay its own private tasks to
other miners.

Each validator gets at most two batches per epoch, each with one of this
epoch's two deadlines: a regular batch of at most batch_size tasks due at
LastEpochBlock + deadline_blocks, and a long-horizon batch of at most
long_horizon_max_tasks tasks of tier "long" due at LastEpochBlock +
long_horizon_deadline_tempos * tempo. Re-sending the same batch is a no-op;
any other batch for a slot already taken, or with any other deadline, is
refused with 409. A batch's jobs are kept until one tempo after its deadline
(for late polls), per validator, so no caller can evict another's answers.

The solving itself is a pluggable strategy (kober_subnet.miners.*).
"""

from __future__ import annotations

import argparse
import asyncio
import logging
import os
import subprocess
import time
from collections.abc import Iterable
from dataclasses import dataclass

import bittensor as bt
from aiohttp import web

from .config import SEASON_1, SeasonConfig
from .miners.strategy import open_strategy
from .protocol import ANSWERS_PATH, RESPONSE_METHOD, TASKS_PATH, AnswerQuery, AnswerSet, TaskBatch, TaskRequest

log = logging.getLogger("kober.miner")
VALIDATOR_REFRESH_S = 30
LONG_TIER = "long"
SOLVE_CONCURRENCY = int(os.environ.get("KOBER_SOLVE_CONCURRENCY", "4"))  # tasks solved at once


def default_ip() -> str:
    """First non-loopback address; the chain rejects 127.0.0.1 in serve_axon."""
    return subprocess.run(["hostname", "-I"], capture_output=True, text=True).stdout.split()[0]


@dataclass(frozen=True)
class CallerPolicy:
    """Who may send this miner tasks. See trusted_validators."""

    min_stake: float = 10.0  # alpha; an absolute floor the operator sets per network
    min_share: float = 0.01  # of the stake held by all eligible callers
    top_k: int | None = None  # None: the subnet's MaxAllowedValidators, read from chain
    # A validator sets weights about once per tempo, at the end of its round
    # (epoch start + 225 + grace). Three tempos is the window that still
    # covers one skipped round (a restart mid-epoch); two cut our own
    # validator off on localnet after one skip, 919 blocks since its last set.
    active_tempos: int = 3


def serves_axon(n) -> bool:
    return bool(n.axon) and not str(n.axon).startswith("0.0.0.0")


def trusted_validators(
    neurons: Iterable, block: int, tempo: int, policy: CallerPolicy, max_validators: int | None = None
) -> set[str]:
    """Hotkeys allowed to send tasks.

    Eligible: a validator permit, no published axon (a miner needs one to
    receive its own tasks, so a relaying miner is refused whatever its
    stake), and a weight set within policy.active_tempos tempos. Trusted: the
    top_k eligible by alpha stake (top_k None: max_validators, the chain's
    MaxAllowedValidators) that also hold min_share of the eligible total and
    min_stake alpha. The bar is relative, so it rises with the subnet instead
    of being outgrown by a miner's accumulating stake.
    """
    top_k = policy.top_k if policy.top_k is not None else max_validators
    if top_k is None:
        raise ValueError("top_k is unset: pass the chain's MaxAllowedValidators")
    window = policy.active_tempos * tempo
    eligible = [
        n for n in neurons
        if n.validator_permit and not serves_axon(n) and 0 <= block - n.last_update <= window
    ]
    total = sum(n.alpha_stake.alpha for n in eligible)
    bar = max(policy.min_stake, policy.min_share * total)
    ranked = sorted(eligible, key=lambda n: (-n.alpha_stake.alpha, n.hotkey))[:top_k]
    return {n.hotkey for n in ranked if n.alpha_stake.alpha >= bar}


async def max_validators(client, netuid: int) -> int:
    return int(await client.query(("SubtensorModule", "MaxAllowedValidators"), [netuid]))


def parse_offsets(text: str) -> tuple[int, ...]:
    return tuple(int(x) for x in text.split(",") if x.strip()) if text else ()


@dataclass
class Batch:
    """One validator's batch for one epoch: its task ids and a solving job per task."""

    task_ids: frozenset[str]
    jobs: dict[str, asyncio.Task]


class Miner:
    def __init__(
        self, signer, netuid: int, strategy, strategy_name: str,
        policy: CallerPolicy = CallerPolicy(), answer_offsets: tuple[int, ...] = (), cfg: SeasonConfig = SEASON_1,
    ):
        """`signer` is anything bt.resolve_signer accepts; `strategy` has solve(TaskRequest, hotkey) -> str.

        answer_offsets (dev): the k-th task of each batch is held until block
        deadline_block + answer_offsets[k] (negative: before the deadline);
        the rest are answered as soon as they are solved.
        """
        self.signer = signer
        self.hotkey = bt.resolve_signer(signer, role="hotkey").ss58_address
        self.netuid = netuid
        self.strategy = strategy
        self.strategy_name = strategy_name
        self.policy = policy
        self.answer_offsets = answer_offsets
        self.cfg = cfg
        self.validators: set[str] = set()
        self.validators_at = float("-inf")
        self.client = None
        # validator hotkey -> deadline_block -> its batch due then (a regular and a long-horizon deadline per epoch)
        self.batches: dict[str, dict[int, Batch]] = {}
        self.solving = asyncio.Semaphore(SOLVE_CONCURRENCY)
        self.request_nonces = bt.http_auth.InMemoryNonceStore()

    def jobs(self) -> list[asyncio.Task]:
        return [j for per in self.batches.values() for b in per.values() for j in b.jobs.values()]

    async def refresh_validators(self) -> None:
        """Re-read the metagraph at most every VALIDATOR_REFRESH_S; keep the last set if the chain is away."""
        if time.monotonic() - self.validators_at < VALIDATOR_REFRESH_S:
            return
        try:
            mg = await self.client.subnets.metagraph(self.netuid, commitments=False)
            status = await self.client.read("epoch_status", netuid=self.netuid)
            cap = None if self.policy.top_k is not None else await max_validators(self.client, self.netuid)
        except Exception as e:
            log.warning("metagraph refresh failed (%s); keeping %d known validators", type(e).__name__, len(self.validators))
            return
        self.validators = trusted_validators(mg.neurons, status["block"], status["tempo"], self.policy, cap)
        self.validators_at = time.monotonic()

    async def authenticate(self, request: web.Request, path: str) -> tuple[str | None, bytes, web.Response | None]:
        """(caller hotkey, body, None) for a trusted validator, else (None, body, error response)."""
        body = await request.read()
        await self.refresh_validators()
        try:
            caller = bt.http_auth.verify(
                request.headers, body, method="POST", path=path, self_hotkey_ss58=self.hotkey,
                expected_crypto_type=bt.CRYPTO_SR25519, nonce_store=self.request_nonces,
            )
        except bt.http_auth.AuthError as e:  # caller-safe messages
            return None, body, web.json_response({"error": str(e)}, status=401)
        if caller.hotkey_ss58 not in self.validators:
            return None, body, web.json_response(
                {"error": "caller is not an active validator: needs a permit, no axon, a recent weight set and a top stake"},
                status=403,
            )
        return caller.hotkey_ss58, body, None

    async def _solve(self, task: TaskRequest, validator: str, hold_until: int | None) -> str:
        async with self.solving:
            started = time.monotonic()
            source = await asyncio.to_thread(self.strategy.solve, task, self.hotkey)
        log.info(
            "task %s %s %s from %s -> %d bytes in %.2fs",
            task.task_id, task.symbol, task.tier, validator[:8], len(source), time.monotonic() - started,
        )
        if hold_until is not None:
            log.info("task %s held until block %d (deadline %d)", task.task_id, hold_until, task.deadline_block)
            block_time = await self.client.block_time()
            while (block := await self.client.block()) < hold_until:
                await asyncio.sleep(min(hold_until - block, 4) * block_time)
            log.info("task %s released at block %d", task.task_id, block)
        return source

    async def handle_tasks(self, request: web.Request) -> web.Response:
        validator, body, error = await self.authenticate(request, TASKS_PATH)
        if error:
            return error
        try:
            batch = TaskBatch.from_json(body)
        except (ValueError, KeyError, TypeError) as e:
            return web.json_response({"error": f"bad batch: {e}"}, status=400)
        try:
            status = await self.client.read("epoch_status", netuid=self.netuid)
        except Exception as e:
            log.warning("epoch status unavailable (%s); refusing the batch for now", type(e).__name__)
            return web.json_response({"error": "miner cannot read the chain; send again"}, status=503)
        epoch, tempo = status["last_epoch_block"], status["tempo"]
        regular = epoch + self.cfg.deadline_blocks
        long_horizon = epoch + self.cfg.long_horizon_deadline_tempos * tempo
        deadlines = {t.deadline_block for t in batch.tasks}
        if deadlines == {regular}:
            cap = self.cfg.batch_size
        elif deadlines == {long_horizon} and all(t.tier == LONG_TIER for t in batch.tasks):
            cap = self.cfg.long_horizon_max_tasks
        else:
            return web.json_response(
                {"error": f"this epoch's deadlines are block {regular} (regular tasks) "
                          f"and block {long_horizon} (tier {LONG_TIER} only)"},
                status=409,
            )
        (deadline,) = deadlines
        if len(batch.tasks) > cap:
            return web.json_response({"error": f"a batch due at block {deadline} holds at most {cap} tasks"}, status=409)
        ids = frozenset(t.task_id for t in batch.tasks)
        if len(ids) != len(batch.tasks):
            return web.json_response({"error": "duplicate task ids"}, status=400)
        mine = self.batches.setdefault(validator, {})
        held = mine.get(deadline)
        if held is not None:
            if held.task_ids != ids:
                return web.json_response({"error": "one batch per validator per deadline; this one is taken"}, status=409)
            return web.json_response({"accepted": len(ids)}, status=202)  # a re-send
        jobs = {}
        for position, task in enumerate(batch.tasks):
            hold = task.deadline_block + self.answer_offsets[position] if position < len(self.answer_offsets) else None
            jobs[task.task_id] = asyncio.create_task(self._solve(task, validator, hold))
        mine[deadline] = Batch(ids, jobs)
        for old in [d for d in mine if d < epoch - tempo]:
            for job in mine.pop(old).jobs.values():
                job.cancel()
        return web.json_response({"accepted": len(ids)}, status=202)

    async def handle_answers(self, request: web.Request) -> web.Response:
        validator, body, error = await self.authenticate(request, ANSWERS_PATH)
        if error:
            return error
        try:
            query = AnswerQuery.from_json(body)
        except (ValueError, KeyError, TypeError) as e:
            return web.json_response({"error": f"bad query: {e}"}, status=400)
        jobs = {tid: j for b in self.batches.get(validator, {}).values() for tid, j in b.jobs.items()}
        ready = {}
        for task_id in query.task_ids:
            job = jobs.get(task_id)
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
    module, strategy = open_strategy(
        args.strategy, model=args.model, max_usd=args.max_usd, spend_file=args.spend_file,
        reasoning_effort=args.reasoning_effort,
    )
    if getattr(module, "DEV_ORACLE", False):
        log.warning(
            "strategy %s is a DEV ORACLE: it reads the public dev task seed and decompiles nothing", args.strategy
        )
    policy = CallerPolicy(args.min_validator_stake, args.min_validator_share, args.top_validators, args.active_tempos)
    miner = Miner(wallet, args.netuid, strategy, args.strategy, policy, parse_offsets(args.answer_offsets))
    async with bt.Client(args.network, retry_forever=True) as client:
        miner.client = client
        await serve_axon(client, wallet, args.netuid, args.ip, args.port)
        await miner.refresh_validators()
        runner = web.AppRunner(miner.app(), access_log=None)
        await runner.setup()
        await web.TCPSite(runner, args.ip, args.port).start()
        log.info(
            "miner %s strategy=%s listening on %s:%d; trusted validators: %s (%s); answer offsets from the deadline %s",
            miner.hotkey, args.strategy, args.ip, args.port, sorted(h[:8] for h in miner.validators), policy,
            miner.answer_offsets or "none",
        )
        await asyncio.Event().wait()


def build_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--strategy", required=True,
                   help="module in kober_subnet.miners: baseline, floor, llm, agent, claude, null, echo_oracle, llm_stub")
    p.add_argument("--model", default=None,
                   help="agent strategy: xAI model id (default grok-4.7); claude strategy: Claude model id "
                        "(default claude-opus-5-6)")
    p.add_argument("--max-usd", type=float, default=None,
                   help="agent strategy: hard USD cap on the persistent spend ledger (required for --strategy agent "
                        "unless KOBER_LLM_MAX_USD or the ledger file already has one)")
    p.add_argument("--spend-file", default=None, help="agent strategy: ledger path (default /tmp/kober-llm-spend.json)")
    p.add_argument("--reasoning-effort", default=None, choices=("low", "medium", "high", "xhigh"),
                   help="agent strategy: xAI reasoning_effort (unset: the API default); claude strategy: --effort "
                        "(default medium)")
    p.add_argument("--wallet", required=True)
    p.add_argument("--hotkey", default="default")
    p.add_argument("--netuid", type=int, required=True)
    p.add_argument("--network", default="ws://127.0.0.1:9944")
    p.add_argument("--ip", default=None)
    p.add_argument("--port", type=int, required=True)
    default = CallerPolicy()
    p.add_argument("--min-validator-stake", type=float, default=default.min_stake,
                   help="absolute alpha floor for a caller (set it below your network's real validators)")
    p.add_argument("--min-validator-share", type=float, default=default.min_share,
                   help="a caller's minimum share of the stake held by all eligible callers")
    p.add_argument("--top-validators", type=int, default=default.top_k,
                   help="serve only the N largest eligible callers by stake (default: the subnet's MaxAllowedValidators)")
    p.add_argument("--active-tempos", type=int, default=default.active_tempos,
                   help="a caller must have set weights within this many tempos")
    p.add_argument("--answer-offsets", default="",
                   help="dev: comma-separated blocks relative to the deadline (e.g. -100,10) at which to release "
                        "the 1st, 2nd, ... task of each batch")
    return p


def main() -> None:
    args = build_parser().parse_args()
    args.ip = args.ip or default_ip()
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(name)s %(message)s")
    asyncio.run(run(args))


if __name__ == "__main__":
    main()
