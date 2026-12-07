"""The pinned Season 1 toolchain: fetch, verify and locate it.

The toolchain is a set of Debian 13 .deb files pinned by version and sha256 in
``toolchain/packages.lock``. They are unpacked into a private root
(``~/.cache/kober/toolchain/<TOOLCHAIN_ID>/root``) that the sandbox mounts as
``/usr``. Nothing on the host's own ``/usr`` is used for compiling.

The lock holds one package set per host architecture, and the host picks its
own. Both produce x86-64 code with GCC 13.3.0 and binutils 2.44, but only the
amd64 set (Debian's native gcc-13) is the Season toolchain. The arm64 set is
Debian's x86-64 cross compiler built from the same sources: a development
host with its own ``toolchain_id``, so its verdicts carry a different
``checker_version`` and can never pass for a Season validator's.
"""

from __future__ import annotations

import hashlib
import io
import json
import os
import platform
import shutil
import sys
import tarfile
import tempfile
import urllib.parse
import urllib.request
from dataclasses import dataclass
from functools import lru_cache
from pathlib import Path

from kober.checker.flags import FIXED_FLAGS, OPT_TIERS


class ToolchainError(RuntimeError):
    pass


# The driver has this name in both package sets, so the stderr lines the
# sandbox matches on are the same on every host.
GCC_DRIVER = "usr/bin/x86_64-linux-gnu-gcc-13"
_ASSEMBLER = "usr/bin/x86_64-linux-gnu-as"


@dataclass(frozen=True)
class HostToolchain:
    """The package set for one host architecture (Debian's name for it)."""

    host: str
    toolchain_id: str
    # Paths inside the unpacked root, and the sha256 each must have.
    binaries: dict[str, str]
    # Symlinks the packages do not ship but the driver needs: (path, target).
    links: tuple[tuple[str, str], ...] = ()


SEASON_TOOLCHAIN_ID = "gcc-13.3.0-16-x86_64-linux-gnu"
HOST_TOOLCHAINS = {
    "amd64": HostToolchain(
        host="amd64",
        toolchain_id=SEASON_TOOLCHAIN_ID,
        binaries={
            "usr/libexec/gcc/x86_64-linux-gnu/13/cc1": "4bb47fee7e230002fbc8f07dfe74b4acf565104be95461d67995becc1ad04401",
            GCC_DRIVER: "81427930f9e5d5045b74a93b81850b1afb7e10be97c8fa35a0b6661db9c39b8a",
            _ASSEMBLER: "07dd8551ea0aa065975e4dddb8e1bb7dc308d12d54eca22c3858db79467c7cb9",
        },
        # The native driver execs plain `as` from PATH; Debian ships that name
        # in the `binutils` package, which would pull in far more than one symlink.
        links=(("usr/bin/as", "x86_64-linux-gnu-as"),),
    ),
    "arm64": HostToolchain(
        host="arm64",
        toolchain_id="gcc-13.3.0-16cross1-x86_64-on-aarch64",
        # The cross driver finds `as` in its tool dir, usr/x86_64-linux-gnu/bin,
        # which the binutils package links to the same x86_64-linux-gnu-as.
        binaries={
            "usr/libexec/gcc-cross/x86_64-linux-gnu/13/cc1": "37ff6487efaa1cd0a07462eeff540f78a4ecc625b43fb74dab7a925a2db9fa21",
            GCC_DRIVER: "26dff21f74d88a8f87b441606d85b6f1deb8fe3a53e9f64e2e1e1de1a5efca61",
            _ASSEMBLER: "fc301938d7058bf3b1b3a664dcc744f3ae7e6abebaf2badb8afc9f4099593ec0",
        },
    ),
}


# An x86-64 process whose /proc/cpuinfo has no x86 "flags" line runs under a
# translator (Rosetta, qemu-user) on another CPU, or not on Linux. The bits it
# produces are the Season's, but its CPU-time limits fall elsewhere, so it is
# not a Season host and does not get the Season toolchain_id.
EMULATED_AMD64 = "amd64-emulated"


def _cpuinfo() -> str:
    try:
        return Path("/proc/cpuinfo").read_text()
    except OSError:
        return ""


def _host_arch(machine: str | None = None, cpuinfo: str | None = None) -> str:
    machine = (machine or platform.machine()).lower()
    arch = {"x86_64": "amd64", "aarch64": "arm64"}.get(machine, machine)
    if arch == "amd64":
        text = _cpuinfo() if cpuinfo is None else cpuinfo
        if not any(line.split(":", 1)[0].strip() == "flags" for line in text.splitlines()):
            return EMULATED_AMD64
    return arch


