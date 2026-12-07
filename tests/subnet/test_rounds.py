"""Whole rounds without a chain: checker faults, not-judged verdicts, one line per task, the epoch deadline,
source retention, and the dev-chain guard.

Real Miner apps run in-process; a fake client stands in for the chain.
"""

import asyncio
import base64
import json
import threading
import time
from collections import Counter
from dataclasses import replace
from types import SimpleNamespace

import pytest
from bittensor.balance import Balance
from kober_subnet.config import SeasonConfig
from kober_subnet.dev import NotLocalnet, PUBLIC_GENESIS, alice_ss58, require_dev_chain
from kober_subnet.interfaces import NOT_JUDGED, Task, Verdict
from kober_subnet.link import MinerLink, new_session
from kober_subnet.protocol import TaskRequest
from kober_subnet.validator import SourceStore, VerdictLog, chain_key
from test_transport import MINER, OUTSIDER, TEST_CHAIN, VALIDATOR, FakeChain, make_validator, start_miner, strategy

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


def node(uid, hotkey, axon=None, permit=False, alpha=0.0, last_update=1):
    return SimpleNamespace(
        uid=uid, hotkey=hotkey, axon=axon, block_at_registration=1, validator_permit=permit,
        alpha_stake=Balance.from_alpha(alpha, netuid=2), last_update=last_update,
    )


def validator_node(last_update=EPOCH_START - 10):
    """This validator: a permit, no axon, the only stake, weights set last_update."""
    return node(9, VALIDATOR.ss58_address, permit=True, alpha=1000.0, last_update=last_update)


class RoundChain(FakeChain):
    def __init__(self, neurons, start=EPOCH_START, round_=ROUND, epoch_start=EPOCH_START):
        super().__init__([start], epoch_start=epoch_start)
        self.round, self.last = round_, start
        mg = SimpleNamespace(neurons=neurons, owner_hotkey=OWNER, by_hotkey=lambda h: next((n for n in neurons if n.hotkey == h), None))
        self.subnets = SimpleNamespace(metagraph=self._mg(mg))

    @staticmethod
    def _mg(mg):
        async def metagraph(netuid, commitments=False):
            return mg
        return metagraph

    async def read(self, what, netuid=None):
        return {"epoch_index": self.round, "last_epoch_block": self.epoch_start, "tempo": 360, "block": self.last}


def miner_chain():
    return FakeChain(epoch_start=EPOCH_START)


def run_round(tmp_path, judge, rounds=1, start=EPOCH_START, me=None, task_source=None, cfg=CFG, seed=None, **overrides):
    """Score ROUND `rounds` times (a retry repeats it) against two real miners; returns (results, verdict lines)."""

    async def go():
        m1, s1, a1 = await start_miner(chain=miner_chain(), cfg=cfg)
        m2, s2, a2 = await start_miner(signer=OUTSIDER, chain=miner_chain(), cfg=cfg)
        neurons = [
            node(0, OWNER),
            node(1, MINER.ss58_address, axon=a1),
            node(2, OUTSIDER.ss58_address, axon=a2),
            me or validator_node(),
        ]
        v = make_validator(tmp_path, checker(judge), cfg=cfg, task_source=task_source or TwoTasks(), **overrides)
        if seed:
            v.scores.commit(ROUND - 1, {uid: (n.hotkey, 1, S) for uid, S in seed.items() for n in neurons if n.uid == uid})
        results = []
        async with new_session() as session:
            link = MinerLink(VALIDATOR, session)
            for _ in range(rounds):
                results.append(await v.score_round(RoundChain(neurons, start=start), link, ROUND))
        await s1.close()
        await s2.close()
        return v, results

    v, results = asyncio.run(go())
    path = v.verdicts.path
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


def unjudged_on(*symbols):
    """The real checker's contract: status not_judged for host-side failures, here on the given symbols."""

    def judge(task, src):
        if task.request.symbol.startswith(symbols):
            return Verdict(False, 0.0, "toolchain_error", "stub", NOT_JUDGED)
        return Verdict(task.request.symbol == "fn_0", 0.5, None, "stub")

    return judge


def test_one_unjudged_task_per_miner_is_left_out_and_the_next_scores_zero(tmp_path):
    """MINER: fn_0 exact, fn_1 not judged (left out of B). OUTSIDER: both not judged; the first is
    left out, the second is past the cap of one and scores 0."""
    v, [(wv, record)], lines = run_round(tmp_path, unjudged_on("bad", "fn_1"))
    assert record["batch"] == {"1": 1.0, "2": 0.0}
    assert record["running"] == {"1": 0.1, "2": 0.0}
    outsider = sorted((l["status"], l["settled"], l["s"]) for l in by_uid(lines)[2])
    assert outsider == [("judged", "over_cap", 0.0), ("not_judged", None, None)]


