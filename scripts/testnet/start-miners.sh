#!/usr/bin/env bash
# Start the three Kober testnet miners (NetUID 691) on this host, each in its own tmux session.
# They publish loopback axons (127.0.0.2): only a validator on this same host started with
# --colocated-miner HOTKEY can reach them. No paid API is called by any strategy.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
LOGS="$ROOT/logs/testnet-run"; mkdir -p "$LOGS"
start() {  # name strategy hotkey port
  tmux has-session -t "kober-miner-$1" 2>/dev/null && { echo "kober-miner-$1 already running"; return; }
  tmux new-session -d -s "kober-miner-$1" \
    "cd '$ROOT/subnet' && KOBER_FLOOR_PARALLEL=2 nice -n 10 uv run python -m kober_subnet.miner --strategy $2 \
      --wallet kober-test --hotkey $3 --netuid 691 --network test --ip 127.0.0.2 --port $4 >> '$LOGS/miner-$1.log' 2>&1"
  echo "started kober-miner-$1 ($2, $3, 127.0.0.2:$4)"
}
start floor floor miner-floor 8091
start base baseline miner-base 8092
start null null miner-null 8093
