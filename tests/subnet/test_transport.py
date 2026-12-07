"""The asynchronous miner protocol, the caller gate and the dev-only guard, without a chain.

A real Miner app runs in-process (aiohttp TestServer); a fake client stands
in for the metagraph and the block counter.
"""

import argparse
import asyncio
import base64
import shutil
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
from kober_subnet.link import MinerLink
from kober_subnet.miner import Miner, trusted_validators
from kober_subnet.protocol import ANSWERS_PATH, MAX_SOURCE_BYTES, RESPONSE_METHOD, TASKS_PATH, AnswerSet, TaskRequest
from kober_subnet.validator import Validator, load_components

VALIDATOR = Keypair.create_from_uri("//Alice")
MINER = Keypair.create_from_uri("//Bob")
STAKED_MINER = Keypair.create_from_uri("//Charlie")  # holds a permit, little stake
OTHER_VALIDATOR = Keypair.create_from_uri("//Eve")
OUTSIDER = Keypair.create_from_uri("//Ferdie")
MIN_STAKE = 1000.0


def neuron(kp, permit, alpha):
    return SimpleNamespace(hotkey=kp.ss58_address, validator_permit=permit, alpha_stake=Balance.from_alpha(alpha, netuid=2))


NEURONS = [
    neuron(VALIDATOR, True, 2660.0),
    neuron(OTHER_VALIDATOR, True, 5000.0),
    neuron(STAKED_MINER, True, 184.7),
    neuron(MINER, False, 0.0),
    neuron(OUTSIDER, False, 0.0),
]


class FakeChain:
    """Metagraph for the miner's caller gate, and a block counter for the validator."""

    def __init__(self, blocks=None):
        self.subnets = SimpleNamespace(metagraph=self._metagraph)
        self.blocks = list(blocks or [])
        self.last = 100

    async def _metagraph(self, netuid, commitments=False):
        return SimpleNamespace(neurons=NEURONS)

    async def block(self):
        if self.blocks:
            self.last = self.blocks.pop(0)
        return self.last

    async def block_time(self):
        return 0.01


def task(i: int) -> Task:
    req = TaskRequest(
        task_id=f"t{i}", round=1, object_b64=base64.b64encode(b"\x7fELF").decode(), symbol=f"fn_{i}",
        tier="O2", flags=("-O2",), context_header="", deadline_block=0,
    )
    return Task(request=req, instruction_count=16, source="")


def strategy(source_of=lambda t: f"int {t.symbol}(void) {{ return 0; }}\n"):
    return SimpleNamespace(solve=lambda t, hotkey: source_of(t))


async def serve(app: web.Application):
    server = TestServer(app, host="127.0.0.1")
    await server.start_server()
    return server, f"127.0.0.1:{server.port}"


async def start_miner(strat=None):
    miner = Miner(MINER, 2, strat or strategy(), "test", MIN_STAKE)
    miner.client = FakeChain()
    server, axon = await serve(miner.app())
    return miner, server, axon


async def until_done(miner):
    while not all(j.done() for j in miner.jobs.values()):
        await asyncio.sleep(0.01)


def test_trusted_validators_need_permit_and_stake():
    assert trusted_validators(NEURONS, MIN_STAKE) == {VALIDATOR.ss58_address, OTHER_VALIDATOR.ss58_address}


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


def test_permit_holder_with_low_stake_gets_403():
    async def go():
        miner, server, axon = await start_miner()
        async with aiohttp.ClientSession() as session:
            body = b'{"tasks": []}'
            headers = bt.http_auth.sign(STAKED_MINER, method="POST", path=TASKS_PATH, body=body, receiver_ss58=MINER.ss58_address)
            async with session.post(f"http://{axon}{TASKS_PATH}", data=body, headers=headers) as resp:
                status = resp.status
            relayed = await MinerLink(STAKED_MINER, session).issue(axon, MINER.ss58_address, [task(1).request])
        await server.close()
        return status, relayed, miner.jobs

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


def make_validator(tmp_path, checker):
    args = argparse.Namespace(state_dir=str(tmp_path), workers=2, poll_blocks=2, netuid=2)
    return Validator(args, task_source=None, checker=checker, cfg=SEASON_1, wallet=VALIDATOR)


STUB_CHECKER = SimpleNamespace(version="stub", check=lambda t, src: Verdict(True, 1.0, None, "stub"))


def collect(tmp_path, blocks, deadline, strat=None, wait=True):
    async def go():
        miner, server, axon = await start_miner(strat)
        validator = make_validator(tmp_path, STUB_CHECKER)
        async with aiohttp.ClientSession() as session:
            link = MinerLink(VALIDATOR, session)
            tasks = [task(1), task(2)]
            if wait:  # issue first so the answers are ready by the first poll
                await link.issue(axon, MINER.ss58_address, [t.request for t in tasks])
                await until_done(miner)
            out = await validator.collect(FakeChain(blocks), link, axon, MINER.ss58_address, tasks, deadline)
        await server.close()
        return out

    return asyncio.run(go())


def test_answers_held_by_the_deadline_block_are_checked(tmp_path):
    out = collect(tmp_path, blocks=[150, 151], deadline=151)
    assert {tid: (v.exact, v.reject_reason, b) for tid, (_, v, b) in out.items()} == {
        "t1": (True, None, 151), "t2": (True, None, 151)
    }
    assert len(list((tmp_path / "sources").iterdir())) == 2  # stored content-addressed


def test_answers_received_after_the_deadline_block_are_late(tmp_path):
    out = collect(tmp_path, blocks=[151, 152], deadline=151)
    assert {tid: (v.reject_reason, b) for tid, (_, v, b) in out.items()} == {"t1": ("late", 152), "t2": ("late", 152)}


def test_no_poll_once_the_chain_is_past_the_deadline(tmp_path):
    out = collect(tmp_path, blocks=[152], deadline=151)
    assert {v.reject_reason for _, v, _ in out.values()} == {"no_answer"}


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
