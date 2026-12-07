"""Whole rounds without a chain: checker faults, not-judged verdicts, one line per task, the epoch deadline,
source retention, and the dev-chain guard.

Real Miner apps run in-process; a fake client stands in for the chain.
"""

import asyncio
import base64
import json
from collections import Counter
from types import SimpleNamespace

import pytest
from kober_subnet.config import SeasonConfig
from kober_subnet.dev import NotLocalnet, PUBLIC_GENESIS, alice_ss58, require_dev_chain
from kober_subnet.interfaces import NOT_JUDGED, Task, Verdict
from kober_subnet.link import MinerLink, new_session
from kober_subnet.protocol import TaskRequest
from kober_subnet.validator import ScoreBook, SourceStore, VerdictLog
from test_transport import MINER, OUTSIDER, VALIDATOR, FakeChain, make_validator, start_miner

CFG = SeasonConfig(deadline_blocks=400)
EPOCH_START = 5000
ROUND = 7
OWNER = "5DAAnrj7VHTznn2AWBemMuyBwZWs6FNFjdyVXUeYum3PTXFy"  # //Dave: holds the burn uid
DEV_GENESIS = "0x2c747cf1842e9b0a5f9f35f1b9b031a4ffffd6f7681f6bec5f3c5ebb04534f17"


class TwoTasks:
    """Two tasks per miner; OUTSIDER's symbols start with 'bad' so a checker can single them out."""

    def batch(self, hotkey, round_):
        prefix = "bad" if hotkey == OUTSIDER.ss58_address else "fn"
        return [
            Task(
                TaskRequest(
                    task_id=f"{hotkey[:6]}-{round_}-{i}", round=round_, object_b64=base64.b64encode(b"x").decode(),
                    symbol=f"{prefix}_{i}", tier="O2", flags=("-O2",), context_header="", deadline_block=0,
                ),
                16,
                f"reference source {i}",
            )
            for i in range(2)
        ]


def checker(judge):
    return SimpleNamespace(version="stub", check=judge)


def exact(task, src):
    return Verdict(True, 1.0, None, "stub")


class RoundChain(FakeChain):
    def __init__(self, neurons, start=EPOCH_START, round_=ROUND, epoch_start=EPOCH_START):
        super().__init__([start])
        self.round, self.epoch_start = round_, epoch_start
        mg = SimpleNamespace(neurons=neurons, owner_hotkey=OWNER, by_hotkey=lambda h: next((n for n in neurons if n.hotkey == h), None))
        self.subnets = SimpleNamespace(metagraph=self._mg(mg))

    @staticmethod
    def _mg(mg):
        async def metagraph(netuid, commitments=False):
            return mg
        return metagraph

    async def read(self, what, netuid=None):
        return {"epoch_index": self.round, "last_epoch_block": self.epoch_start, "tempo": 360, "block": self.last}


def run_round(tmp_path, judge, rounds=1, start=EPOCH_START):
    """Score ROUND `rounds` times (a retry repeats it) against two real miners; returns (results, verdict lines)."""

    async def go():
        m1, s1, a1 = await start_miner()
        m2, s2, a2 = await start_miner(signer=OUTSIDER)
        neurons = [
            SimpleNamespace(uid=0, hotkey=OWNER, axon=None, block_at_registration=1),
            SimpleNamespace(uid=1, hotkey=MINER.ss58_address, axon=a1, block_at_registration=1),
            SimpleNamespace(uid=2, hotkey=OUTSIDER.ss58_address, axon=a2, block_at_registration=1),
        ]
        v = make_validator(tmp_path, checker(judge), cfg=CFG, task_source=TwoTasks())
        v.scores = ScoreBook(tmp_path / "scores.json", {"genesis": "x", "netuid": 2, "subnet_registered_at": 1})
        results = []
        async with new_session() as session:
            link = MinerLink(VALIDATOR, session)
            for _ in range(rounds):
                results.append(await v.score_round(RoundChain(neurons, start=start), link, ROUND))
        await s1.close()
        await s2.close()
        return v, results

    v, results = asyncio.run(go())
    path = tmp_path / "verdicts.jsonl"
    lines = [json.loads(line) for line in path.read_text().splitlines()] if path.exists() else []
    return v, results, lines


