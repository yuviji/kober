"""The spend ledger and the xAI model's billing. No network, no key: urlopen is replaced by a fake."""

from __future__ import annotations

import io
import json
import multiprocessing
import socket
import threading
import urllib.error
import urllib.request

import pytest

from kober.agent.budget import BudgetExceeded, SpendLedger
from kober.agent.model import ModelError, XaiModel, table_cost, usage_cost, worst_case_usd

FAKE_KEY = "xai-TESTKEY0123456789"
MSGS = [{"role": "system", "content": "s"}, {"role": "user", "content": "hello " * 100}]


class FakeResp:
    def __init__(self, body: dict):
        self.raw = json.dumps(body).encode()

    def read(self):
        return self.raw

    def __enter__(self):
        return self

    def __exit__(self, *a):
        return False


def reply(text="```c\nint f(void){return 1;}\n```", **usage):
    u = {"prompt_tokens": 1000, "completion_tokens": 200, "completion_tokens_details": {"reasoning_tokens": 150}}
    u.update(usage)
    return {"choices": [{"message": {"content": text}}], "usage": u}


@pytest.fixture(autouse=True)
def key(monkeypatch):
    monkeypatch.setenv("XAI_API_KEY", FAKE_KEY)


@pytest.fixture
def spy(monkeypatch):
    """Replace urlopen; `spy.queue` holds responses (dicts) or exceptions to raise; `spy.calls` counts requests."""
    state = type("S", (), {"calls": 0, "queue": [], "last": None})()

    def fake(req, timeout=None):
        state.calls += 1
        state.last = req
        item = state.queue.pop(0)
        if isinstance(item, BaseException):
            raise item
        return FakeResp(item)

    monkeypatch.setattr(urllib.request, "urlopen", fake)
    return state


def ledger(tmp_path, cap):
    return SpendLedger(tmp_path / "spend.json", cap)


def test_cost_from_ticks_beats_table():
    usage = {"prompt_tokens": 1000, "completion_tokens": 200, "cost_in_usd_ticks": 123_000_000}
    usd, p, c, r = usage_cost("grok-4.7", usage)
    assert usd == pytest.approx(0.0123) and (p, c, r) == (1000, 200, 0)


def test_table_cost_adds_reasoning_and_discounts_cache():
    # 800 fresh * $2/M + 200 cached * $0.5/M + (200 + 150) * $6/M
    usd = table_cost("grok-4.7", 1000, 200, 200, 150)
    assert usd == pytest.approx(800 * 2e-6 + 200 * 0.5e-6 + 350 * 6e-6)
    usd2, *_ = usage_cost("grok-4.7", {"prompt_tokens": 1000, "completion_tokens": 200,
                                       "prompt_tokens_details": {"cached_tokens": 200},
                                       "completion_tokens_details": {"reasoning_tokens": 150}})
    assert usd2 == pytest.approx(usd)


def test_worst_case_covers_max_tokens():
    est = worst_case_usd("grok-4.7", MSGS, 16000)
    assert est >= 16000 * 6e-6


def test_unknown_model_refused_without_a_call(tmp_path, spy):
    with pytest.raises(ModelError):
        XaiModel(ledger(tmp_path, 1.0), "grok-9000")
    assert spy.calls == 0


def test_over_cap_sends_nothing(tmp_path, spy):
    led = ledger(tmp_path, 0.05)  # the worst case of a 16000-token call is about $0.10
    model = XaiModel(led, "grok-4.7")
    with pytest.raises(BudgetExceeded):
        model.complete(MSGS)
    assert spy.calls == 0
    assert led.snapshot()["spent_usd"] == 0 and led.snapshot()["reserved_usd"] == 0


def test_call_is_billed_from_ticks_and_reservation_cleared(tmp_path, spy):
    led = ledger(tmp_path, 1.0)
    spy.queue.append(reply(cost_in_usd_ticks=40_000_000))  # $0.004
    r = XaiModel(led, "grok-4.7", task_id="t1").complete(MSGS)
    s = led.snapshot()
    assert r.usd == pytest.approx(0.004) and s["spent_usd"] == pytest.approx(0.004)
    assert s["reserved_usd"] == 0 and s["calls"] == 1
    assert s["reasoning_tokens"] == 150 and s["per_model"]["grok-4.7"]["calls"] == 1
    assert s["recent_calls"][0]["task_id"] == "t1"
    assert "hello" not in json.dumps(s)


