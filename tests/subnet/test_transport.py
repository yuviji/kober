"""The asynchronous miner protocol, the caller gate and the dev-only guard, without a chain.

A real Miner app runs in-process (aiohttp TestServer); a fake client stands
in for the metagraph and the block counter.
"""

import argparse
import asyncio
import base64
import shutil
import time
from dataclasses import replace
from types import SimpleNamespace

import aiohttp
import bittensor as bt
import pytest
from aiohttp import web
from aiohttp.test_utils import TestServer
from bittensor.balance import Balance
from bittensor.keyfiles import Keypair
from kober_subnet.config import SEASON_1
from kober_subnet.dev import NotLocalnet, is_local_endpoint
from kober_subnet.interfaces import Task, Verdict
from kober_subnet.link import MinerLink, audit_response, new_session, public_axon
from kober_subnet.miner import CallerPolicy, Miner, trusted_validators
from kober_subnet.protocol import ANSWERS_PATH, MAX_SOURCE_BYTES, RESPONSE_METHOD, TASKS_PATH, AnswerSet, TaskRequest
from kober_subnet.validator import Validator, chain_key, load_components

VALIDATOR = Keypair.create_from_uri("//Alice")
MINER = Keypair.create_from_uri("//Bob")
STAKED_MINER = Keypair.create_from_uri("//Charlie")  # permit, a big stake, and an axon: a miner
OTHER_VALIDATOR = Keypair.create_from_uri("//Eve")
OUTSIDER = Keypair.create_from_uri("//Ferdie")
STALE_VALIDATOR = Keypair.create_from_uri("//Dave")  # permit and stake, no weight set for 3 tempos
TINY_VALIDATOR = Keypair.create_from_uri("//Two")  # permit, active, under 1% of the eligible stake
HEAD = 10_000
TEMPO = 360
EPOCH = HEAD - 100  # the current epoch's start block (LastEpochBlock)
DEADLINE = EPOCH + SEASON_1.deadline_blocks
MAX_VALIDATORS = 64
POLICY = CallerPolicy(min_stake=10.0, min_share=0.01, top_k=16, active_tempos=2)  # 720 blocks


def neuron(kp, permit, alpha, axon=None, last_update=HEAD - 100):
    return SimpleNamespace(
        hotkey=kp.ss58_address, validator_permit=permit, alpha_stake=Balance.from_alpha(alpha, netuid=2),
        axon=axon, last_update=last_update,
    )


NEURONS = [
    neuron(VALIDATOR, True, 2660.0),
    neuron(OTHER_VALIDATOR, True, 5000.0),
    neuron(STAKED_MINER, True, 5000.0, axon="10.0.0.3:8101", last_update=HEAD - 5),
    neuron(STALE_VALIDATOR, True, 9000.0, last_update=HEAD - 3 * TEMPO),
    neuron(TINY_VALIDATOR, True, 50.0),
    neuron(MINER, False, 0.0, axon="10.0.0.2:8101"),
    neuron(OUTSIDER, False, 0.0),
]


class FakeChain:
    """Metagraph and epoch status for the miner's caller gate; a scripted block counter for the validator.

    block() returns the scripted blocks in order, then counts up by one per call. The epoch
    starts at `epoch_start`, so the miner expects deadline_block = epoch_start + 225.
    """

    def __init__(self, blocks=None, epoch_start=EPOCH):
        self.subnets = SimpleNamespace(metagraph=self._metagraph)
        self.blocks = list(blocks or [])
        self.last = HEAD
        self.epoch_start = epoch_start

    async def _metagraph(self, netuid, commitments=False):
        return SimpleNamespace(neurons=NEURONS)

    async def read(self, what, netuid=None):
        assert what == "epoch_status"
        return {"block": HEAD, "tempo": TEMPO, "epoch_index": 1, "last_epoch_block": self.epoch_start}

    async def query(self, key, params):
        assert key == ("SubtensorModule", "MaxAllowedValidators")
        return MAX_VALIDATORS

    async def block(self):
        self.last = self.blocks.pop(0) if self.blocks else self.last + 1
        return self.last

    async def block_time(self):
        return 0.001