def by_uid(lines):
    return {uid: [l for l in lines if l["uid"] == uid] for uid in (1, 2)}


def test_a_checker_that_raises_on_one_miners_answers_touches_no_one_else(tmp_path):
    """The checker raises on OUTSIDER's answers but judges the tasks' own sources fine: the fault follows
    the answers, so they are judged checker_error (score 0), and MINER's verdicts are untouched."""

    def judge(task, src):
        if src == task.source:
            return exact(task, src)
        if task.request.symbol.startswith("bad"):
            raise RuntimeError("scan child died")
        return exact(task, src)

    _, [(wv, record)], lines = run_round(tmp_path, judge)
    per = by_uid(lines)
    assert Counter((l["uid"], l["task_id"]) for l in lines) == Counter({(l["uid"], l["task_id"]): 1 for l in lines})
    assert len(per[1]) == 2 and len(per[2]) == 2
    assert all(l["exact"] and l["s"] == 1.0 for l in per[1])
    assert {(l["reject_reason"], l["status"], l["s"]) for l in per[2]} == {("checker_error:RuntimeError", "judged", 0.0)}
    assert record["batch"] == {"1": 1.0, "2": 0.0} and record["errors"] == {}


def test_a_validator_side_fault_is_not_judged_and_not_scored(tmp_path):
    """MINER's task 1 cannot be judged at all (its own source fails too): it is left out of B, not zeroed."""

    def judge(task, src):
        if task.request.symbol == "fn_1":
            raise OSError("toolchain gone")
        return exact(task, src)

    _, [(_, record)], lines = run_round(tmp_path, judge)
    t1 = next(l for l in by_uid(lines)[1] if l["task_id"].endswith("-1"))
    assert (t1["status"], t1["s"], t1["reject_reason"]) == ("not_judged", None, "checker_error:OSError")
    assert record["batch"] == {"1": 1.0, "2": 1.0}  # B over the judged task only


def test_not_judged_verdicts_are_skipped_and_an_unjudged_batch_keeps_its_score(tmp_path):
    """The real checker's contract: status not_judged for host-side failures. Such tasks are not counted;
    a miner none of whose tasks was judged keeps its running score instead of decaying toward 0."""

    def judge(task, src):
        if task.request.symbol.startswith("bad") or task.request.symbol == "fn_1":
            return Verdict(False, 0.0, "toolchain_error", "stub", NOT_JUDGED)
        return Verdict(task.request.symbol == "fn_0", 0.5, None, "stub")

    v, [(wv, record)], lines = run_round(tmp_path, judge)
    assert record["batch"] == {"1": 1.0, "2": None}  # MINER: fn_0 exact, fn_1 not counted; OUTSIDER: nothing judged
    assert record["running"] == {"1": 0.1, "2": 0.0}
    assert {l["status"] for l in by_uid(lines)[2]} == {"not_judged"}
    assert all(l["s"] is None for l in by_uid(lines)[2])


def test_a_retried_round_keeps_its_deadline_and_writes_each_line_once(tmp_path):
    _, results, lines = run_round(tmp_path, exact, rounds=2)
    assert len(lines) == 4
    assert {r["deadline_block"] for _, r in results} == {EPOCH_START + CFG.deadline_blocks}
    assert [r["verdict_lines"] for _, r in results] == [4, 0]


def test_the_deadline_comes_from_the_epoch_start_not_the_issue_block(tmp_path):
    _, [(_, record)], lines = run_round(tmp_path, exact, start=EPOCH_START + 30)
    assert record["block"] > EPOCH_START + 30
    assert record["deadline_block"] == EPOCH_START + CFG.deadline_blocks
    assert {l["deadline_block"] for l in lines} == {EPOCH_START + CFG.deadline_blocks}


def test_a_round_joined_too_late_is_skipped(tmp_path):
    _, results, lines = run_round(tmp_path, exact, start=EPOCH_START + 51)
    assert results == [None] and lines == []


