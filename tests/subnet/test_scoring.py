import math
from types import MappingProxyType

import pytest
from kober_subnet.config import SEASON_1, SeasonConfig
from kober_subnet.scoring import (
    ScoredTask,
    batch_score,
    compute_weights,
    task_score,
    task_weight,
    update_running,
)

BURN = 0


class TestTaskScore:
    def test_exact_match_is_one(self):
        assert task_score(True, 1.0) == 1.0

    def test_exact_wins_even_if_m_reported_low(self):
        assert task_score(True, 0.0) == 1.0

    @pytest.mark.parametrize("m", [0.0, 0.5, 0.89, 0.8999999])
    def test_below_threshold_is_zero(self, m):
        assert task_score(False, m) == 0.0

    def test_threshold_is_zero(self):
        assert task_score(False, 0.9) == 0.0

    def test_near_miss_curve(self):
        assert task_score(False, 0.95) == pytest.approx(0.2 * 0.25)
        assert task_score(False, 0.99) == pytest.approx(0.2 * 0.81)

    def test_non_exact_never_reaches_a_match(self):
        assert task_score(False, 1.0) == pytest.approx(0.2)
        assert task_score(False, 1.5) == pytest.approx(0.2)

    def test_rejected_scores_zero(self):
        assert task_score(True, 1.0, rejected=True) == 0.0
        assert task_score(False, 0.99, rejected=True) == 0.0


class TestTaskWeight:
    @pytest.mark.parametrize(
        "tier,factor", [("O0", 0.5), ("O1", 1.0), ("O2", 1.5), ("Os", 1.5), ("long", 2.0)]
    )
    def test_opt_factors(self, tier, factor):
        assert task_weight(100, tier) == pytest.approx(10 * factor)

    def test_unknown_tier(self):
        with pytest.raises(ValueError):
            task_weight(16, "O3")

    def test_negative_count(self):
        with pytest.raises(ValueError):
            task_weight(-1, "O2")


class TestBatchAndRunning:
    def test_weighted_mean(self):
        tasks = [ScoredTask(weight=3.0, score=1.0), ScoredTask(weight=1.0, score=0.0)]
        assert batch_score(tasks) == pytest.approx(0.75)

    def test_empty_batch(self):
        assert batch_score([]) == 0.0

    def test_hard_task_counts_more(self):
        easy = task_weight(16, "O0")
        hard = task_weight(400, "long")
        solved_hard = batch_score([ScoredTask(easy, 0.0), ScoredTask(hard, 1.0)])
        solved_easy = batch_score([ScoredTask(easy, 1.0), ScoredTask(hard, 0.0)])
        assert solved_hard > solved_easy

    def test_ema_step(self):
        assert update_running(0.0, 1.0) == pytest.approx(0.1)
        assert update_running(0.5, 0.5) == pytest.approx(0.5)

    def test_new_hotkey_needs_many_tempos(self):
        s = 0.0
        for _ in range(20):  # 20 tempos ~ a day at 72 min per tempo
            s = update_running(s, 1.0)
        assert s == pytest.approx(1 - 0.9**20)
        assert 0.85 < s < 0.9


F05 = SeasonConfig(floor=0.05)  # the worked arithmetic below is at the old placeholder floor


