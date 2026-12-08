"""PoolTaskSource: a directory of pre-generated private tasks, issued once, deterministically; the NoTasks round."""

import asyncio
import json

import pytest
from kober_subnet.config import SEASON_1
from kober_subnet.link import MinerLink, new_session
from kober_subnet.pool import NoTasks, PoolRefused, PoolTaskSource, public_reason
from kober_subnet.validator import load_components
from test_rounds import OWNER, ROUND, RoundChain, checker, exact, miner_chain, node, validator_node
from test_transport import MINER, VALIDATOR, make_validator, start_miner

HK_A, HK_B = "hotkey-a", "hotkey-b"


def make_pool(root, n=20, **index):
    root.mkdir(parents=True, exist_ok=True)
    tasks = []
    for i in range(n):
        tid = f"{i:024x}"
        d = root / tid
        d.mkdir()
        (d / "target.o").write_bytes(b"\x7fELF" + bytes([i]))
        (d / "context.h").write_text(f"/* ctx {i} */\n")
        (d / "secret.c").write_text(f"int fn_{i}(void) {{ return {i}; }}\n")
        (d / "task.json").write_text(json.dumps({
            "task_id": tid, "symbol": f"fn_{i}", "tier": "O2", "flags": ["-c", "-O2"], "n_insns": 20 + i,
            "object_file": "target.o", "context_header_file": "context.h",
        }))
        tasks.append({"task_id": tid, "tier": "O2", "n_insns": 20 + i, "symbol": f"fn_{i}"})
    (root / "index.json").write_text(json.dumps({"private": True, "hotkeys": ["slot-0"], "tasks": tasks, **index}))
    return root


def ids(batch):
    return [t.task_id for t in batch]


def test_a_batch_is_deterministic_and_survives_a_restart(tmp_path):
    pool = make_pool(tmp_path / "pool")
    a = PoolTaskSource(pool, tmp_path / "ledger.json")
    first = a.batch(HK_A, 3)
    assert len(first) == SEASON_1.batch_size
    assert ids(a.batch(HK_A, 3)) == ids(first)
    restarted = PoolTaskSource(pool, tmp_path / "ledger.json")
    again = restarted.batch(HK_A, 3)
    assert [t.request for t in again] == [t.request for t in first]


def test_task_content_reaches_the_request_and_the_secret_stays_validator_side(tmp_path):
    t = PoolTaskSource(make_pool(tmp_path / "pool"), tmp_path / "ledger.json").batch(HK_A, 9)[0]
    i = int(t.task_id, 16)
    assert t.request.round == 9 and t.request.symbol == f"fn_{i}" and t.request.flags == ("-c", "-O2")
    assert t.request.object_bytes == b"\x7fELF" + bytes([i]) and t.request.context_header == f"/* ctx {i} */\n"
    assert t.instruction_count == 20 + i and t.source == f"int fn_{i}(void) {{ return {i}; }}\n"
    assert "return" not in json.dumps(t.request.to_dict())


def test_no_task_goes_to_a_second_miner_or_a_later_round(tmp_path):
    src = PoolTaskSource(make_pool(tmp_path / "pool", n=20), tmp_path / "ledger.json")
    a, b = ids(src.batch(HK_A, 1)), ids(src.batch(HK_B, 1))
    later = ids(src.batch(HK_A, 2))
    assert len({*a, *b, *later}) == len(a) + len(b) + len(later)
    assert len(a) == len(b) == 8 and len(later) == 4  # 20 tasks: what is left goes out, then nothing
    assert src.batch(HK_B, 2) == [] and src.remaining() == 0


def test_the_ledger_keeps_a_task_assigned_across_restarts(tmp_path):
    pool = make_pool(tmp_path / "pool", n=16)
    a = ids(PoolTaskSource(pool, tmp_path / "ledger.json").batch(HK_A, 1))
    b = ids(PoolTaskSource(pool, tmp_path / "ledger.json").batch(HK_B, 1))
    assert set(a).isdisjoint(b)


def test_the_assignment_differs_per_miner(tmp_path):
    pool = make_pool(tmp_path / "pool", n=40)
    a = ids(PoolTaskSource(pool, tmp_path / "la.json").batch(HK_A, 1))
    b = ids(PoolTaskSource(pool, tmp_path / "lb.json").batch(HK_B, 1))
    assert a != b