def test_an_unjudged_batch_keeps_its_running_score(tmp_path):
    """With room for two exclusions, a miner none of whose tasks was judged keeps S instead of decaying."""
    cfg = SeasonConfig(deadline_blocks=400, max_unjudged_tasks=2)
    v, [(wv, record)], lines = run_round(tmp_path, unjudged_on("bad"), cfg=cfg, seed={2: 0.5})
    assert record["batch"] == {"1": 0.5, "2": None}  # MINER: fn_0 exact, fn_1 judged a miss
    assert record["running"]["2"] == 0.5
    assert {(l["status"], l["s"]) for l in by_uid(lines)[2]} == {("not_judged", None)}


def test_a_checker_that_breaks_mid_round_voids_the_round(tmp_path):
    """The checker passes the pre-issue self-check, then fails everything, its own sources included:
    the post-round self-check fails too and the round is not scored."""
    calls = []

    def judge(task, src):
        calls.append(src)
        if len(calls) == 1:
            return exact(task, src)
        raise OSError("toolchain gone")

    with pytest.raises(RuntimeError, match="self-check failed"):
        run_round(tmp_path, judge)
    assert not (tmp_path / chain_key(TEST_CHAIN) / "verdicts.jsonl").exists()


N_TASKS = 8


class EightTasks:
    def batch(self, hotkey, round_):
        return [
            Task(
                TaskRequest(
                    task_id=f"{hotkey[:6]}-{i}", round=round_, object_b64=base64.b64encode(b"x").decode(),
                    symbol=f"fn_{i}", tier="O2", flags=("-O2",), context_header="", deadline_block=0,
                ),
                16,
                f"REF {i}",
            )
            for i in range(N_TASKS)
        ]


def overload_judge():
    """A host-load fault model: a 'BOMB' answer holds a worker 0.4 s and comes back not_judged (the real
    checker's host_wallclock); any check started while 2+ bombs are in flight is not judged either."""
    inflight, lock = [0], threading.Lock()

    def judge(task, src):
        if src == "BOMB":
            with lock:
                inflight[0] += 1
            try:
                time.sleep(0.4)
                return Verdict(False, 0.0, "host_wallclock", "stub", NOT_JUDGED)
            finally:
                with lock:
                    inflight[0] -= 1
        with lock:
            overloaded = inflight[0] >= 2
        time.sleep(0.05)
        if overloaded:
            return Verdict(False, 0.0, "host_wallclock", "stub", NOT_JUDGED)
        if src in (task.source, "SOLVED"):
            return Verdict(True, 1.0, None, "stub")
        return Verdict(False, 0.5, None, "stub")

    return judge


def solve_one_and(rest):
    return strategy(lambda t: "SOLVED" if t.symbol == "fn_0" else rest)


@pytest.mark.parametrize("rest", ["WRONG", "BOMB"])
def test_overloading_the_checker_does_not_raise_the_batch_score(tmp_path, rest):
    """A miner solves 1 of 8 tasks. Answering the other 7 with checker bombs must score no better than
    answering them wrong: settle checks run after every check of the round, one at a time."""

    async def go():
        m, srv, axon = await start_miner(strat=solve_one_and(rest), signer=OUTSIDER, chain=miner_chain(), cfg=CFG)
        neurons = [node(0, OWNER), node(2, OUTSIDER.ss58_address, axon=axon), validator_node()]
        v = make_validator(tmp_path, checker(overload_judge()), cfg=CFG, task_source=EightTasks(), workers=4)
        async with new_session() as session:
            _, record = await v.score_round(RoundChain(neurons), MinerLink(VALIDATOR, session), ROUND)
        await srv.close()
        return record, [json.loads(l) for l in v.verdicts.path.read_text().splitlines()]

    record, lines = asyncio.run(go())
    assert record["batch"] == {"2": 0.125}
    assert sum(l["status"] == "not_judged" for l in lines) == 0


def bomber_round(tmp_path, neighbour, cfg=CFG, **overrides):
    """One round: `neighbour` (MINER, uid 1) next to a miner answering every task with a checker bomb
    (OUTSIDER, uid 2), on the overload fault model; returns (weights record, verdict lines)."""

    async def go():
        _, s1, a1 = await start_miner(strat=neighbour, signer=MINER, chain=miner_chain(), cfg=cfg)
        _, s2, a2 = await start_miner(strat=strategy(lambda t: "BOMB"), signer=OUTSIDER, chain=miner_chain(), cfg=cfg)
        neurons = [node(0, OWNER), node(1, MINER.ss58_address, axon=a1), node(2, OUTSIDER.ss58_address, axon=a2),
                   validator_node()]
        v = make_validator(tmp_path, checker(overload_judge()), cfg=cfg, task_source=EightTasks(), workers=4, **overrides)
        async with new_session() as session:
            _, record = await v.score_round(RoundChain(neurons), MinerLink(VALIDATOR, session), ROUND)
        await s1.close()
        await s2.close()
        return record, [json.loads(l) for l in v.verdicts.path.read_text().splitlines()]

    return asyncio.run(go())