class ClockChain(FakeChain):
    """Blocks follow the wall clock: one every `block_time` seconds from `start`."""

    def __init__(self, start: int, block_time: float = 0.05, epoch_start=EPOCH):
        super().__init__(epoch_start=epoch_start)
        self.start, self.t0, self.bt = start, time.monotonic(), block_time

    async def block(self):
        return self.start + int((time.monotonic() - self.t0) / self.bt)

    async def block_time(self):
        return self.bt


def task(i: int, deadline: int = DEADLINE, tier: str = "O2") -> Task:
    req = TaskRequest(
        task_id=f"t{i}", round=1, object_b64=base64.b64encode(b"\x7fELF").decode(), symbol=f"fn_{i}",
        tier=tier, flags=("-O2",), context_header="", deadline_block=deadline,
    )
    return Task(request=req, instruction_count=16, source="")


def strategy(source_of=lambda t: f"int {t.symbol}(void) {{ return 0; }}\n"):
    return SimpleNamespace(solve=lambda t, hotkey: source_of(t))


async def serve(app: web.Application):
    server = TestServer(app, host="127.0.0.1")
    await server.start_server()
    return server, f"127.0.0.1:{server.port}"


async def start_miner(strat=None, chain=None, offsets=(), signer=MINER, cfg=SEASON_1):
    miner = Miner(signer, 2, strat or strategy(), "test", POLICY, offsets, cfg)
    miner.client = chain or FakeChain()
    server, axon = await serve(miner.app())
    return miner, server, axon


async def until_done(miner):
    while not all(j.done() for j in miner.jobs()):
        await asyncio.sleep(0.01)


def test_trusted_validators_are_active_axonless_top_stakes():
    assert trusted_validators(NEURONS, HEAD, TEMPO, POLICY) == {VALIDATOR.ss58_address, OTHER_VALIDATOR.ss58_address}


def test_a_miner_with_a_permit_and_a_big_stake_is_refused():
    """A relaying miner must publish an axon to receive its own tasks; that alone disqualifies it."""
    assert STAKED_MINER.ss58_address not in trusted_validators(NEURONS, HEAD, TEMPO, POLICY)
    without_axon = [n if n.hotkey != STAKED_MINER.ss58_address else neuron(STAKED_MINER, True, 5000.0) for n in NEURONS]
    assert STAKED_MINER.ss58_address in trusted_validators(without_axon, HEAD, TEMPO, POLICY)


def test_a_validator_that_stopped_setting_weights_is_refused():
    assert STALE_VALIDATOR.ss58_address not in trusted_validators(NEURONS, HEAD, TEMPO, POLICY)
    assert STALE_VALIDATOR.ss58_address in trusted_validators(NEURONS, HEAD, TEMPO, replace(POLICY, active_tempos=4))


def test_the_stake_bar_is_relative_to_the_eligible_stake():
    assert TINY_VALIDATOR.ss58_address not in trusted_validators(NEURONS, HEAD, TEMPO, POLICY)  # 50 < 1% of 7710
    assert TINY_VALIDATOR.ss58_address in trusted_validators(NEURONS, HEAD, TEMPO, replace(POLICY, min_share=0.005))
    assert trusted_validators(NEURONS, HEAD, TEMPO, replace(POLICY, top_k=1)) == {OTHER_VALIDATOR.ss58_address}
    assert trusted_validators(NEURONS, HEAD, TEMPO, replace(POLICY, min_stake=3000.0)) == {OTHER_VALIDATOR.ss58_address}