HOST_ARCH = _host_arch()
_HOST = HOST_TOOLCHAINS.get(HOST_ARCH)
TOOLCHAIN_ID = _HOST.toolchain_id if _HOST else f"unsupported-host-{HOST_ARCH}"
PINNED_BINARIES = _HOST.binaries if _HOST else {}


def host_toolchain() -> HostToolchain:
    if HOST_ARCH == EMULATED_AMD64:
        raise ToolchainError(
            "this x86-64 process finds no x86 CPU flags in /proc/cpuinfo: it runs under emulation "
            "(Rosetta or qemu) or not on Linux, which is not a Season host. Run natively: on Apple "
            "Silicon use the arm64 dev container (scripts/dev/linux.sh)."
        )
    if _HOST is None:
        raise ToolchainError(
            f"no pinned toolchain for host architecture {HOST_ARCH!r} (supported: {', '.join(HOST_TOOLCHAINS)})"
        )
    return _HOST


_PACKAGE_DIR = Path(__file__).resolve().parent.parent
_SNAPSHOT = "https://snapshot.debian.org"
_READY_MARKER = ".kober-toolchain.json"

@dataclass(frozen=True)
class Package:
    name: str
    version: str
    sha256: str
    url: str

    @property
    def filename(self) -> str:
        return self.url.rsplit("/", 1)[1]


def toolchain_source_dir() -> Path:
    """The committed ``toolchain/`` directory (repo checkout or installed wheel)."""
    for candidate in (_PACKAGE_DIR.parent / "toolchain", _PACKAGE_DIR / "_toolchain"):
        if (candidate / "packages.lock").is_file():
            return candidate
    raise ToolchainError("cannot find toolchain/packages.lock next to the kober package")


def headers_dir() -> Path:
    return toolchain_source_dir() / "include"


@lru_cache(maxsize=1)
def pinned_headers() -> tuple[tuple[str, bytes], ...]:
    """(relative path, bytes) of every pinned header, read once per process.

    The manifest hash and the sandbox both use these bytes, so the headers a
    compile sees are the headers ``checker_version`` names. The sandbox never
    mounts the checkout's files: their mtimes are whenever this machine wrote
    them, and ``__TIMESTAMP__`` reads the mtime of the file it expands in.
    """
    include = headers_dir()
    return tuple(
        (path.relative_to(include).as_posix(), path.read_bytes())
        for path in sorted(include.rglob("*"))
        if path.is_file()
    )


def load_packages(host: str = HOST_ARCH) -> list[Package]:
    """The pinned packages for one host architecture, in lock order."""
    packages = []
    for line in (toolchain_source_dir() / "packages.lock").read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        arch, name, version, sha256, url = line.split("\t")
        if arch == host:
            packages.append(Package(name, version, sha256, url))
    return packages


def manifest_hash() -> str:
    """Hash of everything that defines a compile on this host: package pins, headers, flags.

    Only this host's package rows are hashed, so pinning another host's set
    never changes this host's ``checker_version``.
    """
    h = hashlib.sha256()
    h.update(TOOLCHAIN_ID.encode() + b"\0")
    for p in load_packages():
        h.update("\t".join((p.name, p.version, p.sha256, p.url)).encode() + b"\n")
    for name, data in pinned_headers():
        h.update(name.encode() + b"\0")
        h.update(hashlib.sha256(data).digest())
    h.update(json.dumps({"fixed": FIXED_FLAGS, "tiers": OPT_TIERS}, sort_keys=True).encode())
    return h.hexdigest()


def default_dir() -> Path:
    override = os.environ.get("KOBER_TOOLCHAIN")
    if override:
        return Path(override)
    cache = Path(os.environ.get("XDG_CACHE_HOME", Path.home() / ".cache"))
    return cache / "kober" / "toolchain" / TOOLCHAIN_ID


def root_dir(base: Path | None = None) -> Path:
    """Return the verified toolchain root, fetching it on first use.

    The sha256 of cc1, the driver and ``as`` is checked again the first time
    this process uses a root, so a corrupted or edited root is refused even
    though it carries the ready marker. Set ``KOBER_NO_FETCH=1`` to fail
    instead of downloading.
    """
    base = base or default_dir()
    root = base / "root"
    if not (root / _READY_MARKER).is_file():
        if os.environ.get("KOBER_NO_FETCH") == "1":
            raise ToolchainError(f"toolchain not found at {root}; run `kober toolchain fetch`")
        root = fetch(base)
    _verify_once(root.resolve())
    return root


@lru_cache(maxsize=None)
def _verify_once(root: Path) -> None:
    _check_binaries(root)


