"""Fetch the prebuilt node-subtensor binaries from the official localnet image.

No Docker needed: talks to the ghcr.io registry API directly, fetches the
linux/amd64 or linux/arm64 image manifest BY DIGEST (never by a mutable tag), checks that the
manifest bytes hash to that digest and every layer to its manifest digest,
and extracts only the files we need (the fast and non-fast node binaries,
their runtime wasm, the upstream localnet.sh for reference).

Usage: python -I fetch_node.py <label> <sha256:manifest-digest> <dest_root>
<label> only names the install directory (e.g. the tag the digest came from).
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


def fetch(label: str, digest: str, dest_root: Path) -> Path:
    algo, _, hexdigest = digest.partition(":")
    if algo != "sha256" or len(hexdigest) != 64:
        raise SystemExit(f"expected a sha256:<64 hex> manifest digest, got {digest!r}")
    install = dest_root / f"{label}-{hexdigest[:12]}"
    marker = install / "MANIFEST_DIGEST"
    if marker.exists() and marker.read_text().strip().endswith(f"@{digest}"):
        return install

    token = _token()
    raw = _get(f"{REGISTRY}/v2/{REPO}/manifests/{digest}", token, INDEX_TYPES)
    actual = "sha256:" + hashlib.sha256(raw).hexdigest()
    if actual != digest:
        raise SystemExit(f"manifest digest mismatch: asked for {digest}, registry served {actual}")
    manifest = json.loads(raw)
    if "layers" not in manifest:
        raise SystemExit(f"{digest} is an index, not an image manifest; pin a platform's (linux/amd64, linux/arm64) manifest digest")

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
            raise SystemExit(f"image {digest} did not contain {node}")
    marker.write_text(f"{REPO}:{label}@{digest}\n")
    return install


if __name__ == "__main__":
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    print(fetch(sys.argv[1], sys.argv[2], Path(sys.argv[3]).expanduser()))
