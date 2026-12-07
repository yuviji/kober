"""Kober validator neuron.

One round per subnet epoch, keyed by the chain's own epoch counter
(SubnetEpochIndex), so every validator agrees on the round number and rounds
start right after the epoch that closes the previous one:

1. issue every miner its private batch (deadline_block = issue block + 225),
2. poll each miner for signed answers until all are in or the chain passes
   the deadline, checking each answer by compiling it as it arrives,
3. write one canonical verdict line per task and store each submitted source
   content-addressed,
4. update running scores and set weights (the SDK picks commit-reveal when
   the subnet has it on).

At startup the validator commits the Season config hash on chain. Chain
errors never stop it: a failed round is retried while its epoch lasts, and a
dropped connection is reopened with backoff.

    python -m kober_subnet.validator --wallet kober-local-validator --netuid 2 \
        --network ws://127.0.0.1:9944 --task-source dev --checker dev \
        --state-dir ~/.kober-localnet/validator
"""

from __future__ import annotations

import argparse
import asyncio
import hashlib
import json
import logging
import time
from concurrent.futures import ThreadPoolExecutor
from dataclasses import replace
from pathlib import Path

import aiohttp
import bittensor as bt
from bittensor.intents.commitments import commitment_info

from .config import SEASON_1, SeasonConfig
from .dev import is_local_endpoint
from .interfaces import Checker, Task, TaskSource, Verdict
from .link import MinerLink
from .protocol import MAX_SOURCE_BYTES
from .scoring import ScoredTask, WeightVector, batch_score, compute_weights, task_score, task_weight, update_running

log = logging.getLogger("kober.validator")
MAX_BACKOFF_S = 60.0


def canonical(obj: dict) -> str:
    return json.dumps(obj, sort_keys=True, separators=(",", ":"), ensure_ascii=True)