def test_missing_ticks_bills_the_table_with_reasoning(tmp_path, spy):
    led = ledger(tmp_path, 1.0)
    spy.queue.append(reply())
    r = XaiModel(led, "grok-4.7").complete(MSGS)
    assert r.usd == pytest.approx(1000 * 2e-6 + 350 * 6e-6)


def test_missing_usage_bills_the_reservation(tmp_path, spy):
    led = ledger(tmp_path, 1.0)
    spy.queue.append({"choices": [{"message": {"content": "x"}}]})
    model = XaiModel(led, "grok-4.7")
    r = model.complete(MSGS)
    assert r.usd == pytest.approx(worst_case_usd("grok-4.7", MSGS, model.reserve_tokens))


def test_cap_stops_a_second_call(tmp_path, spy):
    est = worst_case_usd("grok-4.7", MSGS, XaiModel(ledger(tmp_path / "x", 1.0)).reserve_tokens)
    led = ledger(tmp_path, est * 1.05)
    spy.queue.append(reply(cost_in_usd_ticks=int(est * 1e10)))  # a call that costs its worst case in full
    model = XaiModel(led, "grok-4.7")
    model.complete(MSGS)
    with pytest.raises(BudgetExceeded):
        model.complete(MSGS)
    assert spy.calls == 1


def test_ledger_persists_and_cap_only_tightens(tmp_path):
    a = ledger(tmp_path, 1.0)
    rid = a.reserve(0.3, "grok-4.7")
    a.settle(rid, 0.25, "grok-4.7", 10, 5, 0)
    b = SpendLedger(tmp_path / "spend.json", 5.0)  # a looser cap does not loosen the file's
    assert b.cap_usd == 1.0
    assert b.snapshot()["spent_usd"] == pytest.approx(0.25)
    c = SpendLedger(tmp_path / "spend.json", 0.5)
    assert c.cap_usd == 0.5
    d = SpendLedger(tmp_path / "spend.json")  # no cap given: the file's
    assert d.cap_usd == 0.5
    with pytest.raises(BudgetExceeded):
        d.reserve(0.3)
    with pytest.raises(ValueError):
        SpendLedger(tmp_path / "new.json")


def test_reservations_count_against_the_cap_across_objects(tmp_path):
    a, b = ledger(tmp_path, 1.0), SpendLedger(tmp_path / "spend.json", 1.0)
    a.reserve(0.7)
    with pytest.raises(BudgetExceeded):
        b.reserve(0.4)
    rid = b.reserve(0.3)
    b.release(rid)
    assert a.snapshot()["reserved_usd"] == pytest.approx(0.7)


def _spend(path, n):
    led = SpendLedger(path, 1.0)
    for _ in range(n):
        try:
            led.settle(led.reserve(0.01), 0.01, "m")
        except BudgetExceeded:
            pass


def test_cap_holds_across_processes_and_threads(tmp_path):
    path = tmp_path / "spend.json"
    SpendLedger(path, 1.0)
    procs = [multiprocessing.get_context("fork").Process(target=_spend, args=(path, 60)) for _ in range(3)]
    threads = [threading.Thread(target=_spend, args=(path, 60)) for _ in range(3)]
    for p in procs + threads:
        p.start()
    for p in procs + threads:
        p.join()
    s = SpendLedger(path, 1.0).snapshot()
    assert s["spent_usd"] == pytest.approx(1.0) and s["calls"] == 100 and s["reserved_usd"] == 0


def test_dead_process_reservation_is_charged(tmp_path):
    led = ledger(tmp_path, 1.0)
    state = json.loads(led.path.read_text())
    state["reservations"]["ghost"] = {"usd": 0.2, "model": "m", "task_id": "", "pid": 2**22 + 12345, "time": 0}
    led.path.write_text(json.dumps(state))
    s = led.snapshot()
    assert s["spent_usd"] == pytest.approx(0.2) and s["reserved_usd"] == 0