def test_top_k_defaults_to_the_chains_max_validators():
    default = replace(POLICY, top_k=None)
    assert trusted_validators(NEURONS, HEAD, TEMPO, default, max_validators=1) == {OTHER_VALIDATOR.ss58_address}
    assert trusted_validators(NEURONS, HEAD, TEMPO, default, max_validators=MAX_VALIDATORS) == trusted_validators(
        NEURONS, HEAD, TEMPO, POLICY
    )
    with pytest.raises(ValueError):
        trusted_validators(NEURONS, HEAD, TEMPO, default)


def test_issue_then_poll_returns_signed_answers():
    async def go():
        miner, server, axon = await start_miner()
        async with aiohttp.ClientSession() as session:
            link = MinerLink(VALIDATOR, session)
            assert await link.issue(axon, MINER.ss58_address, [task(1).request, task(2).request])
            await until_done(miner)
            got = await link.poll(axon, MINER.ss58_address, ["t1", "t2", "t9"])
        await server.close()
        return got

    got = asyncio.run(go())
    assert got.answers == {"t1": "int fn_1(void) { return 0; }\n", "t2": "int fn_2(void) { return 0; }\n"}
    assert got.notes == {"strategy": "test"}


def test_staked_permit_holder_serving_an_axon_gets_403():
    async def go():
        miner, server, axon = await start_miner()
        async with aiohttp.ClientSession() as session:
            body = b'{"tasks": []}'
            headers = bt.http_auth.sign(STAKED_MINER, method="POST", path=TASKS_PATH, body=body, receiver_ss58=MINER.ss58_address)
            async with session.post(f"http://{axon}{TASKS_PATH}", data=body, headers=headers) as resp:
                status = resp.status
            relayed = await MinerLink(STAKED_MINER, session).issue(axon, MINER.ss58_address, [task(1).request])
        await server.close()
        return status, relayed, miner.jobs()

    status, relayed, jobs = asyncio.run(go())
    assert status == 403
    assert relayed is False and not jobs


def test_unsigned_request_gets_401():
    async def go():
        _, server, axon = await start_miner()
        async with (
            aiohttp.ClientSession() as session,
            session.post(f"http://{axon}{ANSWERS_PATH}", data=b'{"task_ids": []}') as resp,
        ):
            status = resp.status
        await server.close()
        return status

    assert asyncio.run(go()) == 401


def test_answers_are_kept_per_validator():
    async def go():
        miner, server, axon = await start_miner()
        async with aiohttp.ClientSession() as session:
            assert await MinerLink(VALIDATOR, session).issue(axon, MINER.ss58_address, [task(1).request])
            await until_done(miner)
            other = await MinerLink(OTHER_VALIDATOR, session).poll(axon, MINER.ss58_address, ["t1"])
        await server.close()
        return other

    assert asyncio.run(go()).answers == {}


def test_a_validator_gets_one_batch_per_epoch_with_this_epochs_deadline():
    cap = SEASON_1.batch_size

    async def go():
        miner, server, axon = await start_miner()
        async with new_session() as session:
            mine, other = MinerLink(VALIDATOR, session), MinerLink(OTHER_VALIDATOR, session)
            sent = {
                "first": await mine.issue(axon, MINER.ss58_address, [task(1).request, task(2).request]),
                "re-sent": await mine.issue(axon, MINER.ss58_address, [task(1).request, task(2).request]),
                "second batch": await mine.issue(axon, MINER.ss58_address, [task(3).request]),
                "wrong deadline": await other.issue(axon, MINER.ss58_address, [task(4, DEADLINE + 1).request]),
                "too many": await other.issue(axon, MINER.ss58_address, [task(10 + i).request for i in range(cap + 1)]),
                "other validator": await other.issue(axon, MINER.ss58_address, [task(5).request]),
            }
        await server.close()
        return sent, len(miner.jobs())

    sent, jobs = asyncio.run(go())
    assert sent == {"first": True, "re-sent": True, "second batch": False, "wrong deadline": False,
                    "too many": False, "other validator": True}
    assert jobs == 3