def sha256_hex(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def verdict_record(task: Task, hotkey: str, verdict: Verdict, source: str | None) -> dict:
    """The reproducible verdict (proposal 4.2 step 5); same inputs, same record.

    The two digests pin exactly what was compared: anyone holding the stored
    source and the task object can recompile and check the verdict.
    """
    return {
        "task_id": task.task_id,
        "hotkey": hotkey,
        "exact": verdict.exact,
        "m": verdict.m,
        "reject_reason": verdict.reject_reason,
        "checker_version": verdict.checker_version,
        "source_sha256": None if source is None else sha256_hex(source.encode()),
        "object_sha256": sha256_hex(task.request.object_bytes),
        "flags": list(task.request.flags),
    }


class ScoreBook:
    """Running scores S per uid, tied to one chain and subnet.

    An entry resets to 0 when its uid changes hotkey or is re-registered, and
    is dropped when the uid leaves the miner set. The whole book resets when
    the genesis hash or netuid differs from the one it was written for (a
    purged localnet, another network).
    """

    def __init__(self, path: Path, chain: dict):
        self.path = path
        self.chain = chain
        data = json.loads(path.read_text()) if path.exists() else {}
        if data.get("chain") == chain:
            self.entries: dict[str, dict] = data["entries"]
            self.last_round: int | None = data.get("last_round")
        else:
            if data:
                log.warning("scores in %s are for chain %s, not %s: starting from zero", path, data.get("chain"), chain)
            self.entries, self.last_round = {}, None

    def get(self, uid: int, hotkey: str, registered_at: int) -> float:
        e = self.entries.get(str(uid))
        return e["S"] if e and e["hotkey"] == hotkey and e["registered_at"] == registered_at else 0.0

    def set(self, uid: int, hotkey: str, registered_at: int, value: float) -> None:
        self.entries[str(uid)] = {"hotkey": hotkey, "registered_at": registered_at, "S": value}

    def prune(self, live: dict[int, tuple[str, int]]) -> list[int]:
        """Drop entries whose uid is gone or now belongs to another registration."""
        dropped = [
            int(uid) for uid, e in self.entries.items()
            if live.get(int(uid)) != (e["hotkey"], e["registered_at"])
        ]
        for uid in dropped:
            del self.entries[str(uid)]
        return dropped

    def save(self, round_: int) -> None:
        self.last_round = round_
        tmp = self.path.with_suffix(".tmp")
        payload = {"chain": self.chain, "last_round": round_, "entries": self.entries}
        tmp.write_text(json.dumps(payload, indent=1, sort_keys=True))
        tmp.replace(self.path)


def load_components(task_source: str, checker: str, network: str, cfg: SeasonConfig) -> tuple[TaskSource, Checker]:
    """Build the configured task source and checker. Dev ones refuse non-local endpoints."""
    if task_source != "dev" or checker != "dev":
        raise SystemExit(f"unknown task source/checker {task_source}/{checker}; only 'dev' is wired so far")
    from .dev.checker import GccExactChecker
    from .dev.tasks import DevTaskSource

    source, chk = DevTaskSource(network, cfg=cfg), GccExactChecker(network)
    if chk.version != cfg.checker_version:
        if not is_local_endpoint(network):
            raise SystemExit(f"checker {chk.version!r} is not the Season's pinned {cfg.checker_version!r}")
        log.warning("checker %r differs from the Season pin %r (allowed on a local chain only)", chk.version, cfg.checker_version)
    return source, chk


class Validator:
    def __init__(
        self, args: argparse.Namespace, task_source: TaskSource, checker: Checker, cfg: SeasonConfig = SEASON_1, wallet=None
    ):
        self.args = args
        self.cfg = cfg
        self.task_source = task_source
        self.checker = checker
        self.wallet = wallet or bt.Wallet(args.wallet, args.hotkey)
        self.hotkey = bt.resolve_signer(self.wallet, role="hotkey").ss58_address
        self.state_dir = Path(args.state_dir).expanduser()
        self.sources_dir = self.state_dir / "sources"
        self.sources_dir.mkdir(parents=True, exist_ok=True)
        self.verdict_log = self.state_dir / "verdicts.jsonl"
        self.weight_log = self.state_dir / "weights.jsonl"
        self.scores: ScoreBook | None = None
        self.pool = ThreadPoolExecutor(max_workers=args.workers)
        self.rounds_done = 0

    def append(self, path: Path, record: dict) -> None:
        with path.open("a") as f:
            f.write(canonical(record) + "\n")

    def store_source(self, source: str) -> None:
        data = source.encode()
        path = self.sources_dir / f"{sha256_hex(data)}.c"
        if not path.exists():
            path.write_bytes(data)

    async def commit_config(self, client: bt.Client) -> None:
        """Publish kober:cfg:<sha256 of the canonical Season config> (Commitments.set_commitment)."""
        payload = self.cfg.commitment_payload()
        current = await client.read("commitment", netuid=self.args.netuid, hotkey_ss58=self.hotkey)
        if current is not None and getattr(current, "data", None) == payload:
            log.info("config hash already committed: %s", payload)
            return
        info, _ = commitment_info(payload)
        call = bt.calls.Commitments.set_commitment(netuid=self.args.netuid, info=info)
        result = await client.submit_call(call, self.wallet, signer="hotkey", shielded=False)
        record = {
            "event": "config_commitment",
            "payload": payload,
            "config": json.loads(self.cfg.canonical_json()),
            "success": result.success,
            "message": result.message,
            "block_hash": getattr(result, "block_hash", None),
            "extrinsic": getattr(result, "extrinsic_id", None),
        }
        self.append(self.weight_log, record)
        log.info("set_commitment %s -> success=%s %s ext=%s", payload, result.success, result.message, record["extrinsic"])
        if not result.success:
            raise RuntimeError(f"config commitment failed: {result.message}")

    async def check(self, task: Task, source: str) -> Verdict:
        if len(source.encode()) > MAX_SOURCE_BYTES:
            return Verdict(False, 0.0, "too_large", self.checker.version)
        self.store_source(source)
        return await asyncio.get_running_loop().run_in_executor(self.pool, self.checker.check, task, source)

    async def collect(
        self, client: bt.Client, link: MinerLink, axon: str, hotkey: str, tasks: list[Task], deadline: int
    ) -> dict[str, tuple[str | None, Verdict, int | None]]:
        """Issue the batch, poll until all answered or past `deadline`; task_id -> (source, verdict, answer block)."""
        no_answer = Verdict(False, 0.0, "no_answer", self.checker.version)
        out: dict[str, tuple[str | None, Verdict, int | None]] = {t.task_id: (None, no_answer, None) for t in tasks}
        if not await link.issue(axon, hotkey, [t.request for t in tasks]):
            return out
        by_id = {t.task_id: t for t in tasks}
        pending = set(by_id)
        checks: dict[str, asyncio.Future] = {}
        block_time = await client.block_time()
        while pending:
            if await client.block() > deadline:
                break
            got = await link.poll(axon, hotkey, sorted(pending))
            block = await client.block()  # the block at which we hold these answers
            for task_id, source in (got.answers if got else {}).items():
                pending.discard(task_id)
                if block > deadline:
                    out[task_id] = (source, Verdict(False, 0.0, "late", self.checker.version), block)
                    continue
                checks[task_id] = asyncio.ensure_future(self.check(by_id[task_id], source))
                out[task_id] = (source, no_answer, block)
            if pending:
                wait_blocks = max(1, min(self.args.poll_blocks, deadline - block))
                await asyncio.sleep(wait_blocks * block_time)
        for task_id, fut in checks.items():
            source, _, block = out[task_id]
            out[task_id] = (source, await fut, block)
        return out

    async def score_miner(self, client, link: MinerLink, round_: int, n, deadline: int) -> float:
        """Run one miner's batch; returns its batch score B."""
        if n.axon is None:
            log.info("uid %d has no axon: B = 0", n.uid)
            return 0.0
        loop = asyncio.get_running_loop()
        tasks = await loop.run_in_executor(self.pool, self.task_source.batch, n.hotkey, round_)
        tasks = [replace(t, request=replace(t.request, deadline_block=deadline)) for t in tasks]
        results = await self.collect(client, link, n.axon, n.hotkey, tasks, deadline)
        scored = []
        for task in tasks:
            source, verdict, answer_block = results[task.task_id]
            s = task_score(verdict.exact, verdict.m, verdict.reject_reason is not None, self.cfg)
            w = task_weight(task.instruction_count, task.tier, self.cfg)
            scored.append(ScoredTask(weight=w, score=s))
            record = verdict_record(task, n.hotkey, verdict, source)
            record.update(
                round=round_, uid=n.uid, validator=self.hotkey, tier=task.tier,
                instruction_count=task.instruction_count, w=round(w, 6), s=round(s, 6),
                deadline_block=deadline, answer_block=answer_block,
            )
            self.append(self.verdict_log, record)
        return batch_score(scored)

    async def score_round(self, client: bt.Client, link: MinerLink, round_: int) -> tuple[WeightVector, dict]:
        mg = await client.subnets.metagraph(self.args.netuid, commitments=False)
        burn = mg.by_hotkey(mg.owner_hotkey)
        if burn is None:
            raise RuntimeError("subnet owner hotkey holds no uid; cannot route the burn")
        miners = [n for n in mg.neurons if n.uid != burn.uid and n.hotkey != self.hotkey]
        dropped = self.scores.prune({n.uid: (n.hotkey, n.block_at_registration) for n in miners})
        if dropped:
            log.info("dropped running scores of uids %s (deregistered or re-registered)", dropped)
        issue_block = await client.block()
        deadline = issue_block + self.cfg.deadline_blocks
        log.info(
            "round %d at block %d: %d miners, burn uid %d, answers due by block %d",
            round_, issue_block, len(miners), burn.uid, deadline,
        )
        batches = await asyncio.gather(*(self.score_miner(client, link, round_, n, deadline) for n in miners))
        running = {}
        for n, b in zip(miners, batches):
            s = update_running(self.scores.get(n.uid, n.hotkey, n.block_at_registration), b, self.cfg)
            self.scores.set(n.uid, n.hotkey, n.block_at_registration, s)
            running[n.uid] = s
            log.info("uid %d %s B=%.4f S=%.4f", n.uid, n.hotkey[:8], b, s)
        self.scores.save(round_)
        wv = compute_weights(running, burn.uid, self.cfg)
        record = {
            "event": "set_weights",
            "round": round_,
            "block": issue_block,
            "deadline_block": deadline,
            "validator": self.hotkey,
            "config_hash": self.cfg.config_hash(),
            "batch": {str(n.uid): round(b, 6) for n, b in zip(miners, batches)},
            "running": {str(u): round(s, 6) for u, s in running.items()},
            "q": {str(u): round(q, 6) for u, q in wv.q.items()},
            "utilisation": round(wv.utilisation, 6),
            "burn_uid": wv.burn_uid,
            "weights": {str(u): round(w, 6) for u, w in sorted(wv.weights.items())},
        }
        return wv, record

    async def set_weights(self, client: bt.Client, wv: WeightVector):
        """SetWeights, waiting out the chain's weights rate limit (SDK preflight raises on it)."""
        uids = sorted(wv.weights)
        intent = bt.SetWeights(netuid=self.args.netuid, uids=uids, weights=[wv.weights[u] for u in uids])
        limit = await client.read("weights_rate_limit", netuid=self.args.netuid)
        deadline = time.monotonic() + (int(limit or 0) + 5) * await client.block_time()
        while True:
            try:
                return await client.execute(intent, self.wallet)
            except bt.ChainError as e:
                if "rate limit" not in str(e) or time.monotonic() > deadline:
                    raise
                log.info("waiting out the weights rate limit: %s", e)
                await asyncio.sleep(5)

    async def epoch_index(self, client: bt.Client) -> int | None:
        try:
            return (await client.read("epoch_status", netuid=self.args.netuid))["epoch_index"]
        except Exception:
            log.exception("could not read the epoch status")
            return None

    async def retry_in_epoch(self, client: bt.Client, round_: int, what: str, step):
        """Run `step` until it succeeds; give up (None) once the chain has moved to the next epoch."""
        backoff = 2.0
        while True:
            try:
                return await step()
            except Exception:
                log.exception("round %d: %s failed", round_, what)
            if await self.epoch_index(client) not in (round_, None):
                log.error("round %d: %s abandoned, the epoch has passed", round_, what)
                return None
            await asyncio.sleep(backoff)
            backoff = min(backoff * 2, MAX_BACKOFF_S)

    async def run_round(self, client: bt.Client, link: MinerLink, round_: int) -> None:
        started = time.monotonic()
        scored = await self.retry_in_epoch(client, round_, "scoring", lambda: self.score_round(client, link, round_))
        if scored is None:
            return
        wv, record = scored
        result = await self.retry_in_epoch(client, round_, "set_weights", lambda: self.set_weights(client, wv))
        record.update(
            success=bool(result and result.success),
            message=result.message if result else "abandoned",
            extrinsic=getattr(result, "extrinsic_id", None),
        )
        self.append(self.weight_log, record)
        log.info(
            "round %d weights %s U=%.4f -> success=%s %s (%.1fs)",
            round_, {u: round(w, 4) for u, w in sorted(wv.weights.items())}, wv.utilisation,
            record["success"], record["message"], time.monotonic() - started,
        )

    async def serve(self, client: bt.Client, link: MinerLink) -> None:
        status = await client.read("epoch_status", netuid=self.args.netuid)
        if status["tempo"] != self.cfg.tempo_blocks:
            log.warning("chain tempo %d differs from the Season's %d", status["tempo"], self.cfg.tempo_blocks)
        while self.args.rounds == 0 or self.rounds_done < self.args.rounds:
            round_ = await self.epoch_index(client)
            last = self.scores.last_round
            if round_ is not None and round_ != last:
                await self.run_round(client, link, round_)
                self.rounds_done += 1
            await asyncio.sleep(2)

    async def chain_identity(self, client: bt.Client) -> dict:
        """Genesis hash plus the subnet's registration block: a purged dev chain keeps
        its genesis hash, and a netuid can be dissolved and re-registered."""
        genesis = await client.query(("System", "BlockHash"), [0])
        registered = await client.query(("SubtensorModule", "NetworkRegisteredAt"), [self.args.netuid])
        return {"genesis": str(genesis), "netuid": self.args.netuid, "subnet_registered_at": int(registered or 0)}

    async def run(self) -> None:
        """Keep a chain session open; on any session failure reconnect with backoff."""
        backoff = 1.0
        while True:
            try:
                async with bt.Client(self.args.network, retry_forever=True) as client, aiohttp.ClientSession() as session:
                    self.scores = ScoreBook(self.state_dir / "scores.json", await self.chain_identity(client))
                    await self.commit_config(client)
                    backoff = 1.0
                    await self.serve(client, MinerLink(self.wallet, session))
                    return
            except Exception:
                log.exception("chain session failed; reconnecting in %.0fs", backoff)
                await asyncio.sleep(backoff)
                backoff = min(backoff * 2, MAX_BACKOFF_S)


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--wallet", required=True)
    p.add_argument("--hotkey", default="default")
    p.add_argument("--netuid", type=int, required=True)
    p.add_argument("--network", default="ws://127.0.0.1:9944")
    p.add_argument("--task-source", choices=["dev"], required=True, help="dev: public-seed templates, localnet only")
    p.add_argument("--checker", choices=["dev"], required=True, help="dev: token-blacklist GCC checker, localnet only")
    p.add_argument("--state-dir", default="~/.kober-localnet/validator")
    p.add_argument("--rounds", type=int, default=0, help="stop after N rounds (0 = forever)")
    p.add_argument("--poll-blocks", type=int, default=8, help="blocks between answer polls")
    p.add_argument("--workers", type=int, default=4, help="parallel compiles")
    args = p.parse_args()
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(name)s %(message)s")
    task_source, checker = load_components(args.task_source, args.checker, args.network, SEASON_1)
    asyncio.run(Validator(args, task_source, checker).run())


if __name__ == "__main__":
    main()