def test_timeout_charges_the_worst_case_and_is_not_retried(tmp_path, spy):
    led = ledger(tmp_path, 5.0)
    spy.queue.append(socket.timeout("timed out"))
    model = XaiModel(led, "grok-4.7")
    with pytest.raises(ModelError):
        model.complete(MSGS)
    assert spy.calls == 1
    assert led.snapshot()["spent_usd"] == pytest.approx(worst_case_usd("grok-4.7", MSGS, model.reserve_tokens))


def test_http_error_not_billed_and_key_redacted(tmp_path, spy, monkeypatch, caplog):
    monkeypatch.setattr("time.sleep", lambda s: None)
    led = ledger(tmp_path, 5.0)
    body = io.BytesIO(f"bad key {FAKE_KEY} Bearer {FAKE_KEY}".encode())
    err = urllib.error.HTTPError("https://api.x.ai", 401, "no", {}, body)
    spy.queue.append(err)
    with pytest.raises(ModelError) as e:
        XaiModel(led, "grok-4.7").complete(MSGS)
    assert FAKE_KEY not in str(e.value) and FAKE_KEY not in repr(e.value)
    assert "TESTKEY" not in str(e.value)
    assert led.snapshot()["spent_usd"] == 0 and spy.calls == 1  # 401 is not retried
    assert FAKE_KEY not in caplog.text


def test_retries_reserve_each_time_and_server_errors_retry(tmp_path, spy, monkeypatch):
    monkeypatch.setattr("time.sleep", lambda s: None)
    led = ledger(tmp_path, 5.0)
    spy.queue.extend([urllib.error.HTTPError("u", 503, "x", {}, io.BytesIO(b"")), reply(cost_in_usd_ticks=10**7)])
    XaiModel(led, "grok-4.7").complete(MSGS)
    s = led.snapshot()
    assert spy.calls == 2 and s["calls"] == 1 and s["reserved_usd"] == 0


def test_retry_is_refused_when_the_cap_is_gone(tmp_path, spy, monkeypatch):
    monkeypatch.setattr("time.sleep", lambda s: None)
    est = worst_case_usd("grok-4.7", MSGS, XaiModel(ledger(tmp_path / "x", 1.0)).reserve_tokens)
    led = ledger(tmp_path, est * 1.2)
    spy.queue.append(urllib.error.URLError(ConnectionRefusedError()))
    # first attempt fails unbilled and releases; a worst-case timeout would keep it. Here both attempts fit.
    spy.queue.append(socket.timeout())
    with pytest.raises(ModelError):
        XaiModel(led, "grok-4.7").complete(MSGS)  # attempt 2 times out: charged, no attempt 3 (not retried)
    assert spy.calls == 2
    with pytest.raises(BudgetExceeded):
        XaiModel(led, "grok-4.7").complete(MSGS)
    assert spy.calls == 2


def test_reasoning_effort_sent_only_when_set(tmp_path, spy):
    led = ledger(tmp_path, 5.0)
    spy.queue.extend([reply(cost_in_usd_ticks=1), reply(cost_in_usd_ticks=1)])
    XaiModel(led, "grok-4.7").complete(MSGS)
    assert "reasoning_effort" not in json.loads(spy.last.data)
    XaiModel(led, "grok-4.7", reasoning_effort="low").complete(MSGS)
    assert json.loads(spy.last.data)["reasoning_effort"] == "low"
    assert spy.last.get_header("Authorization") == f"Bearer {FAKE_KEY}"  # sent, but only on the wire


def test_no_key_no_request(tmp_path, spy, monkeypatch):
    monkeypatch.delenv("XAI_API_KEY")
    with pytest.raises(ModelError):
        XaiModel(ledger(tmp_path, 1.0), "grok-4.7").complete(MSGS)
    assert spy.calls == 0


