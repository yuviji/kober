#!/bin/bash
# Run a command in the Linux x86-64 dev container.
#   scripts/dev/linux.sh 'uv sync && ./toolchain/fetch.sh && uv run pytest -q'
# The repository is mounted at its real path, so git worktree pointers resolve.
# The Linux virtualenv lives in a named volume per checkout, so it never
# clobbers a host .venv.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
top=$(git -C "$here" rev-parse --show-toplevel)
common=$(dirname "$(git -C "$here" rev-parse --path-format=absolute --git-common-dir)")
image=kober-dev:latest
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
  -v "kober-venv-$key:/home/dev/venv" \
  -w "$top" "$image" bash -lc "${*:-bash}"
