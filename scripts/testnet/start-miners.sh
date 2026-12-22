#!/usr/bin/env bash
# Start the three Kober testnet miners (NetUID 691) on this host, each in its own tmux session.
# They publish loopback axons (127.0.0.2): only a validator on this same host started with
# --colocated-miner HOTKEY can reach them.
# KOBER_FLOOR_STRATEGY / KOBER_FLOOR_ARGS: strategy and extra args for UID 4 (default: the public floor miner,
#   no paid API). Example, the xAI agent miner under a hard USD cap:
#   KOBER_FLOOR_STRATEGY=agent KOBER_FLOOR_ARGS="--model grok-4.7 --max-usd 9.5" scripts/testnet/start-miners.sh
#   The Claude Code CLI miner (subscription login, no API key, $0.00):
#   KOBER_FLOOR_STRATEGY=claude KOBER_FLOOR_ENV="KOBER_SOLVE_CONCURRENCY=6 KOBER_AGENT_PARALLEL=4 KOBER_AGENT_MAX_SECONDS=480" \
#     scripts/testnet/start-miners.sh
# Paid API keys are removed from the environment of every miner except the metered `agent` and `llm` strategies.
# KOBER_FLOOR_ENV: extra environment for UID 4 (e.g. "KOBER_AGENT_PARALLEL=4 KOBER_AGENT_ROUNDS=12"); the key
#   XAI_API_KEY is inherited from the tmux server's environment and never written here.
# KOBER_MINER_ARGS: extra args for every miner (e.g. --active-tempos 400 after the validators sat idle).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
LOGS="$ROOT/logs/testnet-run"; mkdir -p "$LOGS"
start() {  # name strategy hotkey port [extra args] [extra env]
  tmux has-session -t "kober-miner-$1" 2>/dev/null && { echo "kober-miner-$1 already running"; return; }
  local keys="env -u XAI_API_KEY -u ANTHROPIC_API_KEY -u ANTHROPIC_AUTH_TOKEN -u OPENAI_API_KEY -u KOBER_LLM_API_KEY"
  case "$2" in agent|llm) keys="env" ;; esac
  tmux new-session -d -s "kober-miner-$1" \
    "cd '$ROOT/subnet' && $keys KOBER_FLOOR_PARALLEL=2 ${6:-} nice -n 10 uv run python -m kober_subnet.miner --strategy $2 \
      --wallet kober-test --hotkey $3 --netuid 691 --network test --ip 127.0.0.2 --port $4 ${5:-} ${KOBER_MINER_ARGS:-} >> '$LOGS/miner-$1.log' 2>&1"
  echo "started kober-miner-$1 ($2, $3, 127.0.0.2:$4)"
}
start floor "${KOBER_FLOOR_STRATEGY:-floor}" miner-floor 8091 "${KOBER_FLOOR_ARGS:-}" "${KOBER_FLOOR_ENV:-}"
start base baseline miner-base 8092
start null null miner-null 8093