@pytest.mark.parametrize(
    "neighbour, batch",
    [(strategy(lambda t: "SOLVED"), 1.0), (solve_one_and("WRONG"), 0.125)],
    ids=["honest", "sybil-partner"],
)
def test_a_bombers_load_does_not_move_its_neighbours_score(tmp_path, neighbour, batch):
    """Before the round-wide settle phase, a bomber's load got an honest 8-of-8 neighbour's correct
    answers settled under that load: B = 0.875, 0.875, 0.714 over three runs. Its Sybil partner
    (1 of 8) got one exclusion: B = 0.143. Now both score exactly what they solved, and nothing
    is left out."""
    record, lines = bomber_round(tmp_path, neighbour)
    assert record["batch"] == {"1": batch, "2": 0.0}
    assert sum(l["status"] == "not_judged" for l in lines) == 0
    assert {l["settled"] for l in lines if l["uid"] == 2} == {"fault_follows_submission"}


def test_past_the_settle_budget_unjudged_answers_score_zero(tmp_path):
    """Each bomb's retry holds the pool 0.4 s; with a 0.7 s budget the bomber gets two settles, and the
    rest score 0 unchecked. The honest neighbour has fewer unjudged answers, so it is settled first."""
    record, lines = bomber_round(tmp_path, strategy(lambda t: "SOLVED"), cfg=replace(CFG, settle_budget_s=0.7))
    assert record["batch"] == {"1": 1.0, "2": 0.0}
    bomber = Counter(l["settled"] for l in lines if l["uid"] == 2)
    assert bomber == {"fault_follows_submission": 2, "over_budget": 6}
    assert record["settle"]["spent"]["2"]["checks"] == 2


def test_settle_checks_stop_at_the_cutoff_and_leave_the_miner_unscored(tmp_path):
    """A cutoff already passed (margin = the whole tempo): OUTSIDER's unjudged answers are not settled,
    and it is not scored this round instead of being scored on what is left."""
    _, [(_, record)], lines = run_round(tmp_path, unjudged_on("bad"), seed={2: 0.5}, settle_margin_blocks=CFG.tempo_blocks)
    assert record["batch"] == {"1": 0.5, "2": None} and record["running"]["2"] == 0.5
    assert {(l["status"], l["settled"], l["s"]) for l in by_uid(lines)[2]} == {("not_judged", "out_of_time", None)}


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


def test_a_round_joined_too_late_holds_the_weights(tmp_path):
    """Nothing is issued or scored, and the weights are set from the running scores as they stand."""
    _, [(wv, record)], lines = run_round(tmp_path, exact, start=EPOCH_START + 51, seed={1: 0.5})
    assert lines == [] and not record["scored"] and record["reason"] == "joined too late"
    assert record["running"] == {"1": 0.5, "2": 0.0} and wv.weights[1] > 0


def test_a_validator_miners_would_refuse_holds_the_weights_instead_of_zeroing_everyone(tmp_path):
    """Back after an outage longer than the miners' active window: it must not score every miner no_answer."""
    stale = validator_node(last_update=EPOCH_START - 3 * 360 - 1)
    _, [(wv, record)], lines = run_round(tmp_path, exact, me=stale, seed={1: 0.81, 2: 0.69})
    assert lines == [] and not record["scored"] and record["reason"].startswith("not an active validator")
    assert record["running"] == {"1": 0.81, "2": 0.69}
    assert set(wv.weights) == {0, 1, 2}


def test_a_retried_round_reuses_its_tasks(tmp_path):
    made = Counter()

    class Counting(TwoTasks):
        def batch(self, hotkey, round_):
            made[hotkey] += 1
            return super().batch(hotkey, round_)

    _, results, lines = run_round(tmp_path, exact, rounds=2, task_source=Counting())
    assert set(made.values()) == {1}
    assert all(l["s"] == 1.0 for l in lines)


def test_verdicts_of_a_purged_chain_do_not_swallow_the_new_chains(tmp_path):
    """Same genesis (a purged dev chain), new subnet registration block: a separate directory, so the new
    chain's round 9 is written in full even though its dev task ids equal the old chain's."""
    rec = lambda r, t: {"round": r, "hotkey": "hk", "task_id": t}
    old = make_validator(tmp_path, checker(exact))
    for r in range(9, 30):
        old.verdicts.append_round(r, [rec(r, f"t{i}") for i in range(8)])
    purged = make_validator(tmp_path, checker(exact), chain={**TEST_CHAIN, "subnet_registered_at": 77})
    assert purged.verdicts.path != old.verdicts.path
    assert purged.verdicts.append_round(9, [rec(9, f"t{i}") for i in range(8)]) == 8


