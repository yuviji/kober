#!/usr/bin/env bash
# Start a single-node Kober localnet (subtensor dev chain, 0.25 s blocks).
#
#   scripts/localnet/start.sh            resume existing chain state
#   scripts/localnet/start.sh --purge    wipe chain state first (fresh genesis)
#
# The node runs in its own session (setsid nohup), so it outlives the shell
# that started it. Logs: $KOBER_LOCALNET_HOME/logs/node.log. Stop with stop.sh.
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

PURGE=0
for arg in "$@"; do
  case "$arg" in
    --purge) PURGE=1 ;;
    *) echo "unknown argument: $arg" >&2; exit 2 ;;
  esac
done

if kober_pid_alive node; then
  echo "localnet already running (pid $(cat "$KOBER_LOCALNET_PIDS/node.pid")) at $KOBER_LOCALNET_ENDPOINT"
  exit 0
fi

for port in "$KOBER_LOCALNET_PORT" "$KOBER_LOCALNET_P2P"; do
  if kober_port_busy "$port"; then
    echo "port $port is already in use by another process:" >&2
    echo "pick free ports, e.g. KOBER_LOCALNET_PORT=9955 KOBER_LOCALNET_P2P=30355 $0" >&2
    exit 1
  fi
done

install_dir="$(python3 -I "$KOBER_LOCALNET_SCRIPTS/fetch_node.py" "$KOBER_LOCALNET_TAG" "$KOBER_LOCALNET_DIGEST" "$KOBER_LOCALNET_HOME/node")"
NODE="$install_dir/target/$KOBER_LOCALNET_FLAVOUR/release/node-subtensor"
echo "node binary: $NODE ($(cat "$install_dir/MANIFEST_DIGEST"))"

if [ "$PURGE" -eq 1 ]; then
  echo "purging chain state in $KOBER_LOCALNET_DATA"
  "$NODE" purge-chain -y --base-path "$KOBER_LOCALNET_DATA" --chain dev >/dev/null 2>&1 || true
  rm -rf "$KOBER_LOCALNET_DATA"
fi
mkdir -p "$KOBER_LOCALNET_DATA"
"$NODE" key generate-node-key --chain dev --base-path "$KOBER_LOCALNET_DATA" >/dev/null 2>&1 || true

# One node on the dev chain spec (single //One authority, Alice pre-funded and
# sudo), sealing a block every KOBER_LOCALNET_SEAL_MS with instant finality.
# Manual-seal mode is deliberate: in single-authority Aura mode the MEV-shield
# keystore rotates on every own block and drifts ahead of the on-chain key, so
# shielded extrinsics (burned_register and stake AMM fills require the shield)
# are never decrypted. The node's manual-seal path uses a fixed dev keystore.
# Caches are capped (defaults are 1 GiB each) to keep the node near 1 GB RSS.
# KOBER_LOCALNET_RPC_EXTERNAL=1 listens on all interfaces: only for a container
# whose port is published to the host's 127.0.0.1, never on a reachable host.
extra=()
[ "${KOBER_LOCALNET_RPC_EXTERNAL:-0}" = 1 ] && extra+=(--rpc-external)
kober_spawn node "$NODE" \
  --chain dev \
  --base-path "$KOBER_LOCALNET_DATA" \
  --one \
  --validator \
  --sealing "$KOBER_LOCALNET_SEAL_MS" \
  --port "$KOBER_LOCALNET_P2P" \
  --rpc-port "$KOBER_LOCALNET_PORT" \
  --rpc-cors=all \
  --rpc-methods=unsafe \
  --no-mdns \
  --no-prometheus \
  --no-telemetry \
  --db-cache 128 \
  --trie-cache-size 67108864 \
  "${extra[@]}"
log="$KOBER_LOCALNET_LOGS/node.log"
echo "$KOBER_LOCALNET_ENDPOINT" >"$KOBER_LOCALNET_HOME/endpoint"

for _ in $(seq 1 60); do
  if curl -fsS -H 'Content-Type: application/json' \
      -d '{"id":1,"jsonrpc":"2.0","method":"chain_getHeader","params":[]}' \
      "http://127.0.0.1:$KOBER_LOCALNET_PORT" >/dev/null 2>&1; then
    echo "localnet up: pid $(cat "$KOBER_LOCALNET_PIDS/node.pid"), $KOBER_LOCALNET_ENDPOINT, log $log"
    exit 0
  fi
  if ! kober_pid_alive node; then
    echo "node exited during startup; last log lines:" >&2
    tail -n 30 "$log" >&2
    exit 1
  fi
  sleep 1
done
echo "node did not answer RPC within 60 s; see $log" >&2
exit 1