class TestWeights:
    def test_no_miner_above_floor_burns_everything(self):
        wv = compute_weights({1: 0.0, 2: 0.03, 3: 0.05}, burn_uid=BURN, cfg=SeasonConfig(floor=0.05))
        assert wv.utilisation == 0.0
        assert wv.weights == {BURN: 1.0}

    def test_no_miners_at_all(self):
        assert compute_weights({}, burn_uid=BURN).weights == {BURN: 1.0}

    def test_one_perfect_miner(self):
        wv = compute_weights({1: 1.0}, burn_uid=BURN)
        q = 1.0 - SEASON_1.floor
        assert wv.utilisation == pytest.approx(q / SEASON_1.q_target)
        assert wv.utilisation == pytest.approx(1 / 8)
        assert wv.weights[1] == pytest.approx(1 / 8)
        assert wv.weights[BURN] == pytest.approx(7 / 8)

    def test_season_1_floor_is_the_measured_zero(self):
        assert SEASON_1.floor == 0.0  # docs/floor/season1-floor.json: the floor miner is paid nothing
        assert compute_weights({1: 0.0}, burn_uid=BURN).weights == {BURN: 1.0}
        assert compute_weights({1: 0.01}, burn_uid=BURN).weights[1] > 0

    def test_eight_perfect_miners_use_everything(self):
        wv = compute_weights({uid: 1.0 for uid in range(1, 9)}, burn_uid=BURN)
        assert wv.utilisation == pytest.approx(1.0)
        assert wv.weights[BURN] == pytest.approx(0.0, abs=1e-12)
        for uid in range(1, 9):
            assert wv.weights[uid] == pytest.approx(1 / 8)

    @pytest.mark.parametrize("n,score", [(8, 1.0), (20, 1.0), (14, 0.9), (27, 0.9), (27, 0.77), (28, 0.9)])
    def test_full_utilisation_burns_exactly_zero(self, n, score):
        """14 miners at 0.9 and 27 at 0.77 summed to just over 1.0 and gave a burn of -2.2e-16."""
        wv = compute_weights({uid: score for uid in range(1, n + 1)}, burn_uid=BURN)
        assert wv.utilisation == 1.0
        assert wv.burn_weight == 0.0
        assert wv.weights[BURN] == 0.0
        assert all(w >= 0.0 for w in wv.weights.values())

    def test_utilisation_is_capped(self):
        wv = compute_weights({uid: 1.0 for uid in range(1, 21)}, burn_uid=BURN)
        assert wv.utilisation == 1.0
        assert sum(wv.weights.values()) == pytest.approx(1.0)

    def test_weights_sum_to_one(self):
        wv = compute_weights({1: 0.4, 2: 0.2, 3: 0.06, 4: 0.01}, burn_uid=BURN, cfg=F05)
        assert sum(wv.weights.values()) == pytest.approx(1.0)
        assert 4 not in wv.weights  # below the floor: no weight
        assert wv.weights[1] > wv.weights[2] > wv.weights[3] > 0

    def test_squared_quality(self):
        wv = compute_weights({1: 0.45, 2: 0.25}, burn_uid=BURN, cfg=F05)
        assert wv.weights[1] / wv.weights[2] == pytest.approx((0.4 / 0.2) ** 2)

    def test_burn_uid_is_never_a_miner(self):
        wv = compute_weights({BURN: 1.0, 1: 0.5}, burn_uid=BURN, cfg=F05)
        assert BURN not in wv.q
        assert wv.weights[1] == pytest.approx(0.45 / F05.q_target)

    def test_sybil_split_earns_less_than_consolidation(self):
        """The same solving capacity on one hotkey beats it split across two.

        Hotkey A solves every task (S -> 1). Split, the same capacity covers
        half of each sybil's (distinct) tasks, so each converges to S = 0.5.
        An honest rival R solves everything either way.
        """
        consolidated = compute_weights({1: 1.0, 9: 1.0}, burn_uid=BURN, cfg=F05)
        split = compute_weights({1: 0.5, 2: 0.5, 9: 1.0}, burn_uid=BURN, cfg=F05)
        whole = consolidated.weights[1]
        pieces = split.weights[1] + split.weights[2]
        assert pieces < whole
        # whole  = (1.90 / 7.6) * 0.9025 / (2 * 0.9025)              = 0.1250
        # pieces = (1.85 / 7.6) * 2 * 0.2025 / (2 * 0.2025 + 0.9025) = 0.0754
        # so splitting forfeits ~40% before the extra registration burn.
        assert whole == pytest.approx(0.125)
        assert pieces / whole == pytest.approx(0.6032, abs=1e-4)

    def test_floor_shifts_with_config(self):
        cfg = SeasonConfig(floor=0.3)
        assert compute_weights({1: 0.29}, burn_uid=BURN, cfg=cfg).weights == {BURN: 1.0}
        assert compute_weights({1: 0.31}, burn_uid=BURN, cfg=cfg).weights[1] > 0

    def test_q_target_definition(self):
        assert SEASON_1.q_target == pytest.approx(8 * (1 - SEASON_1.floor))
        assert math.isclose(SeasonConfig(floor=0.05).q_target, 7.6)