LONG_DEADLINE = EPOCH + SEASON_1.long_horizon_deadline_tempos * TEMPO


def test_a_validator_also_gets_one_long_horizon_batch_per_epoch():
    """Besides its regular batch, a validator may send up to long_horizon_max_tasks tasks of tier long,
    due three tempos after the epoch start; that slot is one batch per epoch too."""
    long_ = lambda i: task(i, LONG_DEADLINE, tier="long").request

    async def go():
        miner, server, axon = await start_miner()
        async with new_session() as session:
            mine = MinerLink(VALIDATOR, session)
            sent = {
                "regular": await mine.issue(axon, MINER.ss58_address, [task(1).request]),
                "long, tier O2": await mine.issue(axon, MINER.ss58_address, [task(2, LONG_DEADLINE).request]),
                "long, too many": await mine.issue(axon, MINER.ss58_address, [long_(3), long_(4), long_(5)]),
                "long": await mine.issue(axon, MINER.ss58_address, [long_(3), long_(4)]),
                "long, re-sent": await mine.issue(axon, MINER.ss58_address, [long_(3), long_(4)]),
                "second long": await mine.issue(axon, MINER.ss58_address, [long_(6)]),
                "mixed deadlines": await mine.issue(axon, MINER.ss58_address, [task(7).request, long_(8)]),
            }
            await until_done(miner)
            got = await mine.poll(axon, MINER.ss58_address, ["t1", "t3", "t4"])
        await server.close()
        return sent, sorted(got.answers)

    sent, answered = asyncio.run(go())
    assert sent == {"regular": True, "long, tier O2": False, "long, too many": False, "long": True,
                    "long, re-sent": True, "second long": False, "mixed deadlines": False}
    assert answered == ["t1", "t3", "t4"]


def test_a_long_horizon_batch_outlives_the_regular_ones():
    """Kept until one tempo after its own deadline, so it is still answerable when it falls due."""

    async def go():
        chain = FakeChain()
        miner, server, axon = await start_miner(chain=chain)
        async with new_session() as session:
            mine = MinerLink(VALIDATOR, session)
            assert await mine.issue(axon, MINER.ss58_address, [task(0, LONG_DEADLINE, tier="long").request])
            kept = []
            for epoch in range(1, 6):
                chain.epoch_start = EPOCH + epoch * TEMPO
                deadline = chain.epoch_start + SEASON_1.deadline_blocks
                assert await mine.issue(axon, MINER.ss58_address, [task(epoch, deadline).request])
                kept.append(LONG_DEADLINE in miner.batches[VALIDATOR.ss58_address])
        await server.close()
        return kept

    assert asyncio.run(go()) == [True, True, True, True, False]


def test_a_flood_from_one_validator_leaves_anothers_answers_intact():
    """64 batches from one trusted caller: one is taken, the rest refused, and nothing of another validator's is evicted."""

    async def go():
        miner, server, axon = await start_miner()
        async with new_session() as session:
            honest, flooder = MinerLink(VALIDATOR, session), MinerLink(OTHER_VALIDATOR, session)
            assert await honest.issue(axon, MINER.ss58_address, [task(1).request, task(2).request])
            await until_done(miner)
            before = await honest.poll(axon, MINER.ss58_address, ["t1", "t2"])
            taken = 0
            for b in range(64):
                reqs = [replace(task(1000 + 8 * b + i).request, task_id=f"flood-{b}-{i}") for i in range(8)]
                taken += await flooder.issue(axon, MINER.ss58_address, reqs)
            after = await honest.poll(axon, MINER.ss58_address, ["t1", "t2"])
        await server.close()
        return sorted(before.answers), taken, len(miner.jobs()), sorted(after.answers)

    before, taken, jobs, after = asyncio.run(go())
    assert before == after == ["t1", "t2"]
    assert taken == 1 and jobs == 2 + 8


