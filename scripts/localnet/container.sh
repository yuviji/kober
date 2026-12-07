#!/usr/bin/env bash
# The localnet on macOS (Apple Silicon): one long-lived linux/amd64 container
# under Rosetta that runs the node, the validator and the miners. It uses the
# same image as scripts/dev/linux.sh (scripts/dev/Dockerfile, tag kober-dev).
#
#   scripts/localnet/container.sh up            build the image if missing, start the container, sync the venv
#   scripts/localnet/container.sh exec CMD...   run CMD in the container from the repo root
#   scripts/localnet/container.sh down          stop and remove the container (the volumes stay)
#
# e.g. container.sh up && container.sh exec scripts/localnet/start.sh &&
#      container.sh exec scripts/localnet/bootstrap.sh && container.sh exec scripts/localnet/run-neurons.sh
#
# Chain state, logs and pids live in the volume kober-localnet-state, the
# throwaway wallets in kober-localnet-wallets, the venv in kober-localnet-venv,
# so a new container resumes the same chain. RPC is published on the host's
# 127.0.0.1:9944 only. --init reaps the exited children of the detached neurons
# (sleep as PID 1 would leave them as zombies, and stop.sh would wait on them).
set -euo pipefail
NAME="${KOBER_CONTAINER:-kober-localnet}"
IMAGE="${KOBER_IMAGE:-kober-dev:latest}"
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO="$(cd "$HERE/../.." && pwd)"
PORT="${KOBER_LOCALNET_PORT:-9944}"

case "${1:-}" in
  up)
    if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
      docker build --platform linux/amd64 --build-arg UID="$(id -u)" -t "$IMAGE" "$REPO/scripts/dev"
    fi
    if [ -z "$(docker ps -q -f "name=^${NAME}$")" ]; then
      docker rm "$NAME" >/dev/null 2>&1 || true
      docker run -d --init --name "$NAME" \
        --security-opt seccomp=unconfined --security-opt apparmor=unconfined \
        -p "127.0.0.1:$PORT:$PORT" \
        -v "$REPO:$REPO" \
        -v kober-uv-cache:/home/dev/.cache \
        -v kober-localnet-venv:/home/dev/venv \
        -v kober-localnet-state:/home/dev/.kober-localnet \
        -v kober-localnet-wallets:/home/dev/.bittensor \
        -e HOME=/home/dev -e UV_PROJECT_ENVIRONMENT=/home/dev/venv \
        -e KOBER_LOCALNET_PORT="$PORT" -e KOBER_LOCALNET_RPC_EXTERNAL=1 \
        -w "$REPO" "$IMAGE" sleep infinity >/dev/null
      docker exec -u root "$NAME" chown dev:dev /home/dev/.cache /home/dev/venv /home/dev/.kober-localnet /home/dev/.bittensor
    fi
    docker exec "$NAME" bash -lc "cd subnet && uv sync --quiet"
    echo "container $NAME up; RPC on 127.0.0.1:$PORT once start.sh runs"
    ;;
  exec)
    shift
    docker exec -i "$NAME" bash -lc "cd '$REPO' && $*"
    ;;
  down)
    docker rm -f "$NAME" >/dev/null && echo "removed $NAME (volumes kept: kober-localnet-state, kober-localnet-wallets, kober-localnet-venv)"
    ;;
  *)
    sed -n 2,17p "$0" >&2
    exit 2
    ;;
esac
