"""Fetch the prebuilt node-subtensor binaries from the official localnet image.

No Docker needed: talks to the ghcr.io registry API directly, verifies each
layer's sha256 against the manifest, and extracts only the files we need
(the fast and non-fast node binaries, their runtime wasm, the upstream
localnet.sh for reference).

Usage: python -I fetch_node.py <tag> <dest_root>
Prints the install directory on success.
"""

from __future__ import annotations

import hashlib
import io
import json
import sys
import tarfile
import urllib.request
from pathlib import Path, PurePosixPath

REGISTRY = "https://ghcr.io"
REPO = "raofoundation/subtensor-localnet"
WANTED_PREFIXES = ("target/", "scripts/localnet.sh")
INDEX_TYPES = ", ".join(
    [
        "application/vnd.oci.image.index.v1+json",
        "application/vnd.docker.distribution.manifest.list.v2+json",
        "application/vnd.oci.image.manifest.v1+json",
        "application/vnd.docker.distribution.manifest.v2+json",
    ]
)


def _get(url: str, token: str, accept: str | None = None) -> bytes:
    req = urllib.request.Request(url, headers={"Authorization": f"Bearer {token}"})
    if accept:
        req.add_header("Accept", accept)
    with urllib.request.urlopen(req, timeout=120) as resp:
        return resp.read()


def _token() -> str:
    url = f"{REGISTRY}/token?scope=repository:{REPO}:pull"
    with urllib.request.urlopen(url, timeout=30) as resp:
        return json.load(resp)["token"]


def _safe_member(name: str) -> PurePosixPath | None:
    path = PurePosixPath(name.removeprefix("./"))
    if path.is_absolute() or ".." in path.parts:
        return None
    if not any(str(path).startswith(p) for p in WANTED_PREFIXES):
        return None
    return path


def fetch(tag: str, dest_root: Path) -> Path:
    token = _token()
    index = json.loads(_get(f"{REGISTRY}/v2/{REPO}/manifests/{tag}", token, INDEX_TYPES))
    if "manifests" in index:
        amd64 = [
            m
            for m in index["manifests"]
            if m.get("platform", {}).get("architecture") == "amd64"
            and m.get("platform", {}).get("os") == "linux"
        ]
        if not amd64:
            raise SystemExit(f"no linux/amd64 manifest under tag {tag}")
        digest = amd64[0]["digest"]
        manifest = json.loads(
            _get(f"{REGISTRY}/v2/{REPO}/manifests/{digest}", token, INDEX_TYPES)
        )
    else:
        digest = "sha256:" + hashlib.sha256(json.dumps(index).encode()).hexdigest()
        manifest = index

    install = dest_root / f"{tag}-{digest.split(':', 1)[1][:12]}"
    marker = install / "MANIFEST_DIGEST"
    if marker.exists():
        return install
    install.mkdir(parents=True, exist_ok=True)

    for layer in manifest["layers"]:
        blob = _get(f"{REGISTRY}/v2/{REPO}/blobs/{layer['digest']}", token)
        actual = "sha256:" + hashlib.sha256(blob).hexdigest()
        if actual != layer["digest"]:
            raise SystemExit(f"layer digest mismatch: {layer['digest']} != {actual}")
        with tarfile.open(fileobj=io.BytesIO(blob), mode="r:*") as tar:
            for member in tar.getmembers():
                rel = _safe_member(member.name)
                if rel is None or not (member.isfile() or member.isdir()):
                    continue
                out = install / rel
                if member.isdir():
                    out.mkdir(parents=True, exist_ok=True)
                    continue
                out.parent.mkdir(parents=True, exist_ok=True)
                src = tar.extractfile(member)
                assert src is not None
                out.write_bytes(src.read())
                out.chmod(0o755 if member.mode & 0o111 else 0o644)

    for flavour in ("fast-runtime", "non-fast-runtime"):
        node = install / "target" / flavour / "release" / "node-subtensor"
        if not node.is_file():
            raise SystemExit(f"image {tag} did not contain {node}")
    marker.write_text(f"{REPO}:{tag}@{digest}\n")
    return install


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    print(fetch(sys.argv[1], Path(sys.argv[2]).expanduser()))