def test_old_batches_are_dropped_per_validator_only():
    async def go():
        chain = FakeChain()
        miner, server, axon = await start_miner(chain=chain)
        async with new_session() as session:
            mine, other = MinerLink(VALIDATOR, session), MinerLink(OTHER_VALIDATOR, session)
            assert await other.issue(axon, MINER.ss58_address, [task(0).request])
            for epoch in range(4):
                chain.epoch_start = EPOCH + epoch * TEMPO
                deadline = chain.epoch_start + SEASON_1.deadline_blocks
                assert await mine.issue(axon, MINER.ss58_address, [task(epoch + 1, deadline).request])
        await server.close()
        return {h[:4]: list(b) for h, b in miner.batches.items()}

    kept = asyncio.run(go())
    assert kept[VALIDATOR.ss58_address[:4]] == [DEADLINE + 2 * TEMPO, DEADLINE + 3 * TEMPO]
    assert kept[OTHER_VALIDATOR.ss58_address[:4]] == [DEADLINE]


def test_oversized_answer_body_is_dropped_unread():
    async def go():
        miner, server, axon = await start_miner(strategy(lambda t: "x" * (3 * MAX_SOURCE_BYTES)))
        async with aiohttp.ClientSession() as session:
            link = MinerLink(VALIDATOR, session)
            await link.issue(axon, MINER.ss58_address, [task(1).request])
            await until_done(miner)
            got = await link.poll(axon, MINER.ss58_address, ["t1"])
        await server.close()
        return got

    assert asyncio.run(go()) is None


@pytest.mark.parametrize("signer", [None, OUTSIDER])
def test_unsigned_or_wrongly_signed_answers_are_dropped(signer):
    async def answers(request):
        body = AnswerSet({"t1": "int fn_1(void) { return 1; }"}).to_json()
        headers = {}
        if signer is not None:
            headers = bt.http_auth.sign(signer, method=RESPONSE_METHOD, path=ANSWERS_PATH, body=body, receiver_ss58=VALIDATOR.ss58_address)
        return web.Response(body=body, content_type="application/json", headers=headers)

    async def go():
        app = web.Application()
        app.router.add_post(ANSWERS_PATH, answers)
        server, axon = await serve(app)
        async with aiohttp.ClientSession() as session:
            got = await MinerLink(VALIDATOR, session).poll(axon, MINER.ss58_address, ["t1"])
        await server.close()
        return got

    assert asyncio.run(go()) is None


def test_poll_keeps_the_signed_response_for_audit():
    async def go():
        miner, server, axon = await start_miner()
        async with new_session() as session:
            link = MinerLink(VALIDATOR, session)
            await link.issue(axon, MINER.ss58_address, [task(1).request])
            await until_done(miner)
            got = await link.poll(axon, MINER.ss58_address, ["t1"])
        await server.close()
        return got

    got = asyncio.run(go())
    assert audit_response(got.headers, got.body, MINER.ss58_address, VALIDATOR.ss58_address)
    assert not audit_response(got.headers, got.body.replace(b"return 0", b"return 1"), MINER.ss58_address, VALIDATOR.ss58_address)
    assert not audit_response(got.headers, got.body, OUTSIDER.ss58_address, VALIDATOR.ss58_address)
    assert not audit_response(got.headers, got.body, MINER.ss58_address, OTHER_VALIDATOR.ss58_address)


def test_hanging_axons_do_not_starve_an_honest_miner():
    """100 axons that accept and hang must not hold the connections an honest miner's batch needs."""

    async def go():
        release = asyncio.Event()

        async def hang(request):
            await release.wait()
            return web.Response(status=202)

        app = web.Application()
        app.router.add_post(TASKS_PATH, hang)
        hanging, hanging_axon = await serve(app)
        _, server, axon = await start_miner()
        async with new_session() as session:
            link = MinerLink(VALIDATOR, session)
            sybils = [asyncio.ensure_future(link.issue(hanging_axon, OUTSIDER.ss58_address, [task(i).request])) for i in range(100)]
            await asyncio.sleep(0.2)
            started = time.monotonic()
            accepted = await link.issue(axon, MINER.ss58_address, [task(1).request])
            took = time.monotonic() - started
            release.set()
            await asyncio.gather(*sybils)
        await hanging.close()
        await server.close()
        return accepted, took

    accepted, took = asyncio.run(go())
    assert accepted and took < 2.0