class TestNearMissFarming:
    def test_near_miss_only_miner_earns_nothing_at_measured_floor(self):
        """m = 0.99 on every task, never an exact match.

        Its running score converges to the near-miss credit 0.2 * 0.9^2 = 0.162,
        which clears the placeholder F = 0.05 (alone it takes 0.112 / 7.6 = 1.47%
        of emission). This is why F has to be measured with this same task score,
        near misses included: at any F >= 0.162 it earns nothing.
        """
        batch = batch_score([ScoredTask(task_weight(n, tier), task_score(False, 0.99)) for n, tier in
                             [(16, "O0"), (36, "O1"), (49, "O2"), (64, "Os")] * 2])
        s = 0.0
        for _ in range(200):
            s = update_running(s, batch)
        assert s == pytest.approx(0.162)

        placeholder = compute_weights({1: s}, burn_uid=BURN, cfg=F05)
        assert placeholder.weights[1] == pytest.approx((0.162 - 0.05) / 7.6)
        measured_zero = compute_weights({1: s}, burn_uid=BURN)  # Season 1's measured F = 0: near misses are paid
        assert measured_zero.weights[1] == pytest.approx(0.162 / 8)

        measured = SeasonConfig(floor=0.17)
        assert compute_weights({1: s, 2: 1.0}, burn_uid=BURN, cfg=measured).weights.get(1, 0.0) == 0.0


class TestScoreBook:
    CHAIN = MappingProxyType({"genesis": "0xabc", "netuid": 2, "subnet_registered_at": 100})

    def test_persists_and_remembers_round(self, tmp_path):
        from kober_subnet.validator import ScoreBook

        book = ScoreBook(tmp_path / "scores.json", dict(self.CHAIN))
        assert book.last_round is None
        book.set(2, "hk-a", 150, 0.4)
        book.save(7)
        again = ScoreBook(tmp_path / "scores.json", dict(self.CHAIN))
        assert again.get(2, "hk-a", 150) == 0.4
        assert again.last_round == 7

    def test_new_hotkey_or_registration_starts_at_zero(self, tmp_path):
        from kober_subnet.validator import ScoreBook

        book = ScoreBook(tmp_path / "scores.json", dict(self.CHAIN))
        book.set(2, "hk-a", 150, 0.4)
        assert book.get(2, "hk-b", 150) == 0.0  # uid taken by another hotkey
        assert book.get(2, "hk-a", 900) == 0.0  # same hotkey, deregistered and registered again

    def test_prune_drops_gone_and_reregistered_uids(self, tmp_path):
        from kober_subnet.validator import ScoreBook

        book = ScoreBook(tmp_path / "scores.json", dict(self.CHAIN))
        book.set(2, "hk-a", 150, 0.4)
        book.set(3, "hk-b", 160, 0.3)
        book.set(4, "hk-c", 170, 0.2)
        dropped = book.prune({2: ("hk-a", 150), 3: ("hk-b", 999)})
        assert sorted(dropped) == [3, 4]
        assert set(book.entries) == {"2"}

    @pytest.mark.parametrize("field,value", [("genesis", "0xdef"), ("netuid", 3), ("subnet_registered_at", 101)])
    def test_other_chain_or_subnet_resets_everything(self, tmp_path, field, value):
        from kober_subnet.validator import ScoreBook

        book = ScoreBook(tmp_path / "scores.json", dict(self.CHAIN))
        book.set(2, "hk-a", 150, 0.4)
        book.save(7)
        other = ScoreBook(tmp_path / "scores.json", {**self.CHAIN, field: value})
        assert other.entries == {} and other.last_round is None

    def test_legacy_file_without_chain_identity_resets(self, tmp_path):
        from kober_subnet.validator import ScoreBook

        path = tmp_path / "scores.json"
        path.write_text('{"2": {"S": 0.9, "hotkey": "hk-a", "round": 29}}')
        assert ScoreBook(path, self.CHAIN).entries == {}


# Every validator commits this hash on chain. Changing it is a Season change:
# update it on purpose, together with the announcement.
SEASON_1_HASH = "11c16913c51b52bc5d877d4792fd30c2fa909a01824378e1e801603bf3348a01"


def test_the_season_1_config_hash_is_pinned():
    assert SEASON_1.config_hash() == SEASON_1_HASH
    assert SEASON_1.commitment_payload() == f"kober:cfg:{SEASON_1_HASH}"


@pytest.mark.parametrize("change", [{"floor": 0.06}, {"checker_version": "kober-checker/1"}, {"settle_budget_s": 31.0}])
def test_any_config_change_moves_the_hash(change):
    assert SeasonConfig(**change).config_hash() != SEASON_1_HASH
