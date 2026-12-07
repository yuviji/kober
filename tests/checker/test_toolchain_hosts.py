"""Each host architecture has its own pinned package set and toolchain_id; only amd64 is the Season's."""

from __future__ import annotations

import shutil

import pytest

from kober.checker import checker_version
from kober.checker import toolchain as tc


def test_the_season_toolchain_is_the_amd64_one():
    assert tc.HOST_TOOLCHAINS["amd64"].toolchain_id == tc.SEASON_TOOLCHAIN_ID == "gcc-13.3.0-16-x86_64-linux-gnu"
    assert tc.HOST_TOOLCHAINS["arm64"].toolchain_id != tc.SEASON_TOOLCHAIN_ID


def test_this_host_names_its_own_toolchain_in_checker_version():
    host = tc.host_toolchain()
    assert tc.TOOLCHAIN_ID == host.toolchain_id
    assert f"+{host.toolchain_id}+" in checker_version()
    assert (tc.SEASON_TOOLCHAIN_ID in checker_version()) == (tc.HOST_ARCH == "amd64")


def test_every_host_has_a_complete_package_set():
    for arch, host in tc.HOST_TOOLCHAINS.items():
        packages = tc.load_packages(arch)
        names = {p.name for p in packages}
        assert {"gcc-13-x86-64-linux-gnu", "cpp-13-x86-64-linux-gnu", "binutils-x86-64-linux-gnu", "libc6"} <= names
        assert all(p.url.endswith(f"_{arch}.deb") and len(p.sha256) == 64 for p in packages)
        assert tc.GCC_DRIVER in host.binaries
        assert len(host.binaries) == 3


def test_another_hosts_pins_do_not_change_this_hosts_manifest(tmp_path, monkeypatch):
    src = tc.toolchain_source_dir()
    copy = tmp_path / "toolchain"
    shutil.copytree(src, copy)
    before = tc.manifest_hash()
    other = next(arch for arch in tc.HOST_TOOLCHAINS if arch != tc.HOST_ARCH)
    lock = copy / "packages.lock"
    lock.write_text(
        "".join(
            line.replace("\t", "\tX", 1) if line.startswith(f"{other}\t") else line
            for line in lock.read_text().splitlines(keepends=True)
        )
    )
    monkeypatch.setattr(tc, "toolchain_source_dir", lambda: copy)
    assert tc.manifest_hash() == before
    lock.write_text(lock.read_text().replace("\t2.44-3\t", "\t2.44-4\t"))
    assert tc.manifest_hash() != before


X86_CPUINFO = "processor\t: 0\nvendor_id\t: GenuineIntel\nflags\t\t: fpu vme de pse tsc msr sse sse2\n"
# What an x86-64 process sees under Rosetta or qemu-user: the arm64 kernel's view of the real CPU.
ARM_CPUINFO = "processor\t: 0\nBogoMIPS\t: 48.00\nFeatures\t: fp asimd evtstrm aes\nCPU implementer\t: 0x61\n"


@pytest.mark.parametrize(
    ("machine", "cpuinfo", "arch"),
    [
        ("x86_64", X86_CPUINFO, "amd64"),
        ("x86_64", ARM_CPUINFO, tc.EMULATED_AMD64),
        ("x86_64", "", tc.EMULATED_AMD64),  # no /proc/cpuinfo: not Linux
        ("aarch64", ARM_CPUINFO, "arm64"),
    ],
)
def test_emulated_x86_64_is_its_own_host(machine, cpuinfo, arch):
    assert tc._host_arch(machine, cpuinfo) == arch


def test_an_emulated_host_cannot_report_a_checker_version(monkeypatch):
    monkeypatch.setattr(tc, "HOST_ARCH", tc.EMULATED_AMD64)
    monkeypatch.setattr(tc, "_HOST", None)
    with pytest.raises(tc.ToolchainError, match="emulation"):
        tc.host_toolchain()
    checker_version.cache_clear()
    try:
        with pytest.raises(tc.ToolchainError, match="emulation"):
            checker_version()
    finally:
        monkeypatch.undo()
        checker_version.cache_clear()
