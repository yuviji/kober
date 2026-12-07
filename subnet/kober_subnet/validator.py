"""Kober validator neuron.

Each round (one per subnet tempo): build every miner's private batch, send
each task to the miner over signed HTTP, check every answer by compiling it,
write one canonical verdict line per task, update running scores, and set
weights (the SDK picks commit-reveal when the subnet has it on). At startup
the validator commits the Season config hash on chain.

    python -m kober_subnet.validator --wallet kober-local-validator --netuid 2 \
        --network ws://127.0.0.1:9944 --state-dir ~/.kober-localnet/validator
"""

from __future__ import annotations

import argparse
import asyncio
import json
import logging
import time
from concurrent.futures import ThreadPoolExecutor
from dataclasses import replace
from pathlib import Path
from typing import Optional

import aiohttp
import bittensor as bt
from bittensor.intents.commitments import commitment_info

from .config import SEASON_1, SeasonConfig
from .interfaces import Checker, Task, TaskSource, Verdict
from .protocol import SOLVE_PATH, TaskResponse
from .scoring import ScoredTask, WeightVector, batch_score, compute_weights, task_score, task_weight, update_running

log = logging.getLogger("kober.validator")


def canonical(obj: dict) -> str:
    return json.dumps(obj, sort_keys=True, separators=(",", ":"), ensure_ascii=True)


def verdict_record(task: Task, hotkey: str, verdict: Verdict) -> dict:
    """The reproducible verdict (proposal 4.2 step 5); same inputs, same record."""
    return {
        "task_id": task.task_id,
        "hotkey": hotkey,
        "exact": verdict.exact,
        "m": verdict.m,
        "reject_reason": verdict.reject_reason,
        "checker_version": verdict.checker_version,
    }


class ScoreBook:
    """Running scores S per uid, reset to 0 whenever a uid changes hotkey."""

    def __init__(self, path: Path):
        self.path = path
        self.entries: dict[str, dict] = json.loads(path.read_text()) if path.exists() else {}

    def get(self, uid: int, hotkey: str) -> float:
        e = self.entries.get(str(uid))
        return e["S"] if e and e["hotkey"] == hotkey else 0.0

    def set(self, uid: int, hotkey: str, value: float, round_: int) -> None:
        self.entries[str(uid)] = {"hotkey": hotkey, "S": value, "round": round_}

    @property
    def last_round(self) -> Optional[int]:
        """The newest round already scored, so a restart does not score it twice."""
        return max((e["round"] for e in self.entries.values()), default=None)

    def save(self) -> None:
        tmp = self.path.with_suffix(".tmp")
        tmp.write_text(json.dumps(self.entries, indent=1, sort_keys=True))
        tmp.replace(self.path)


