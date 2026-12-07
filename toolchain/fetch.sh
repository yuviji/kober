#!/usr/bin/env bash
# Reproduce the pinned Season 1 toolchain: download every .deb in packages.lock,
# check its sha256, unpack into ${KOBER_TOOLCHAIN:-~/.cache/kober/toolchain/gcc-13.3.0-16-x86_64-linux-gnu}
# and check the sha256 of cc1, the gcc driver and as.
set -euo pipefail
cd "$(dirname "$0")/.."
exec uv run kober toolchain fetch