class StreamResp(FakeResp):
    """A server-sent-events reply, read line by line."""

    def __init__(self, chunks: list[dict]):
        lines = b"".join(b"data: " + json.dumps(c).encode() + b"\n\n" for c in chunks) + b"data: [DONE]\n\n"
        self._buf = io.BytesIO(lines)

    def readline(self):
        return self._buf.readline()

    def read(self):
        return self._buf.read()


def test_streamed_reply_is_joined_and_billed_from_its_usage(tmp_path, monkeypatch):
    monkeypatch.setenv("XAI_API_KEY", FAKE_KEY)
    led = SpendLedger(tmp_path / "spend.json", 1.0)
    sent = []
    chunks = [{"choices": [{"delta": {"content": "```c\nint f(void)"}}]},
              {"choices": [{"delta": {"content": "{return 1;}\n```"}}]},
              {"choices": [], "usage": {"prompt_tokens": 10, "completion_tokens": 5, "cost_in_usd_ticks": 2 * 10**7}}]

    def opener(req, timeout):
        sent.append(json.loads(req.data))
        return StreamResp(chunks)

    out = XaiModel(led, opener=opener).complete(MSGS)
    assert sent[0]["stream"] is True and sent[0]["stream_options"] == {"include_usage": True}
    assert out.text == "```c\nint f(void){return 1;}\n```"
    assert out.usd == pytest.approx(0.002)
    assert led.snapshot()["spent_usd"] == pytest.approx(0.002)


def test_dropped_connection_is_charged_then_retried(tmp_path, monkeypatch):
    import http.client

    monkeypatch.setenv("XAI_API_KEY", FAKE_KEY)
    monkeypatch.setattr("time.sleep", lambda s: None)
    led = SpendLedger(tmp_path / "spend.json", 1.0)
    calls = []

    def opener(req, timeout):
        calls.append(1)
        if len(calls) == 1:
            raise http.client.RemoteDisconnected("Remote end closed connection without response")
        return FakeResp(reply(cost_in_usd_ticks=10**7))

    model = XaiModel(led, opener=opener)
    out = model.complete(MSGS)
    worst = worst_case_usd(model.name, MSGS, model.reserve_tokens)
    assert len(calls) == 2
    assert out.usd == pytest.approx(0.001)
    assert led.snapshot()["spent_usd"] == pytest.approx(worst + 0.001)


def test_keepalive_lines_are_skipped_and_a_long_stream_is_cut_and_charged(tmp_path, monkeypatch):
    from kober.agent.model import CallTooLong, _read_reply

    chunks = [{"choices": [{"delta": {"content": "hi"}}]},
              {"choices": [], "usage": {"prompt_tokens": 1, "completion_tokens": 1}}]
    resp = StreamResp(chunks)
    resp._buf = io.BytesIO(b": ping\n\n: ping\n\n" + resp._buf.getvalue())
    assert json.loads(_read_reply(resp))["choices"][0]["message"]["content"] == "hi"
    with pytest.raises(CallTooLong):
        _read_reply(StreamResp(chunks), deadline=0.0)

    monkeypatch.setenv("XAI_API_KEY", FAKE_KEY)
    led = SpendLedger(tmp_path / "spend.json", 5.0)
    model = XaiModel(led, opener=lambda req, timeout: StreamResp(chunks), max_call_seconds=-1.0)
    with pytest.raises(ModelError):
        model.complete(MSGS)
    assert led.snapshot()["spent_usd"] == pytest.approx(worst_case_usd(model.name, MSGS, model.reserve_tokens))


def test_cap_never_exceeds_the_approved_ceiling_and_can_be_restored(tmp_path):
    from kober.agent.budget import HARD_CEILING_USD

    led = SpendLedger(tmp_path / "spend.json", 50.0)
    assert led.cap_usd == HARD_CEILING_USD
    SpendLedger(tmp_path / "spend.json", 2.0)  # tightening through the constructor
    assert led.cap_usd == 2.0
    assert led.set_cap(9.5) == 9.5  # an operator may restore it, up to the ceiling only
    with pytest.raises(ValueError):
        led.set_cap(HARD_CEILING_USD + 0.01)