TEST_CHAIN = {"genesis": "0x2c747cf1842e9b0a", "netuid": 2, "subnet_registered_at": 1}
CHAIN_DIR = chain_key(TEST_CHAIN)


def make_validator(tmp_path, checker, cfg=SEASON_1, task_source=None, chain=TEST_CHAIN, **overrides):
    args = argparse.Namespace(
        state_dir=str(tmp_path), workers=2, poll_blocks=2, netuid=2, late_grace_blocks=0,
        max_issue_lag=50, keep_source_rounds=24, network="ws://127.0.0.1:9944", watchdog_seconds=0.01,
        min_validator_stake=10.0, settle_margin_blocks=20, allow_private_axons=True,
    )
    for k, v in overrides.items():
        setattr(args, k, v)
    v = Validator(args, task_source=task_source, checker=checker, cfg=cfg, wallet=VALIDATOR)
    v.bind_chain(chain)
    return v


STUB_CHECKER = SimpleNamespace(version="stub", check=lambda t, src: Verdict(True, 1.0, None, "stub"))


def collect(tmp_path, blocks, deadline, strat=None, wait=True, **overrides):
    async def go():
        miner, server, axon = await start_miner(strat, chain=FakeChain(epoch_start=deadline - SEASON_1.deadline_blocks))
        validator = make_validator(tmp_path, STUB_CHECKER, **overrides)
        async with aiohttp.ClientSession() as session:
            link = MinerLink(VALIDATOR, session)
            tasks = [task(1, deadline), task(2, deadline)]
            if wait:  # issue first so the answers are ready by the first poll
                await link.issue(axon, MINER.ss58_address, [t.request for t in tasks])
                await until_done(miner)
            out = await validator.collect(FakeChain(blocks), link, axon, MINER.ss58_address, tasks, deadline, round_=1)
        await server.close()
        return out

    return asyncio.run(go())


def summary(out):
    return {tid: (o.verdict.exact, o.verdict.reject_reason, o.answer_block) for tid, o in out.items()}


def test_answers_held_by_the_deadline_block_are_checked(tmp_path):
    out = collect(tmp_path, blocks=[149, 151, 151], deadline=151)
    assert summary(out) == {"t1": (True, None, 151), "t2": (True, None, 151)}
    stored = sorted(p.name for p in (tmp_path / CHAIN_DIR / "sources" / "r1").iterdir())
    assert len([n for n in stored if n.endswith(".c")]) == 2  # content-addressed
    assert len([n for n in stored if n.startswith("resp-")]) == 1  # the signed response they came in
    assert {o.response_sha256 for o in out.values()} == {stored[-1][5:-5]}


def test_a_poll_sent_on_the_deadline_block_is_on_time_whenever_its_reply_lands(tmp_path):
    """The poll goes out at block 151 = deadline; the chain is at 152 by the time the reply is read."""
    out = collect(tmp_path, blocks=[149, 151, 152], deadline=151)
    assert summary(out) == {"t1": (True, None, 151), "t2": (True, None, 151)}


def test_answers_polled_after_the_deadline_block_are_late(tmp_path):
    out = collect(tmp_path, blocks=[149, 153], deadline=151, late_grace_blocks=5)
    assert summary(out) == {"t1": (False, "late", 153), "t2": (False, "late", 153)}
    assert len(list((tmp_path / CHAIN_DIR / "sources" / "r1").glob("*.c"))) == 2  # late sources are kept too


