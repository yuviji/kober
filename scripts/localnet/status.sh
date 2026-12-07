#!/usr/bin/env bash
# Show what the Kober localnet scripts are running and the chain head.
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

echo "home:     $KOBER_LOCALNET_HOME"
echo "endpoint: $KOBER_LOCALNET_ENDPOINT"
for f in "$KOBER_LOCALNET_PIDS"/*.pid; do
  [ -e "$f" ] || { echo "nothing started"; break; }
  name="$(basename "$f" .pid)"
  pid="$(cat "$f")"
  if kill -0 "$pid" 2>/dev/null; then
    # RSS of the whole process group: a supervisor loop plus its neuron.
    rss_mb=$(( $(ps -o rss= -g "$pid" | awk '{s += $1} END {print s + 0}') / 1024 ))
    printf '  %-12s pid %-8s running  rss %s MB\n' "$name" "$pid" "$rss_mb"
  else
    printf '  %-12s pid %-8s DEAD (stale pid file)\n' "$name" "$pid"
  fi
done

rpc() {
  curl -fsS -H 'Content-Type: application/json' \
    -d "{\"id\":1,\"jsonrpc\":\"2.0\",\"method\":\"$1\",\"params\":[]}" \
    "http://127.0.0.1:$KOBER_LOCALNET_PORT"
}
if head="$(rpc chain_getHeader 2>/dev/null)"; then
  best=$(python3 -c 'import json,sys;print(int(json.load(sys.stdin)["result"]["number"],16))' <<<"$head")
  fin_hash=$(rpc chain_getFinalizedHead | python3 -c 'import json,sys;print(json.load(sys.stdin)["result"])')
  fin=$(curl -fsS -H 'Content-Type: application/json' \
    -d "{\"id\":1,\"jsonrpc\":\"2.0\",\"method\":\"chain_getHeader\",\"params\":[\"$fin_hash\"]}" \
    "http://127.0.0.1:$KOBER_LOCALNET_PORT" | python3 -c 'import json,sys;print(int(json.load(sys.stdin)["result"]["number"],16))')
  echo "chain:    best #$best, finalized #$fin"
else
  echo "chain:    no RPC answer on port $KOBER_LOCALNET_PORT"
fi