def test_verdict_lines_carry_the_chain(tmp_path):
    _, _, lines = run_round(tmp_path, exact)
    assert {l["chain"] for l in lines} == {chain_key(TEST_CHAIN)}


def test_state_from_before_chain_directories_is_adopted_only_by_its_own_chain(tmp_path):
    (tmp_path / "scores.json").write_text(json.dumps({"chain": TEST_CHAIN, "last_round": 5, "entries": {}}))
    (tmp_path / "verdicts.jsonl").write_text('{"round": 5}\n')
    other = make_validator(tmp_path, checker(exact), chain={**TEST_CHAIN, "subnet_registered_at": 77})
    assert other.scores.last_round is None and (tmp_path / "scores.json").exists()
    same = make_validator(tmp_path, checker(exact))
    assert same.scores.last_round == 5 and same.verdicts.path.read_text() == '{"round": 5}\n'
    assert not (tmp_path / "scores.json").exists()


class EpochClock:
    def __init__(self, epochs):
        self.epochs = list(epochs)

    async def read(self, what, netuid=None):
        return {"epoch_index": self.epochs.pop(0) if len(self.epochs) > 1 else self.epochs[0]}


def test_the_watchdog_exits_once_two_epochs_pass_without_a_round(tmp_path):
    exits = []
    v = make_validator(tmp_path, checker(exact))
    v.exit = exits.append
    v.progress_epoch = 7
    asyncio.run(asyncio.wait_for(v.watchdog(EpochClock([7, 8, 8, 9])), 5))
    assert exits == [1]


def test_the_loop_monitor_exits_when_the_event_loop_stops_running(tmp_path):
    exits = []
    v = make_validator(tmp_path, checker(exact))
    v.exit = exits.append
    v.heartbeat = time.monotonic() - 10
    v.loop_monitor(0.2)
    assert exits == [1]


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
    v = make_validator(tmp_path, dev_checker, cfg=SeasonConfig(checker_version="stub"), allow_private_axons=False)
    testnet = next(g for g, name in PUBLIC_GENESIS.items() if name == "testnet")
    with pytest.raises(NotLocalnet):
        asyncio.run(v.require_chain(ChainId(testnet, alice_ss58())))


def test_validator_with_an_unpinned_checker_refuses_a_testnet_node(tmp_path):
    v = make_validator(tmp_path, checker(exact), cfg=SeasonConfig(checker_version="kober-checker/1"), allow_private_axons=False)
    testnet = next(g for g, name in PUBLIC_GENESIS.items() if name == "testnet")
    with pytest.raises(NotLocalnet, match="Season pins"):
        asyncio.run(v.require_chain(ChainId(testnet, alice_ss58())))


def test_validator_allowing_private_axons_refuses_a_loopback_node_of_testnet(tmp_path):
    v = make_validator(tmp_path, checker(exact), cfg=SeasonConfig(checker_version="stub"), allow_private_axons=True)
    testnet = next(g for g, name in PUBLIC_GENESIS.items() if name == "testnet")
    with pytest.raises(NotLocalnet, match="--allow-private-axons"):
        asyncio.run(v.require_chain(ChainId(testnet, alice_ss58())))
    asyncio.run(v.require_chain(ChainId(DEV_GENESIS, alice_ss58())))


@pytest.mark.parametrize("use_env", [False, True])
def test_main_refuses_private_axons_on_a_non_local_url(monkeypatch, use_env):
    from kober_subnet import validator

    argv = ["validator", "--wallet", "w", "--netuid", "2", "--network", "test", "--task-source", "dev", "--checker", "dev"]
    if use_env:
        monkeypatch.setenv("KOBER_ALLOW_PRIVATE_AXONS", "1")
    else:
        argv.append("--allow-private-axons")
    monkeypatch.setattr("sys.argv", argv)
    with pytest.raises(SystemExit, match="local chain only"):
        validator.main()


def test_validator_with_pinned_real_parts_does_not_need_a_dev_chain(tmp_path):
    v = make_validator(tmp_path, checker(exact), cfg=SeasonConfig(checker_version="stub"), allow_private_axons=False)
    testnet = next(g for g, name in PUBLIC_GENESIS.items() if name == "testnet")
    asyncio.run(v.require_chain(ChainId(testnet, "5F1LQmVmaJ7nFr1RiUjveiifxizx43ZQQQpmQAwFZTE52oZM")))
