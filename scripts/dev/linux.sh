#!/bin/bash
# Run a command in the Linux dev container, built for this machine's own
# architecture (amd64 or arm64; never emulated).
#   scripts/dev/linux.sh 'uv sync && ./toolchain/fetch.sh && uv run pytest -q'
# The repository is mounted at its real path, so git worktree pointers resolve.
# The Linux virtualenv lives in a named volume per checkout and architecture,
# so it never clobbers a host .venv.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
top=$(git -C "$here" rev-parse --show-toplevel)
common=$(dirname "$(git -C "$here" rev-parse --path-format=absolute --git-common-dir)")
arch=$(docker version --format '{{.Server.Arch}}')
# Tagged by the Dockerfile's content, so an edited Dockerfile gets a fresh image.
image=kober-dev:$arch-$(git hash-object "$here/Dockerfile" | cut -c1-12)
if ! docker image inspect "$image" >/dev/null 2>&1; then
  docker build --load -q --build-arg UID="$(id -u)" -t "$image" "$here" >/dev/null
fi
key=$(basename "$top")
tty=()
[ -t 0 ] && tty=(-t)
exec docker run --rm -i ${tty[@]+"${tty[@]}"} \
  --security-opt seccomp=unconfined --security-opt apparmor=unconfined \
  -v "$common:$common" \
  -v kober-uv-cache:/home/dev/.cache \
  -v "kober-venv-$arch-$key:/home/dev/venv" \
  -w "$top" "$image" bash -lc "${*:-bash}"