def test_a_ledger_from_another_pool_is_refused(tmp_path):
    PoolTaskSource(make_pool(tmp_path / "p1", n=10), tmp_path / "ledger.json").batch(HK_A, 1)
    with pytest.raises(PoolRefused, match="belongs to pool"):
        PoolTaskSource(make_pool(tmp_path / "p2", n=11), tmp_path / "ledger.json")


def test_a_directory_without_an_index_is_not_a_pool(tmp_path):
    (tmp_path / "x").mkdir()
    with pytest.raises(PoolRefused, match="no index.json"):
        PoolTaskSource(tmp_path / "x", tmp_path / "ledger.json")


@pytest.mark.parametrize(
    "index, why",
    [
        ({"seed": "kober-public-demo-seed-v1"}, "public demo seed"),
        ({"hotkeys": ["demo-hotkey-0"]}, "public demo hotkeys"),
        ({"private": False}, "private"),
    ],
)
def test_a_public_pool_is_refused_off_a_dev_chain(tmp_path, index, why):
    src = PoolTaskSource(make_pool(tmp_path / "pool", **index), tmp_path / "ledger.json")
    with pytest.raises(PoolRefused, match=why):
        src.check_chain(dev_chain=False)
    src.check_chain(dev_chain=True)


def test_the_public_sample_directory_is_refused_even_if_marked_private(tmp_path):
    sample = make_pool(tmp_path / "corpus" / "sample-tasks")
    src = PoolTaskSource(sample, tmp_path / "ledger.json")
    with pytest.raises(PoolRefused, match="sample-tasks"):
        src.check_chain(dev_chain=False)


def test_the_repos_own_sample_tasks_are_public():
    from pathlib import Path

    root = Path(__file__).resolve().parents[2] / "corpus" / "sample-tasks"
    assert public_reason(root, json.loads((root / "index.json").read_text()))


def test_a_private_pool_is_accepted_on_any_chain(tmp_path):
    PoolTaskSource(make_pool(tmp_path / "pool"), tmp_path / "ledger.json").check_chain(dev_chain=False)


def test_load_components_wiring(tmp_path):
    pool = make_pool(tmp_path / "pool")
    net = "ws://127.0.0.1:9944"
    source, chk = load_components("none", "pending", net, SEASON_1)
    assert isinstance(source, NoTasks) and chk.version == SEASON_1.checker_version
    with pytest.raises(SystemExit, match="real checker"):
        load_components("pool", "pending", net, SEASON_1, str(pool), tmp_path / "l.json")
    with pytest.raises(SystemExit, match="goes with"):
        load_components("dev", "pending", net, SEASON_1)
    with pytest.raises(SystemExit, match="refusing to start"):
        load_components("pool", "dev", net, SEASON_1, str(tmp_path / "empty"), tmp_path / "l.json")


def test_a_round_with_no_tasks_holds_the_weights_on_the_burn_uid(tmp_path):
    """The testnet validator before a private pool exists: nothing issued, nobody scored, all weight to the burn."""

    async def go():
        _, srv, axon = await start_miner(chain=miner_chain())
        neurons = [node(0, OWNER), node(1, MINER.ss58_address, axon=axon), validator_node()]
        v = make_validator(tmp_path, checker(exact), task_source=NoTasks())
        async with new_session() as session:
            wv, record = await v.score_round(RoundChain(neurons), MinerLink(VALIDATOR, session), ROUND)
        await srv.close()
        return wv, record, v

    wv, record, v = asyncio.run(go())
    assert record["scored"] is False and "no tasks issued" in record["reason"]
    assert wv.weights == {0: 1.0} and wv.utilisation == 0.0
    assert not v.verdicts.path.exists() or not v.verdicts.path.read_text()


def test_a_miner_the_pool_cannot_serve_is_not_scored_and_keeps_its_running_score(tmp_path):
    pool = make_pool(tmp_path / "pool", n=8)

    async def go():
        m1, s1, a1 = await start_miner(chain=miner_chain())
        neurons = [node(0, OWNER), node(1, MINER.ss58_address, axon=a1), validator_node()]
        src = PoolTaskSource(pool, tmp_path / "ledger.json")
        src.batch("someone-else", ROUND)  # takes all 8
        v = make_validator(tmp_path / "v", checker(exact), task_source=src)
        v.scores.commit(ROUND - 1, {1: (MINER.ss58_address, 1, 0.4)})
        async with new_session() as session:
            out = await v.score_round(RoundChain(neurons), MinerLink(VALIDATOR, session), ROUND)
        await s1.close()
        return out

    wv, record = asyncio.run(go())
    assert record["scored"] is False  # nothing issued to anyone this round
    assert record["running"] == {"1": 0.4}
