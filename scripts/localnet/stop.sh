#!/usr/bin/env bash
# Stop everything the Kober localnet scripts started (neurons first, then the node).
#   scripts/localnet/stop.sh           stop all
#   scripts/localnet/stop.sh neurons   stop validator and miners, leave the chain up
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

stop_one() {
  local name="$1" f="$KOBER_LOCALNET_PIDS/$1.pid" pid
  [ -f "$f" ] || return 0
  pid="$(cat "$f")"
  if kill -0 "$pid" 2>/dev/null; then
    # Each process was started with setsid, so its pid is also its process
    # group: signal the group to take a supervisor loop and its child together.
    kill -TERM -- "-$pid" 2>/dev/null || kill -TERM "$pid"
    for _ in $(seq 1 30); do
      kill -0 "$pid" 2>/dev/null || break
      sleep 1
    done
    # KILL whatever is left in the group, even once the leader is gone: a child
    # stuck between fork and exec has its signals blocked and ignores TERM.
    kill -KILL -- "-$pid" 2>/dev/null || true
    echo "stopped $name (pid $pid)"
  fi
  rm -f "$f"
}

for f in "$KOBER_LOCALNET_PIDS"/*.pid; do
  [ -e "$f" ] || continue
  name="$(basename "$f" .pid)"
  [ "$name" = node ] || stop_one "$name"
done
[ "${1:-}" = neurons ] || stop_one node
