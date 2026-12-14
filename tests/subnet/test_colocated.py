"""--colocated-miner: loopback axons only, only for the named hotkeys, flagged in records."""

import argparse
from types import SimpleNamespace

from kober_subnet.link import loopback_axon
from kober_subnet.validator import Validator


def test_loopback_axon():
    assert loopback_axon("127.0.0.1:8091")
    assert loopback_axon("[::1]:8091")
    assert not loopback_axon("10.0.0.5:8091")
    assert not loopback_axon("192.168.1.2:8091")
    assert not loopback_axon("127.0.0.1:0")
    assert not loopback_axon("localhost:8091")
    assert not loopback_axon("8.8.8.8:8091")


def bare(colocated):
    v = Validator.__new__(Validator)
    v.args = argparse.Namespace(allow_private_axons=False, colocated_miner=colocated)
    v.colocated = frozenset(colocated)
    return v


def test_axon_allowed_only_listed_loopback():
    v = bare(["HK_A"])
    assert v.axon_allowed(SimpleNamespace(uid=1, hotkey="HK_A", axon="127.0.0.1:9001"))
    assert not v.axon_allowed(SimpleNamespace(uid=2, hotkey="HK_B", axon="127.0.0.1:9002"))
    assert not v.axon_allowed(SimpleNamespace(uid=1, hotkey="HK_A", axon="10.1.2.3:9001"))
    assert v.axon_allowed(SimpleNamespace(uid=3, hotkey="HK_B", axon="8.8.8.8:9003"))


def test_no_colocated_by_default():
    v = bare([])
    assert not v.axon_allowed(SimpleNamespace(uid=1, hotkey="HK_A", axon="127.0.0.1:9001"))