def test_verdict_log_dedupes_across_restarts(tmp_path):
    rec = lambda r, t: {"round": r, "hotkey": "hk", "task_id": t, "s": 1.0}
    VerdictLog(tmp_path / "v.jsonl").append_round(6, [rec(6, "a")])
    VerdictLog(tmp_path / "v.jsonl").append_round(7, [rec(7, "a"), rec(7, "b")])
    again = VerdictLog(tmp_path / "v.jsonl")  # a restart after the lines were written but before the scores
    assert again.append_round(7, [rec(7, "a"), rec(7, "b"), rec(7, "c")]) == 1
    assert len((tmp_path / "v.jsonl").read_text().splitlines()) == 4


def test_source_store_prunes_old_rounds(tmp_path):
    store = SourceStore(tmp_path / "sources", keep_rounds=3)
    for r in range(1, 7):
        digest = store.put_source(r, f"int f{r};")
    assert store.prune(6) == [1, 2, 3]
    assert sorted(p.name for p in (tmp_path / "sources").iterdir()) == ["r4", "r5", "r6"]
    assert store.source_path(6, digest).read_text() == "int f6;"


class ChainId:
    def __init__(self, genesis, sudo):
        self.values = {("System", "BlockHash"): genesis, ("Sudo", "Key"): sudo}

    async def query(self, key, params):
        return self.values[key]


LOOPBACK = "ws://127.0.0.1:9944"


@pytest.mark.parametrize("genesis", sorted(PUBLIC_GENESIS))
def test_dev_guard_refuses_a_local_node_of_testnet_or_finney(genesis):
    """A lite node of testnet or finney on 127.0.0.1 is a real network, even with //Alice as sudo."""
    with pytest.raises(NotLocalnet, match=PUBLIC_GENESIS[genesis]):
        asyncio.run(require_dev_chain(ChainId(genesis, alice_ss58()), LOOPBACK, "dev parts"))


@pytest.mark.parametrize("sudo", ["5F1LQmVmaJ7nFr1RiUjveiifxizx43ZQQQpmQAwFZTE52oZM", None])
def test_dev_guard_refuses_a_chain_whose_sudo_is_not_alice(sudo):
    with pytest.raises(NotLocalnet, match="not //Alice"):
        asyncio.run(require_dev_chain(ChainId(DEV_GENESIS, sudo), LOOPBACK, "dev parts"))


def test_dev_guard_accepts_the_dev_chain():
    assert alice_ss58() == "5GrwvaEF5zXb26Fz9rcQpDWS57CtERHpNehXCPcNoHGKutQY"
    asyncio.run(require_dev_chain(ChainId(DEV_GENESIS, alice_ss58()), LOOPBACK, "dev parts"))


def test_dev_guard_still_requires_loopback():
    with pytest.raises(NotLocalnet):
        asyncio.run(require_dev_chain(ChainId(DEV_GENESIS, alice_ss58()), "ws://10.0.0.5:9944", "dev parts"))


def test_validator_with_dev_parts_refuses_a_testnet_node(tmp_path):
    dev_checker = SimpleNamespace(version="stub", check=exact, dev_only=True)
    v = make_validator(tmp_path, dev_checker, cfg=SeasonConfig(checker_version="stub"))
    testnet = next(g for g, name in PUBLIC_GENESIS.items() if name == "testnet")
    with pytest.raises(NotLocalnet):
        asyncio.run(v.require_chain(ChainId(testnet, alice_ss58())))


def test_validator_with_an_unpinned_checker_refuses_a_testnet_node(tmp_path):
    v = make_validator(tmp_path, checker(exact), cfg=SeasonConfig(checker_version="kober-checker/1"))
    testnet = next(g for g, name in PUBLIC_GENESIS.items() if name == "testnet")
    with pytest.raises(NotLocalnet, match="Season pins"):
        asyncio.run(v.require_chain(ChainId(testnet, alice_ss58())))


def test_validator_with_pinned_real_parts_does_not_need_a_dev_chain(tmp_path):
    v = make_validator(tmp_path, checker(exact), cfg=SeasonConfig(checker_version="stub"))
    testnet = next(g for g, name in PUBLIC_GENESIS.items() if name == "testnet")
    asyncio.run(v.require_chain(ChainId(testnet, "5F1LQmVmaJ7nFr1RiUjveiifxizx43ZQQQpmQAwFZTE52oZM")))
