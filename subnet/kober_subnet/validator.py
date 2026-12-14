"""Kober validator neuron.

One round per subnet epoch, keyed by the chain's own epoch counter
(SubnetEpochIndex), so every validator agrees on the round number and its
deadline:

0. check that miners would accept this validator as a caller (permit, no
   axon, a recent weight set, a top stake); if not, or if the round is joined
   too late, set weights from the running scores as they are and score no one,
1. generate every miner's private batch, then self-check the checker on one
   task's own source (a validator-side fault stops here, before any issue),
2. issue all batches with deadline_block = the epoch's start block + 225,
3. poll each miner for signed answers until all are in, with one poll landing
   on the deadline block itself, then keep polling a short grace period only
   to record late answers; each answer is checked as it arrives,
4. once every miner's checks are done, settle the checks the checker could
   not judge, one at a time on the idle pool (see `settle_round`),
5. write the round's verdict lines once (one per (round, hotkey, task_id)),
   store each submitted source and the miner-signed response it came in,
6. update running scores and set weights (the SDK picks commit-reveal when
   the subnet has it on).

A check that fails on the validator's side is recorded NOT_JUDGED and left
out of the batch score, at most max_unjudged_tasks per miner per round; one
miner's failure never touches another's verdicts. At startup the validator
commits the Season config hash on chain, after refusing to run dev-only parts
on anything but a dev chain. Chain errors never stop it: a failed round is
retried while its epoch lasts (same deadline and tasks), and a dropped
connection is reopened with backoff. A watchdog exits the process (the
supervisor restarts it) if two epochs pass with no round started or finished.

State lives under --state-dir/<genesis>-<netuid>-<subnet registration block>/,
so a purged or different chain never shares scores, verdicts or sources.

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
import os
import shutil
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, replace
from pathlib import Path

import bittensor as bt
from bittensor.intents.commitments import commitment_info

from .config import SEASON_1, SeasonConfig
from .dev import NotLocalnet, is_local_endpoint, require_dev_chain
from .interfaces import NOT_JUDGED, Checker, Task, TaskSource, Verdict
from .pool import PoolRefused
from .link import MinerLink, SignedAnswers, loopback_axon, new_session, public_axon
from .miner import CallerPolicy, max_validators, trusted_validators
from .protocol import MAX_SOURCE_BYTES
from .scoring import ScoredTask, WeightVector, batch_score, compute_weights, task_score, task_weight, update_running

log = logging.getLogger("kober.validator")
MAX_BACKOFF_S = 60.0
LEGACY_STATE = ("scores.json", "verdicts.jsonl", "weights.jsonl", "sources")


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
        "status": verdict.status,
        "checker_version": verdict.checker_version,
        "settled": verdict.settled,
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
        self._write(round_, self.entries)
        self.last_round = round_

    def commit(self, round_: int, updates: dict[int, tuple[str, int, float]]) -> None:
        """Apply uid -> (hotkey, registered_at, S) and save; memory changes only once the file is written,
        so a round retried after a failed save never applies its EMA step twice."""
        entries = dict(self.entries)
        for uid, (hotkey, registered_at, value) in updates.items():
            entries[str(uid)] = {"hotkey": hotkey, "registered_at": registered_at, "S": value}
        self._write(round_, entries)
        self.entries, self.last_round = entries, round_

    def _write(self, round_: int, entries: dict) -> None:
        tmp = self.path.with_suffix(".tmp")
        payload = {"chain": self.chain, "last_round": round_, "entries": entries}
        tmp.write_text(json.dumps(payload, indent=1, sort_keys=True))
        tmp.replace(self.path)


class VerdictLog:
    """verdicts.jsonl, written one whole round at a time, at most one line per (round, hotkey, task_id).

    Rounds are appended in order, so the keys already written for a round are
    found by reading the file backwards until an earlier round shows up.
    """

    def __init__(self, path: Path):
        self.path = path
        self._round: int | None = None
        self._keys: set[tuple[str, str]] = set()

    @staticmethod
    def key(record: dict) -> tuple[str, str]:
        return record["hotkey"], record["task_id"]

    def keys(self, round_: int) -> set[tuple[str, str]]:
        if self._round != round_:
            self._round, self._keys = round_, set()
            for line in self._reversed_lines():
                record = json.loads(line)
                if record.get("round") != round_:
                    if isinstance(record.get("round"), int) and record["round"] < round_:
                        break
                    continue
                self._keys.add(self.key(record))
        return self._keys

    def append_round(self, round_: int, records: list[dict]) -> int:
        """Append the records not yet logged for this round; returns how many were written."""
        seen = self.keys(round_)
        fresh = []
        for record in records:
            if self.key(record) not in seen:
                seen.add(self.key(record))
                fresh.append(canonical(record) + "\n")
        if fresh:
            with self.path.open("a") as f:
                f.write("".join(fresh))
        return len(fresh)

    def _reversed_lines(self, chunk: int = 1 << 16):
        if not self.path.exists():
            return
        with self.path.open("rb") as f:
            f.seek(0, os.SEEK_END)
            pos, tail = f.tell(), b""
            while pos > 0:
                step = min(chunk, pos)
                pos -= step
                f.seek(pos)
                parts = (f.read(step) + tail).split(b"\n")
                tail = parts[0]
                for line in reversed(parts[1:]):
                    if line.strip():
                        yield line
            if tail.strip():
                yield tail


class SourceStore:
    """Submitted sources and the miner-signed responses they arrived in, one directory per round.

    sources/r<round>/<sha256>.c is a source, content-addressed;
    sources/r<round>/resp-<sha256>.json holds a poll response's exact body and
    btauth headers, so anyone can check with link.audit_response which hotkey
    sent each answer. Rounds older than `keep_rounds` are deleted.
    """

    def __init__(self, root: Path, keep_rounds: int):
        self.root = root
        self.keep_rounds = keep_rounds
        root.mkdir(parents=True, exist_ok=True)

    def round_dir(self, round_: int) -> Path:
        d = self.root / f"r{round_}"
        d.mkdir(exist_ok=True)
        return d

    def put_source(self, round_: int, source: str) -> str:
        data = source.encode()
        digest = sha256_hex(data)
        path = self.round_dir(round_) / f"{digest}.c"
        if not path.exists():
            path.write_bytes(data)
        return digest

    def put_response(self, round_: int, miner: str, validator: str, signed: SignedAnswers) -> str:
        digest = sha256_hex(signed.body)
        path = self.round_dir(round_) / f"resp-{digest}.json"
        if not path.exists():
            record = {"miner": miner, "validator": validator, "headers": signed.headers, "body": signed.body.decode()}
            path.write_text(canonical(record))
        return digest

    def source_path(self, round_: int, digest: str) -> Path:
        path = self.root / f"r{round_}" / f"{digest}.c"
        return path if path.exists() else self.root / f"{digest}.c"  # flat layout of earlier rounds

    def prune(self, current_round: int) -> list[int]:
        """Delete round directories older than keep_rounds rounds before current_round."""
        dropped = []
        for d in self.root.glob("r*"):
            if d.is_dir() and d.name[1:].isdigit() and int(d.name[1:]) <= current_round - self.keep_rounds:
                shutil.rmtree(d)
                dropped.append(int(d.name[1:]))
        return sorted(dropped)


def chain_key(identity: dict) -> str:
    """Directory name for one chain and subnet: genesis prefix, netuid, subnet registration block."""
    return f"{identity['genesis'][:10]}-{identity['netuid']}-{identity['subnet_registered_at']}"


def adopt_legacy_state(state_dir: Path, chain_dir: Path, identity: dict) -> None:
    """Move state written before per-chain directories into chain_dir, only if its scores are for this chain."""
    scores = state_dir / "scores.json"
    if not scores.exists() or (chain_dir / "scores.json").exists():
        return
    if json.loads(scores.read_text()).get("chain") != identity:
        log.warning("%s is for another chain; leaving it where it is", scores)
        return
    for name in LEGACY_STATE:
        if (state_dir / name).exists():
            (state_dir / name).rename(chain_dir / name)
    log.info("moved this chain's state from %s into %s", state_dir, chain_dir)


@dataclass(frozen=True)
class Outcome:
    """What became of one task: the answer (if any), its verdict, the block it was held at, the response it came in."""

    source: str | None
    verdict: Verdict
    answer_block: int | None = None
    response_sha256: str | None = None


@dataclass(frozen=True)
class MinerResult:
    batch: float | None  # None: no task in the batch was judged, so the running score stays as it is
    records: list[dict]


async def wait_for_block(client, target: int, block_time: float) -> int:
    """Sleep until the chain reaches `target`; returns the block seen (>= target)."""
    while (block := await client.block()) < target:
        await asyncio.sleep(min(target - block, 4) * block_time)
    return block


def load_components(
    task_source: str, checker: str, network: str, cfg: SeasonConfig, pool_dir: str | None = None, ledger: Path | None = None
) -> tuple[TaskSource, Checker]:
    """Build the configured task source and checker. Dev ones refuse non-loopback endpoints here, and
    Validator.require_chain refuses anything but a dev chain once connected (it also refuses a public
    task pool off a dev chain)."""
    if checker == "pending" and task_source == "pool":
        raise SystemExit("--task-source pool needs a real checker: use --checker kober (--checker pending judges nothing)")
    if task_source == "dev" and checker != "dev":
        raise SystemExit("--task-source dev goes with --checker dev (the dev tasks use dev flags, not the Season's)")
    if task_source == "pool":
        if not pool_dir or ledger is None:
            raise SystemExit("--task-source pool needs --pool-dir")
        from .pool import PoolTaskSource

        try:
            source: TaskSource = PoolTaskSource(pool_dir, ledger, cfg)
        except PoolRefused as e:
            raise SystemExit(f"refusing to start: {e}") from None
    elif task_source == "none":
        from .pool import NoTasks

        source = NoTasks()
    else:
        from .dev.tasks import DevTaskSource

        source = DevTaskSource(network, cfg=cfg)
    if checker == "pending":
        from .pending import PendingChecker

        return source, PendingChecker(cfg)
    if checker == "dev":
        from .dev.checker import GccExactChecker

        return source, GccExactChecker(network)
    if checker == "kober":
        from kober.checker import ToolchainError

        from .kober_checker import KoberChecker

        try:
            return source, KoberChecker()
        except ToolchainError as e:
            raise SystemExit(f"refusing to start: --checker kober needs the pinned toolchain on this host: {e}") from None
    raise SystemExit(f"no checker {checker!r} is wired yet (dev, pending, kober)")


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
        self.chain_id: str | None = None
        self.store: SourceStore | None = None
        self.verdicts: VerdictLog | None = None
        self.weight_log: Path | None = None
        self.scores: ScoreBook | None = None
        self.pool = ThreadPoolExecutor(max_workers=args.workers)
        self.reference_failures = 0
        self.round_batches: dict[tuple[int, str], list[Task]] = {}
        self.rounds_done = 0
        self.attempted_round: int | None = None
        self.progress_epoch: int | None = None  # epoch of the last round started or finished
        self.heartbeat = time.monotonic()
        self.exit = os._exit
        self.colocated = frozenset(getattr(args, "colocated_miner", None) or ())

    def bind_chain(self, identity: dict) -> None:
        """Point scores, verdicts, sources and the weights log at this chain's own directory."""
        self.chain_id = chain_key(identity)
        d = self.state_dir / self.chain_id
        d.mkdir(parents=True, exist_ok=True)
        adopt_legacy_state(self.state_dir, d, identity)
        self.scores = ScoreBook(d / "scores.json", identity)
        self.store = SourceStore(d / "sources", self.args.keep_source_rounds)
        self.verdicts = VerdictLog(d / "verdicts.jsonl")
        self.weight_log = d / "weights.jsonl"
        log.info("state for chain %s in %s", self.chain_id, d)

    def append(self, path: Path, record: dict) -> None:
        with path.open("a") as f:
            f.write(canonical(record) + "\n")

    async def require_chain(self, client: bt.Client) -> None:
        """Dev-only parts (or a checker other than the Season's pin) run on a dev chain only."""
        dev = [type(c).__name__ for c in (self.task_source, self.checker) if getattr(c, "dev_only", False)]
        if self.checker.version != self.cfg.checker_version:
            dev.append(f"checker {self.checker.version!r} (the Season pins {self.cfg.checker_version!r})")
        if getattr(self.args, "allow_private_axons", False):
            dev.append("--allow-private-axons")
        if dev:
            await require_dev_chain(client, self.args.network, ", ".join(dev))
            log.warning("dev-only parts allowed on this dev chain (sudo //Alice, not testnet or finney): %s", dev)
        if getattr(self, "colocated", ()):
            log.warning("co-located miners: loopback axons allowed for %s; their verdicts are marked colocated",
                        sorted(h[:8] for h in self.colocated))
        check_chain = getattr(self.task_source, "check_chain", None)
        if check_chain is not None:
            try:
                await require_dev_chain(client, self.args.network, "a public task pool")
                dev_chain = True
            except NotLocalnet:
                dev_chain = False
            check_chain(dev_chain)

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

    async def _check_once(self, task: Task, source: str) -> Verdict:
        try:
            return await asyncio.get_running_loop().run_in_executor(self.pool, self.checker.check, task, source)
        except Exception as e:
            log.exception("checker raised on task %s", task.task_id)
            return Verdict(False, 0.0, f"checker_error:{type(e).__name__}", self.checker.version, NOT_JUDGED)

    async def check(self, task: Task, source: str) -> Verdict:
        """First check of one answer, as it arrives (concurrently with other answers). A NOT_JUDGED
        result is settled by `settle_round`, once every miner's checks are done."""
        if len(source.encode()) > MAX_SOURCE_BYTES:
            return Verdict(False, 0.0, "too_large", self.checker.version)
        return await self._check_once(task, source)

    async def settle(self, task: Task, source: str, may_exclude: bool) -> Verdict:
        """Second look at a NOT_JUDGED answer, with nothing else on the pool (`settle_round`).

        Retried once. If still not judged: past the miner's exclusion cap it scores 0 (over_cap);
        otherwise the task's own source is checked right after, under the same quiet conditions,
        and if that is an exact match the fault follows the submission, which scores 0. Only if the
        checker fails its own source too is the task left NOT_JUDGED (excluded from B) as the
        validator's fault.
        """
        verdict = await self._check_once(task, source)
        if verdict.judged:
            return replace(verdict, settled="retried")
        if not may_exclude:
            log.warning("task %s still not judged past the per-miner cap: scored 0", task.task_id)
            return Verdict(False, 0.0, verdict.reject_reason, verdict.checker_version, settled="over_cap")
        reference = await self._check_once(task, task.source)
        if reference.judged and reference.exact:
            log.warning("task %s: the checker fails only on the submission: scored as %s", task.task_id, verdict.reject_reason)
            return Verdict(False, 0.0, verdict.reject_reason, verdict.checker_version, settled="fault_follows_submission")
        self.reference_failures += 1
        log.error("task %s not judged (%s): validator-side fault", task.task_id, verdict.reject_reason)
        return verdict

    async def settle_round(self, client, outcomes: dict[int, dict[str, Outcome]], tasks: dict[int, list[Task]],
                           cutoff: int) -> dict[int, dict]:
        """Phase 2 of a round: settle every NOT_JUDGED first check, one check at a time, after every
        miner's first checks have finished. Nothing a miner sent is still running, so a retry and
        the reference check that follows it see the same quiet host, and one miner's load cannot
        turn another's answers into zeros.

        Miners go in order of fewest unjudged answers, then uid. Each gets cfg.settle_budget_s of
        check time: once spent, its remaining unjudged answers score 0 (over_budget), as an answer
        that is slow on a quiet host is the miner's own. No settle check starts at or after block
        `cutoff`: the rest are left NOT_JUDGED (out_of_time) and those miners are not scored this
        round, so a crowd of bombers can push the weight set past the cutoff by at most one settle
        (a retry and a reference check).
        Updates `outcomes` in place; returns uid -> {"checks", "seconds"} for the weights record.
        """
        spent: dict[int, dict] = {}
        unjudged = {uid: [t for t in tasks[uid] if not o[t.task_id].verdict.judged] for uid, o in outcomes.items()}
        for uid in sorted((u for u in unjudged if unjudged[u]), key=lambda u: (len(unjudged[u]), u)):
            out, used, checks, excluded = outcomes[uid], 0.0, 0, 0
            for t in unjudged[uid]:
                o = out[t.task_id]
                if await client.block() >= cutoff:
                    verdict = replace(o.verdict, settled="out_of_time")
                elif used >= self.cfg.settle_budget_s:
                    verdict = Verdict(False, 0.0, o.verdict.reject_reason, o.verdict.checker_version, settled="over_budget")
                else:
                    started = time.monotonic()
                    verdict = await self.settle(t, o.source, excluded < self.cfg.max_unjudged_tasks)
                    used += time.monotonic() - started
                    checks += 1
                    excluded += not verdict.judged
                out[t.task_id] = replace(o, verdict=verdict)
            spent[uid] = {"checks": checks, "seconds": round(used, 3)}
            if used >= self.cfg.settle_budget_s:
                log.warning("uid %d: settle budget of %.0f s spent", uid, self.cfg.settle_budget_s)
        return spent

    async def self_check(self, task: Task) -> None:
        """Before issuing anything: the checker must judge a task's own source an exact match."""
        verdict = await self._check_once(task, task.source)
        if not (verdict.judged and verdict.exact):
            raise RuntimeError(f"self-check failed on task {task.task_id}: {verdict}")

    async def collect(
        self, client, link: MinerLink, axon: str, hotkey: str, tasks: list[Task], deadline: int, round_: int = 0
    ) -> dict[str, Outcome]:
        """Issue the batch (re-sent each tick until accepted), poll until all answered; task_id -> Outcome.

        Ticks are chain blocks: every poll_blocks, with one tick on the deadline
        block itself. An answer counts on time if the block read just before
        its poll was sent is <= deadline (a miner can stall a response by at
        most link.REQUEST_TIMEOUT); after the deadline, polling goes on for
        late_grace_blocks only to record answers as late. Every answer is
        stored with the signed response it came in. Answers are checked as they
        arrive; the verdicts returned are those first checks, not yet settled.
        """
        no_answer = Verdict(False, 0.0, "no_answer", self.checker.version)
        out = {t.task_id: Outcome(None, no_answer) for t in tasks}
        by_id = {t.task_id: t for t in tasks}
        pending = set(by_id)
        checks: dict[str, asyncio.Future] = {}
        block_time = await client.block_time()
        stop = deadline + self.args.late_grace_blocks
        accepted = False
        block = await client.block()
        while pending and block <= stop:
            if not accepted:
                if block > deadline:
                    break
                accepted = await link.issue(axon, hotkey, [t.request for t in tasks])
            else:
                held = block  # read just before this poll goes out
                got = await link.poll(axon, hotkey, sorted(pending))
                if got and got.answers:
                    response = self.store.put_response(round_, hotkey, self.hotkey, got)
                    for task_id, source in got.answers.items():
                        pending.discard(task_id)
                        if len(source.encode()) > MAX_SOURCE_BYTES:  # only its hash is logged
                            out[task_id] = Outcome(source, Verdict(False, 0.0, "too_large", self.checker.version), held, response)
                            continue
                        self.store.put_source(round_, source)
                        if held > deadline:
                            out[task_id] = Outcome(source, Verdict(False, 0.0, "late", self.checker.version), held, response)
                            continue
                        checks[task_id] = asyncio.ensure_future(self.check(by_id[task_id], source))
                        out[task_id] = Outcome(source, no_answer, held, response)
            if not pending or block >= stop:
                break
            target = block + self.args.poll_blocks
            target = min(target, deadline) if block < deadline else min(target, stop)
            block = await wait_for_block(client, target, block_time)
        for task_id, fut in checks.items():
            out[task_id] = replace(out[task_id], verdict=await fut)
        return out

    def miner_result(self, round_: int, n, tasks: list[Task], outcomes: dict[str, Outcome], deadline: int) -> MinerResult:
        """One miner's batch score B over its judged tasks, and its verdict lines. A miner with an answer
        left out_of_time is not scored this round."""
        scored, records = [], []
        for task in tasks:
            o = outcomes[task.task_id]
            v = o.verdict
            w = task_weight(task.instruction_count, task.tier, self.cfg)
            s = task_score(v.exact, v.m, v.reject_reason is not None, self.cfg) if v.judged else None
            if s is not None:
                scored.append(ScoredTask(weight=w, score=s))
            record = verdict_record(task, n.hotkey, v, o.source)
            record.update(
                chain=self.chain_id, round=round_, uid=n.uid, validator=self.hotkey, tier=task.tier,
                instruction_count=task.instruction_count, w=round(w, 6), s=None if s is None else round(s, 6),
                deadline_block=deadline, answer_block=o.answer_block, response_sha256=o.response_sha256,
            )
            if n.hotkey in getattr(self, "colocated", ()):
                record["colocated"] = True
            records.append(record)
        unsettled = any(outcomes[t.task_id].verdict.settled == "out_of_time" for t in tasks)
        return MinerResult(batch_score(scored) if scored and not unsettled else None, records)

    def axon_allowed(self, n) -> bool:
        """Refuse miners whose published address is not a public IP, unless localnet mode allows it.

        A hotkey named with --colocated-miner may publish a loopback address: it runs on this
        validator's own host (a demo with no public miner host). Only loopback, only those hotkeys,
        and every verdict and weights record says so.
        """
        if getattr(self.args, "allow_private_axons", False) or public_axon(n.axon):
            return True
        if getattr(n, "hotkey", None) in getattr(self, "colocated", ()) and loopback_axon(n.axon):
            return True
        log.warning("uid %d publishes %r, not a public ip:port: skipped", n.uid, n.axon)
        return False

    async def too_late(self, client, round_: int, epoch_start: int) -> bool:
        """True once issuing would cut the miners' window by more than max_issue_lag blocks
        (a mid-epoch start or a late retry); that round is not scored."""
        block = await client.block()
        if block - epoch_start <= self.args.max_issue_lag:
            return False
        log.warning(
            "round %d: block %d is %d blocks into the epoch (limit %d); not scoring it",
            round_, block, block - epoch_start, self.args.max_issue_lag,
        )
        return True

    async def accepted_as_caller(self, client, mg, status: dict) -> bool:
        """Would miners on the default CallerPolicy (with --min-validator-stake) take tasks from this validator now?"""
        cap = await max_validators(client, self.args.netuid)
        policy = CallerPolicy(min_stake=self.args.min_validator_stake)
        return self.hotkey in trusted_validators(mg.neurons, status["block"], status["tempo"], policy, cap)

    async def batches(self, round_: int, serving: list) -> list[list[Task]]:
        """Each serving miner's batch for this round; a retry of the round reuses the same tasks
        (a miner takes one batch per validator per epoch)."""
        if any(r != round_ for r, _ in self.round_batches):
            self.round_batches = {}
        missing = [n.hotkey for n in serving if (round_, n.hotkey) not in self.round_batches]
        loop = asyncio.get_running_loop()
        if getattr(self.task_source, "finite", False):
            # A finite pool: who gets a shortfall must not depend on thread scheduling, so issue one
            # hotkey at a time in a fixed order (sha256 of round and hotkey).
            order = sorted(missing, key=lambda h: sha256_hex(f"{round_}|{h}".encode()))
            got = {h: await loop.run_in_executor(self.pool, self.task_source.batch, h, round_) for h in order}
            made = [got[h] for h in missing]
        else:
            made = await asyncio.gather(*(loop.run_in_executor(self.pool, self.task_source.batch, h, round_) for h in missing))
        self.round_batches.update({(round_, h): b for h, b in zip(missing, made)})
        return [self.round_batches[(round_, n.hotkey)] for n in serving]

    POOL_LOW_TEMPOS = 3  # warn when the pool covers fewer than this many more rounds at the current rate

    def pool_remaining(self) -> int | None:
        remaining = getattr(self.task_source, "remaining", None)
        return remaining() if remaining else None

    def warn_if_pool_low(self, round_: int, serving: int) -> None:
        left = self.pool_remaining()
        need = self.cfg.batch_size * serving * self.POOL_LOW_TEMPOS
        if left is not None and left < need:
            log.warning("round %d: %d pool tasks left, under %d (%d rounds of %d serving miners)",
                        round_, left, need, self.POOL_LOW_TEMPOS, serving)

    def weights_record(self, round_: int, epoch_start: int, block: int, deadline: int, burn_uid: int,
                       running: dict[int, float], batch: dict, wv: WeightVector, **extra) -> dict:
        remaining = self.pool_remaining()
        if remaining is not None:
            extra["pool_remaining"] = remaining
        if getattr(self, "colocated", ()):
            extra["colocated_miners"] = sorted(self.colocated)
        return {
            "event": "set_weights",
            "round": round_,
            "chain": self.chain_id,
            "epoch_start_block": epoch_start,
            "block": block,
            "deadline_block": deadline,
            "validator": self.hotkey,
            "config_hash": self.cfg.config_hash(),
            **extra,
            "batch": batch,
            "running": {str(u): round(s, 6) for u, s in running.items()},
            "q": {str(u): round(q, 6) for u, q in wv.q.items()},
            "utilisation": round(wv.utilisation, 6),
            "burn_uid": wv.burn_uid,
            "weights": {str(u): round(w, 6) for u, w in sorted(wv.weights.items())},
        }

    async def hold_weights(self, client, round_: int, epoch_start: int, deadline: int, burn_uid: int, miners: list,
                           reason: str) -> tuple[WeightVector, dict]:
        """Weights from the running scores as they stand, no one scored: keeps this validator's
        weight set (last_update) fresh without turning its own absence into every miner's zero."""
        running = {n.uid: self.scores.get(n.uid, n.hotkey, n.block_at_registration) for n in miners}
        wv = compute_weights(running, burn_uid, self.cfg)
        log.info("round %d: %s; setting weights from the running scores, scoring no one", round_, reason)
        record = self.weights_record(
            round_, epoch_start, await client.block(), deadline, burn_uid, running, {}, wv, scored=False, reason=reason,
        )
        return wv, record

    async def score_round(self, client: bt.Client, link: MinerLink, round_: int) -> tuple[WeightVector, dict] | None:
        """Score one epoch's round (or hold the weights as they are); None once the epoch has passed."""
        status = await client.read("epoch_status", netuid=self.args.netuid)
        if status["epoch_index"] != round_:
            log.warning("round %d: the chain is at epoch %d; skipping", round_, status["epoch_index"])
            return None
        epoch_start = status["last_epoch_block"]
        deadline = epoch_start + self.cfg.deadline_blocks
        mg = await client.subnets.metagraph(self.args.netuid, commitments=False)
        burn = mg.by_hotkey(mg.owner_hotkey)
        if burn is None:
            raise RuntimeError("subnet owner hotkey holds no uid; cannot route the burn")
        miners = [n for n in mg.neurons if n.uid != burn.uid and n.hotkey != self.hotkey]
        dropped = self.scores.prune({n.uid: (n.hotkey, n.block_at_registration) for n in miners})
        if dropped:
            log.info("dropped running scores of uids %s (deregistered or re-registered)", dropped)

        if not await self.accepted_as_caller(client, mg, status):
            return await self.hold_weights(client, round_, epoch_start, deadline, burn.uid, miners,
                                           "not an active validator yet (miners would refuse its tasks)")
        if await self.too_late(client, round_, epoch_start):
            return await self.hold_weights(client, round_, epoch_start, deadline, burn.uid, miners, "joined too late")
        serving = [n for n in miners if n.axon and self.axon_allowed(n)]
        batches = await self.batches(round_, serving)
        issued = [(n, b) for n, b in zip(serving, batches) if b]
        if serving and not issued:
            # Someone could be served and the task source gave nothing: hold. With no serving miner at all the
            # round goes on as on main (every miner B = 0, so a miner that stopped serving decays).
            return await self.hold_weights(client, round_, epoch_start, deadline, burn.uid, miners,
                                           "no tasks issued (the task source has none to give)")
        unissued = {n.uid for n, b in zip(serving, batches) if not b}
        if unissued:
            log.warning("round %d: no tasks left for uids %s; they are not scored this round", round_, sorted(unissued))
        self.warn_if_pool_low(round_, len(serving))
        serving, batches = [n for n, _ in issued], [b for _, b in issued]
        tasks = {
            n.uid: [replace(t, request=replace(t.request, deadline_block=deadline)) for t in batch]
            for n, batch in zip(serving, batches)
        }
        reference = tasks[serving[0].uid][0] if serving and tasks[serving[0].uid] else None
        if reference is not None:
            await self.self_check(reference)

        if await self.too_late(client, round_, epoch_start):
            # A pool source has already recorded these batches as issued; they are never reissued, so this
            # round's tasks are lost. That errs on the safe side of "never issue a task twice".
            return await self.hold_weights(client, round_, epoch_start, deadline, burn.uid, miners, "joined too late")
        issue_block = await client.block()
        log.info(
            "round %d: epoch start %d, issue at block %d, %d miners (%d serving), burn uid %d, answers due by block %d",
            round_, epoch_start, issue_block, len(miners), len(serving), burn.uid, deadline,
        )
        self.reference_failures = 0
        collected = await asyncio.gather(
            *(self.collect(client, link, n.axon, n.hotkey, tasks[n.uid], deadline, round_) for n in serving),
            return_exceptions=True,
        )
        outcomes = {n.uid: c for n, c in zip(serving, collected) if not isinstance(c, BaseException)}
        settle_cutoff = epoch_start + status["tempo"] - self.args.settle_margin_blocks
        settle = await self.settle_round(client, outcomes, tasks, settle_cutoff)
        if self.reference_failures and reference is not None:
            # Every check is done, so this runs on an idle pool: a checker that fails its own
            # source now is broken for everyone, and the round is not scored.
            await self.self_check(reference)
        by_uid: dict[int, MinerResult | BaseException] = {}
        records, errors = [], {}
        for n, c in zip(serving, collected):
            if isinstance(c, BaseException):
                log.error("uid %d: scoring failed, running score left as is", n.uid, exc_info=c)
                errors[str(n.uid)] = f"{type(c).__name__}: {c}"
                by_uid[n.uid] = c
            else:
                by_uid[n.uid] = r = self.miner_result(round_, n, tasks[n.uid], outcomes[n.uid], deadline)
                records.extend(r.records)
        written = self.verdicts.append_round(round_, records)

        updates, running, batch = {}, {}, {}
        for n in miners:
            previous = self.scores.get(n.uid, n.hotkey, n.block_at_registration)
            r = by_uid.get(n.uid)
            if n.uid in unissued:
                b = None  # the task source had nothing for it: the validator's shortfall, not a zero
            elif r is None:
                b = 0.0  # no axon: nothing issued, B = 0
            elif isinstance(r, BaseException) or r.batch is None:
                b = None
            else:
                b = r.batch
            s = previous if b is None else update_running(previous, b, self.cfg)
            updates[n.uid] = (n.hotkey, n.block_at_registration, s)
            running[n.uid] = s
            batch[str(n.uid)] = None if b is None else round(b, 6)
            log.info("uid %d %s B=%s S=%.4f", n.uid, n.hotkey[:8], "not scored" if b is None else f"{b:.4f}", s)
        self.scores.commit(round_, updates)  # the last step that may fail: a retry must not repeat the EMA step
        try:
            pruned = self.store.prune(round_)
        except OSError:
            log.exception("could not prune stored sources")
        else:
            if pruned:
                log.info("pruned stored sources of rounds %s", pruned)

        wv = compute_weights(running, burn.uid, self.cfg)
        record = self.weights_record(
            round_, epoch_start, issue_block, deadline, burn.uid, running, batch, wv,
            scored=True, verdict_lines=written, errors=errors,
            settle={"cutoff_block": settle_cutoff, "budget_s": self.cfg.settle_budget_s,
                    "spent": {str(u): s for u, s in settle.items()}},
        )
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
        self.progress_epoch = round_
        try:
            await self._run_round(client, link, round_, started)
        finally:
            self.progress_epoch = max(round_, await self.epoch_index(client) or round_)

    async def _run_round(self, client: bt.Client, link: MinerLink, round_: int, started: float) -> None:
        scored = await self.retry_in_epoch(client, round_, "scoring", lambda: self.score_round(client, link, round_))
        if scored is None:
            return
        wv, record = scored
        result = await self.retry_in_epoch(client, round_, "set_weights", lambda: self.set_weights(client, wv))
        record.update(  # a failed result is falsy, so test for None
            success=result is not None and bool(result.success),
            message="abandoned" if result is None else result.message,
            extrinsic=getattr(result, "extrinsic_id", None),
        )
        self.append(self.weight_log, record)
        log.info(
            "round %d %s weights %s U=%.4f -> success=%s %s (%.1fs)",
            round_, "scored" if record["scored"] else "held", {u: round(w, 4) for u, w in sorted(wv.weights.items())},
            wv.utilisation, record["success"], record["message"], time.monotonic() - started,
        )

    async def watchdog(self, client: bt.Client) -> None:
        """Exit (the supervisor restarts the process) once the chain is two epochs past the last
        round started or finished: a round that never returns would otherwise stall silently."""
        while True:
            epoch = await self.epoch_index(client)
            if epoch is not None and self.progress_epoch is not None and epoch >= self.progress_epoch + 2:
                log.critical(
                    "no round started or finished since epoch %d and the chain is at epoch %d: exiting for a restart",
                    self.progress_epoch, epoch,
                )
                self.exit(1)
                return
            await asyncio.sleep(self.args.watchdog_seconds)

    async def pulse(self) -> None:
        while True:
            self.heartbeat = time.monotonic()
            await asyncio.sleep(1)

    def loop_monitor(self, limit_s: float) -> None:
        """Thread: exit if the event loop itself has not run for limit_s (the watchdog would not run either)."""
        while True:
            time.sleep(limit_s / 4)
            stalled = time.monotonic() - self.heartbeat
            if stalled > limit_s:
                log.critical("event loop stalled for %.0f s: exiting for a restart", stalled)
                self.exit(1)
                return

    async def serve(self, client: bt.Client, link: MinerLink) -> None:
        status = await client.read("epoch_status", netuid=self.args.netuid)
        if status["tempo"] != self.cfg.tempo_blocks:
            log.warning("chain tempo %d differs from the Season's %d", status["tempo"], self.cfg.tempo_blocks)
        self.progress_epoch = status["epoch_index"]
        watchdog = asyncio.ensure_future(self.watchdog(client))
        try:
            while self.args.rounds == 0 or self.rounds_done < self.args.rounds:
                round_ = await self.epoch_index(client)
                if round_ is not None and round_ not in (self.scores.last_round, self.attempted_round):
                    self.attempted_round = round_
                    await self.run_round(client, link, round_)
                    self.rounds_done += 1
                await asyncio.sleep(2)
        finally:
            watchdog.cancel()

    async def chain_identity(self, client: bt.Client) -> dict:
        """Genesis hash plus the subnet's registration block: a purged dev chain keeps
        its genesis hash, and a netuid can be dissolved and re-registered."""
        genesis = await client.query(("System", "BlockHash"), [0])
        registered = await client.query(("SubtensorModule", "NetworkRegisteredAt"), [self.args.netuid])
        return {"genesis": str(genesis), "netuid": self.args.netuid, "subnet_registered_at": int(registered or 0)}

    async def run(self) -> None:
        """Keep a chain session open; on any session failure reconnect with backoff."""
        pulse = asyncio.ensure_future(self.pulse())
        try:
            await self._run()
        finally:
            pulse.cancel()

    async def _run(self) -> None:
        backoff = 1.0
        while True:
            try:
                async with bt.Client(self.args.network, retry_forever=True) as client, new_session() as session:
                    await self.require_chain(client)
                    self.bind_chain(await self.chain_identity(client))
                    await self.commit_config(client)
                    backoff = 1.0
                    await self.serve(client, MinerLink(self.wallet, session))
                    return
            except (NotLocalnet, PoolRefused):
                raise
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
    p.add_argument("--task-source", choices=["dev", "pool", "none"], required=True,
                   help="dev: public-seed templates, localnet only; pool: a directory of private pre-generated "
                        "tasks (--pool-dir); none: issue nothing, every round holds its weights")
    p.add_argument("--checker", choices=["dev", "pending", "kober"], required=True,
                   help="dev: token-blacklist GCC checker, localnet only; pending: judges nothing (use with --task-source none); "
                        "kober: the real checker (kober.checker, pinned GCC 13; x86-64 Season hosts only)")
    p.add_argument("--pool-dir", help="the task pool for --task-source pool (what kober.taskgen.measure --emit writes)")
    p.add_argument("--state-dir", default="~/.kober-localnet/validator")
    p.add_argument("--rounds", type=int, default=0, help="stop after N rounds (0 = forever)")
    p.add_argument("--poll-blocks", type=int, default=8, help="blocks between answer polls")
    p.add_argument("--late-grace-blocks", type=int, default=25,
                   help="keep polling this long after the deadline, only to record late answers")
    p.add_argument("--max-issue-lag", type=int, default=50,
                   help="skip a round rather than issue it more than this many blocks after its epoch started")
    p.add_argument("--keep-source-rounds", type=int, default=24,
                   help="rounds of stored sources and signed responses to keep (24 is a day on testnet)")
    p.add_argument("--settle-margin-blocks", type=int, default=20,
                   help="start no settle check later than this many blocks before the epoch ends")
    p.add_argument("--workers", type=int, default=4, help="parallel compiles")
    p.add_argument("--min-validator-stake", type=float, default=CallerPolicy().min_stake,
                   help="the miners' absolute caller floor in alpha, for this validator's own eligibility check")
    p.add_argument("--watchdog-seconds", type=float, default=10.0, help="how often the watchdog reads the epoch")
    p.add_argument("--loop-stall-seconds", type=float, default=300.0,
                   help="exit if the event loop has not run for this long")
    p.add_argument("--allow-private-axons", action="store_true",
                   default=os.environ.get("KOBER_ALLOW_PRIVATE_AXONS") == "1",
                   help="localnet only: also send to private and loopback miner addresses (env KOBER_ALLOW_PRIVATE_AXONS=1)")
    p.add_argument("--colocated-miner", action="append", default=[], metavar="HOTKEY",
                   help="a miner hotkey running on this validator's host that may publish a loopback axon "
                        "(127.0.0.0/8); repeatable. Its verdicts are recorded with colocated=true")
    args = p.parse_args()
    if args.allow_private_axons and not is_local_endpoint(args.network):
        raise SystemExit("refusing to start: --allow-private-axons is for a local chain only")
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(name)s %(message)s")
    ledger = Path(args.state_dir).expanduser() / "pool-ledger.json"
    task_source, checker = load_components(args.task_source, args.checker, args.network, SEASON_1, args.pool_dir, ledger)
    validator = Validator(args, task_source, checker)
    threading.Thread(target=validator.loop_monitor, args=(args.loop_stall_seconds,), daemon=True).start()
    try:
        asyncio.run(validator.run())
    except (NotLocalnet, PoolRefused) as e:
        raise SystemExit(f"refusing to start: {e}") from None


if __name__ == "__main__":
    main()