def _check_binaries(root: Path) -> None:
    for rel, pinned in host_toolchain().binaries.items():
        path = root / rel
        if not path.is_file():
            raise ToolchainError(f"toolchain root {root} is missing {rel}")
        got = _sha256_file(path)
        if got != pinned:
            raise ToolchainError(f"{path}: sha256 {got} does not match pinned {pinned}")


def _sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def _download(url: str, dest: Path) -> None:
    request = urllib.request.Request(url, headers={"User-Agent": "kober-toolchain-fetch"})
    with urllib.request.urlopen(request, timeout=120) as response, dest.open("wb") as out:
        shutil.copyfileobj(response, out)


def _snapshot_url(pkg: Package) -> str:
    """Find the same .deb on snapshot.debian.org (by its sha1 there)."""
    api = f"{_SNAPSHOT}/mr/binary/{urllib.parse.quote(pkg.name)}/{urllib.parse.quote(pkg.version)}/binfiles"
    with urllib.request.urlopen(api, timeout=60) as response:
        data = json.load(response)
    for entry in data["result"]:
        if entry["architecture"] == HOST_ARCH:
            return f"{_SNAPSHOT}/file/{entry['hash']}"
    raise ToolchainError(f"{pkg.name} {pkg.version}: no {HOST_ARCH} file on snapshot.debian.org")


def _fetch_deb(pkg: Package, cache: Path, log) -> Path:
    path = cache / pkg.filename
    if path.is_file() and _sha256_file(path) == pkg.sha256:
        return path
    errors = []
    for source in ("primary", "snapshot"):
        try:
            url = pkg.url if source == "primary" else _snapshot_url(pkg)
            log(f"  fetching {pkg.name} {pkg.version} from {url}")
            tmp = path.with_suffix(".part")
            _download(url, tmp)
            got = _sha256_file(tmp)
            if got != pkg.sha256:
                tmp.unlink()
                raise ToolchainError(f"sha256 mismatch: got {got}, pinned {pkg.sha256}")
            tmp.rename(path)
            return path
        except Exception as exc:  # try the next source, report all at the end
            errors.append(f"{source}: {exc}")
    raise ToolchainError(f"could not fetch {pkg.name} {pkg.version}: " + "; ".join(errors))


def _deb_data_tar(deb: Path) -> tuple[str, bytes]:
    """Return (member name, bytes) of the data.tar.* member of a .deb (an ar archive)."""
    blob = deb.read_bytes()
    if not blob.startswith(b"!<arch>\n"):
        raise ToolchainError(f"{deb.name}: not an ar archive")
    pos = 8
    while pos + 60 <= len(blob):
        header = blob[pos : pos + 60]
        name = header[:16].decode().strip().rstrip("/")
        size = int(header[48:58].decode().strip())
        body = blob[pos + 60 : pos + 60 + size]
        if name.startswith("data.tar"):
            return name, body
        pos += 60 + size + (size & 1)
    raise ToolchainError(f"{deb.name}: no data.tar member")


def _extract_deb(deb: Path, dest: Path) -> None:
    name, data = _deb_data_tar(deb)
    modes = {"data.tar.xz": "r:xz", "data.tar.gz": "r:gz", "data.tar": "r:"}
    if name not in modes:
        raise ToolchainError(f"{deb.name}: unsupported member {name}")
    with tarfile.open(fileobj=io.BytesIO(data), mode=modes[name]) as tar:
        if sys.version_info >= (3, 12):
            tar.extractall(dest, filter="tar")
        else:
            tar.extractall(dest)


def fetch(base: Path | None = None, log=None) -> Path:
    """Download, verify and unpack the pinned toolchain. Returns the root dir."""
    log = log or (lambda msg: print(msg, file=sys.stderr))
    host = host_toolchain()
    base = base or default_dir()
    cache = base / "debs"
    cache.mkdir(parents=True, exist_ok=True)
    packages = load_packages()
    debs = [_fetch_deb(pkg, cache, log) for pkg in packages]

    staging = Path(tempfile.mkdtemp(prefix="root.", dir=base))
    try:
        for deb in debs:
            _extract_deb(deb, staging)
        for link, target in host.links:
            (staging / link).symlink_to(target)
        _check_binaries(staging)
        marker = {
            "toolchain_id": host.toolchain_id,
            "host": host.host,
            "packages": {p.name: p.version for p in packages},
            "binaries": host.binaries,
        }
        (staging / _READY_MARKER).write_text(json.dumps(marker, indent=2, sort_keys=True) + "\n")
        root = base / "root"
        if root.exists():
            shutil.rmtree(root)
        staging.rename(root)
    except BaseException:
        shutil.rmtree(staging, ignore_errors=True)
        raise
    log(f"toolchain {TOOLCHAIN_ID} ready at {root}")
    return root