def test_no_poll_once_the_chain_is_past_the_deadline(tmp_path):
    out = collect(tmp_path, blocks=[152], deadline=151)
    assert {o.verdict.reject_reason for o in out.values()} == {"no_answer"}


def test_one_poll_lands_on_the_deadline_block(tmp_path):
    """Polling every 30 blocks from block 100 would go 130, 160; the deadline 140 gets its own poll."""
    polls = []

    async def tasks_(request):
        return web.json_response({"accepted": 1}, status=202)

    async def answers(request):
        polls.append(len(polls))
        ready = {"t1": "int fn_1(void) { return 0; }\n"} if len(polls) > 1 else {}
        body = AnswerSet(ready).to_json()
        headers = bt.http_auth.sign(MINER, method=RESPONSE_METHOD, path=ANSWERS_PATH, body=body, receiver_ss58=VALIDATOR.ss58_address)
        return web.Response(body=body, content_type="application/json", headers=headers)

    async def go():
        app = web.Application()
        app.router.add_post(TASKS_PATH, tasks_)
        app.router.add_post(ANSWERS_PATH, answers)
        server, axon = await serve(app)
        validator = make_validator(tmp_path, STUB_CHECKER, poll_blocks=30)
        async with new_session() as session:
            chain = FakeChain([100, 130, 130, 140, 140])
            out = await validator.collect(chain, MinerLink(VALIDATOR, session), axon, MINER.ss58_address, [task(1)], 140)
        await server.close()
        return out

    assert summary(asyncio.run(go())) == {"t1": (True, None, 140)}
    assert len(polls) == 2


def test_a_refused_batch_is_sent_again_until_accepted(tmp_path):
    async def go():
        miner = Miner(MINER, 2, strategy(), "test", POLICY)
        miner.client = FakeChain()
        refusals = []

        async def flaky_tasks(request):
            if not refusals:
                refusals.append(1)
                return web.json_response({"error": "busy"}, status=503)
            return await miner.handle_tasks(request)

        app = web.Application()
        app.router.add_post(TASKS_PATH, flaky_tasks)
        app.router.add_post(ANSWERS_PATH, miner.handle_answers)
        server, axon = await serve(app)
        validator = make_validator(tmp_path, STUB_CHECKER)
        async with new_session() as session:
            out = await validator.collect(FakeChain([100]), MinerLink(VALIDATOR, session), axon, MINER.ss58_address, [task(1)], 1000)
        await server.close()
        return out, refusals

    out, refusals = asyncio.run(go())
    assert refusals == [1]
    assert out["t1"].verdict.exact


def test_slow_miner_one_answer_on_time_one_late(tmp_path):
    """Answers released on the chain's clock: 30 blocks before the deadline at 1040, 15 after it, and at once."""

    async def go():
        chain = ClockChain(start=1000, block_time=0.05, epoch_start=1040 - SEASON_1.deadline_blocks)
        miner, server, axon = await start_miner(chain=chain, offsets=(-30, 15))
        validator = make_validator(tmp_path, STUB_CHECKER, poll_blocks=4, late_grace_blocks=30)
        async with new_session() as session:
            tasks = [replace(t, request=replace(t.request, deadline_block=1040)) for t in (task(1), task(2), task(3))]
            out = await validator.collect(chain, MinerLink(VALIDATOR, session), axon, MINER.ss58_address, tasks, 1040, round_=1)
        await server.close()
        return out

    out = asyncio.run(go())
    assert out["t1"].verdict.exact and 1010 <= out["t1"].answer_block <= 1040
    assert out["t2"].verdict.reject_reason == "late" and 1040 < out["t2"].answer_block <= 1070
    assert out["t2"].source is not None
    assert out["t3"].verdict.exact and out["t3"].answer_block <= 1010