class Validator:
    def __init__(
        self,
        args: argparse.Namespace,
        task_source: TaskSource,
        checker: Checker,
        cfg: SeasonConfig = SEASON_1,
    ):
        self.args = args
        self.cfg = cfg
        self.task_source = task_source
        self.checker = checker
        self.wallet = bt.Wallet(args.wallet, args.hotkey)
        self.hotkey = self.wallet.hotkey.ss58_address
        self.state_dir = Path(args.state_dir).expanduser()
        self.state_dir.mkdir(parents=True, exist_ok=True)
        self.verdict_log = self.state_dir / "verdicts.jsonl"
        self.weight_log = self.state_dir / "weights.jsonl"
        self.scores = ScoreBook(self.state_dir / "scores.json")
        self.pool = ThreadPoolExecutor(max_workers=args.workers)

    def append(self, path: Path, record: dict) -> None:
        with path.open("a") as f:
            f.write(canonical(record) + "\n")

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
            raise SystemExit(f"config commitment failed: {result.message}")

    async def ask(self, session: aiohttp.ClientSession, axon: str, miner_hotkey: str, task: Task, timeout: float) -> Optional[str]:
        body = task.request.to_json()
        headers = bt.http_auth.sign(self.wallet, method="POST", path=SOLVE_PATH, body=body, receiver_ss58=miner_hotkey)
        headers["Content-Type"] = "application/json"
        try:
            async with session.post(
                f"http://{axon}{SOLVE_PATH}", data=body, headers=headers, timeout=aiohttp.ClientTimeout(total=timeout)
            ) as resp:
                if resp.status != 200:
                    log.warning("%s answered HTTP %d for %s", miner_hotkey[:8], resp.status, task.task_id)
                    return None
                answer = TaskResponse.from_json(await resp.read())
                return answer.source if answer.task_id == task.task_id else None
        except (aiohttp.ClientError, asyncio.TimeoutError, ValueError) as e:
            log.warning("%s no answer for %s: %s", miner_hotkey[:8], task.task_id, type(e).__name__)
            return None

    async def score_miner(
        self, session, round_: int, uid: int, hotkey: str, axon: Optional[str], deadline_block: int, timeout: float
    ) -> float:
        """Run one miner's batch; returns its batch score B."""
        loop = asyncio.get_running_loop()
        if axon is None:
            log.info("uid %d has no axon: B = 0", uid)
            return 0.0
        tasks = await loop.run_in_executor(self.pool, self.task_source.batch, hotkey, round_)
        tasks = [replace(t, request=replace(t.request, deadline_block=deadline_block)) for t in tasks]
        answers = await asyncio.gather(*(self.ask(session, axon, hotkey, t, timeout) for t in tasks))
        scored = []
        for task, source in zip(tasks, answers):
            if source is None:
                verdict = Verdict(False, 0.0, "no_answer", self.checker.version)
            else:
                verdict = await loop.run_in_executor(self.pool, self.checker.check, task, source)
            s = task_score(verdict.exact, verdict.m, verdict.reject_reason is not None, self.cfg)
            w = task_weight(task.instruction_count, task.tier, self.cfg)
            scored.append(ScoredTask(weight=w, score=s))
            record = verdict_record(task, hotkey, verdict)
            record.update(
                round=round_, uid=uid, validator=self.hotkey, tier=task.tier,
                instruction_count=task.instruction_count, w=round(w, 6), s=round(s, 6),
            )
            self.append(self.verdict_log, record)
        return batch_score(scored)

    async def set_weights(self, client: bt.Client, uids: list[int], weights: list[float]):
        """SetWeights, waiting out the chain's weights rate limit (SDK preflight raises on it)."""
        intent = bt.SetWeights(netuid=self.args.netuid, uids=uids, weights=weights)
        deadline = time.monotonic() + self.args.max_wait
        while True:
            try:
                return await client.execute(intent, self.wallet)
            except bt.ChainError as e:
                if "rate limit" not in str(e) or time.monotonic() > deadline:
                    raise
                log.info("waiting out the weights rate limit: %s", e)
                await asyncio.sleep(5)

    async def run_round(self, client: bt.Client, session: aiohttp.ClientSession, round_: int) -> WeightVector:
        mg = await client.subnets.metagraph(self.args.netuid, commitments=False)
        burn = mg.by_hotkey(mg.owner_hotkey)
        if burn is None:
            raise SystemExit("subnet owner hotkey holds no uid; cannot route the burn")
        miners = [n for n in mg.neurons if n.uid != burn.uid and n.hotkey != self.hotkey]
        timeout = min(self.args.max_wait, self.cfg.deadline_blocks * await client.block_time())
        log.info("round %d at block %d: %d miners, burn uid %d, answer timeout %.0fs", round_, mg.block, len(miners), burn.uid, timeout)

        batches = await asyncio.gather(
            *(
                self.score_miner(session, round_, n.uid, n.hotkey, n.axon, mg.block + self.cfg.deadline_blocks, timeout)
                for n in miners
            )
        )
        running = {}
        for n, b in zip(miners, batches):
            s = update_running(self.scores.get(n.uid, n.hotkey), b, self.cfg)
            self.scores.set(n.uid, n.hotkey, s, round_)
            running[n.uid] = s
            log.info("uid %d %s B=%.4f S=%.4f", n.uid, n.hotkey[:8], b, s)
        self.scores.save()

        wv = compute_weights(running, burn.uid, self.cfg)
        uids = sorted(wv.weights)
        result = await self.set_weights(client, uids, [wv.weights[u] for u in uids])
        self.append(
            self.weight_log,
            {
                "event": "set_weights",
                "round": round_,
                "block": mg.block,
                "validator": self.hotkey,
                "config_hash": self.cfg.config_hash(),
                "batch": {str(n.uid): round(b, 6) for n, b in zip(miners, batches)},
                "running": {str(u): round(s, 6) for u, s in running.items()},
                "q": {str(u): round(q, 6) for u, q in wv.q.items()},
                "utilisation": round(wv.utilisation, 6),
                "burn_uid": wv.burn_uid,
                "weights": {str(u): round(wv.weights[u], 6) for u in uids},
                "success": result.success,
                "message": result.message,
                "extrinsic": getattr(result, "extrinsic_id", None),
            },
        )
        log.info(
            "round %d weights %s U=%.4f -> success=%s %s",
            round_, {u: round(wv.weights[u], 4) for u in uids}, wv.utilisation, result.success, result.message,
        )
        return wv

    async def run(self) -> None:
        async with bt.Client(self.args.network) as client, aiohttp.ClientSession() as session:
            await self.commit_config(client)
            done = 0
            last_round = self.scores.last_round
            tempo = self.args.tempo or self.cfg.tempo_blocks
            while self.args.rounds == 0 or done < self.args.rounds:
                round_ = await client.block() // tempo
                if round_ != last_round:
                    started = time.monotonic()
                    try:
                        await self.run_round(client, session, round_)
                    except Exception:
                        # One bad round (chain hiccup, refused extrinsic) must not stop
                        # the validator; the round still counts as scored.
                        log.exception("round %d failed", round_)
                    log.info("round %d took %.1fs", round_, time.monotonic() - started)
                    last_round = round_
                    done += 1
                await asyncio.sleep(2)


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--wallet", required=True)
    p.add_argument("--hotkey", default="default")
    p.add_argument("--netuid", type=int, required=True)
    p.add_argument("--network", default="ws://127.0.0.1:9944")
    p.add_argument("--state-dir", default="~/.kober-localnet/validator")
    p.add_argument("--rounds", type=int, default=0, help="stop after N rounds (0 = forever)")
    p.add_argument("--tempo", type=int, default=0, help="blocks per round (default: Season config tempo)")
    p.add_argument("--max-wait", type=float, default=60.0, help="cap on seconds to wait for answers")
    p.add_argument("--workers", type=int, default=4, help="parallel compiles")
    p.add_argument("--task-source", choices=["dev"], default="dev")
    args = p.parse_args()
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(name)s %(message)s")

    # The real kober.taskgen / kober.checker plug in here once merged.
    from .dev.checker import GccExactChecker
    from .dev.tasks import DevTaskSource

    validator = Validator(args, DevTaskSource(), GccExactChecker())
    asyncio.run(validator.run())


if __name__ == "__main__":
    main()