def test_oversized_source_is_rejected_before_the_checker(tmp_path):
    called = []
    checker = SimpleNamespace(version="stub", check=lambda t, src: called.append(src))
    verdict = asyncio.run(make_validator(tmp_path, checker).check(task(1), "x" * (MAX_SOURCE_BYTES + 1)))
    assert verdict.reject_reason == "too_large" and not called


@pytest.mark.parametrize("network", ["ws://127.0.0.1:9944", "ws://localhost:9944", "local", "ws://[::1]:9944"])
def test_loopback_endpoints_are_local(network):
    assert is_local_endpoint(network)


NOT_LOCAL = [
    "test",
    "finney",
    "wss://test.finney.opentensor.ai:443",
    "ws://127.0.0.1.example.com:9944",
    "ws://10.0.0.5:9944",
    "wss://127.0.0.1:9944",
]


@pytest.mark.parametrize("network", NOT_LOCAL)
def test_dev_task_source_and_checker_refuse_real_networks(network):
    from kober_subnet.dev.checker import GccExactChecker
    from kober_subnet.dev.tasks import DevTaskSource

    assert not is_local_endpoint(network)
    with pytest.raises(NotLocalnet):
        DevTaskSource(network)
    with pytest.raises(NotLocalnet):
        GccExactChecker(network)
    with pytest.raises(NotLocalnet):
        load_components("dev", "dev", network, SEASON_1)


@pytest.mark.skipif(shutil.which("gcc-13") is None, reason="needs /usr/bin/gcc-13")
def test_dev_components_build_for_localnet():
    _, checker = load_components("dev", "dev", "ws://127.0.0.1:9944", SEASON_1)
    assert checker.version.startswith("dev-gcc-exact/")


@pytest.mark.parametrize("axon", [
    "8.8.8.8:8101", "[2606:4700:4700::1111]:8101", "[::ffff:8.8.8.8]:8101",
])
def test_public_axons_are_allowed(axon):
    assert public_axon(axon)


@pytest.mark.parametrize("axon", [
    "127.0.0.1:8101", "10.0.0.3:8101", "172.16.0.1:8101", "192.168.1.5:8101", "169.254.169.254:80",
    "100.64.0.1:8101", "224.0.0.1:8101", "240.0.0.1:8101", "0.0.0.0:8101", "255.255.255.255:8101",
    "[::1]:8101", "[fe80::1]:8101", "[fec0::1]:8101", "[fc00::1]:8101", "[ff02::1]:8101", "[::]:8101", "[::ffff:127.0.0.1]:8101",
    "localhost:8101", "example.com:8101", "8.8.8.8", "8.8.8.8:0", "8.8.8.8:x", "",
])
def test_non_public_axons_are_refused(axon):
    assert not public_axon(axon)


@pytest.mark.parametrize("allow", [True, False])
def test_validator_skips_private_axons_unless_localnet_allows_them(tmp_path, allow):
    v = make_validator(tmp_path, STUB_CHECKER, allow_private_axons=allow)
    private = SimpleNamespace(uid=1, axon="10.0.0.2:8101")
    public = SimpleNamespace(uid=2, axon="8.8.8.8:8101")
    assert v.axon_allowed(private) is allow
    assert v.axon_allowed(public) is True


def test_a_replayed_signed_request_is_rejected():
    # Guards the bittensor pin: 11.3.8's verify already defaults to a module-level nonce store.
    async def go():
        _, server, axon = await start_miner()
        async with aiohttp.ClientSession() as session:
            body = b'{"task_ids": []}'
            headers = bt.http_auth.sign(VALIDATOR, method="POST", path=ANSWERS_PATH, body=body, receiver_ss58=MINER.ss58_address)
            statuses = []
            for _ in range(2):
                async with session.post(f"http://{axon}{ANSWERS_PATH}", data=body, headers=headers) as resp:
                    statuses.append(resp.status)
        await server.close()
        return statuses

    assert asyncio.run(go()) == [200, 401]
