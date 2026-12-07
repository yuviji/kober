#!/usr/bin/env bash
# Start the three dev miners and the validator against the localnet, detached
# and supervised (each restarts 5 s after it exits).
#   miner1 echo_oracle: DEV ORACLE, reads the public dev seed (perfect answers, decompiles nothing)
#   miner2 llm_stub:    reads the dev seed too, then changes one constant (near misses)
#   miner3 null:        answers with text that is not C
# Logs: $KOBER_LOCALNET_HOME/logs/{validator,miner1,miner2,miner3}.log
# Verdicts and weights: $KOBER_LOCALNET_HOME/validator/{verdicts,weights}.jsonl
# Stop with: scripts/localnet/stop.sh neurons
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

: "${KOBER_MINER_BASE_PORT:=8101}"
netuid="$(cat "$KOBER_LOCALNET_HOME/netuid")"
PY="$KOBER_REPO_ROOT/subnet/.venv/bin/python"
ip="$(hostname -I | awk '{print $1}')"
cd "$KOBER_REPO_ROOT/subnet"

strategies=(echo_oracle llm_stub null)
for i in 1 2 3; do
  name="miner$i"
  port=$((KOBER_MINER_BASE_PORT + i - 1))
  if kober_pid_alive "$name"; then
    echo "$name already running"
    continue
  fi
  if kober_port_busy "$port"; then
    echo "port $port busy; set KOBER_MINER_BASE_PORT" >&2
    exit 1
  fi
  kober_supervise "$name" "$PY" -m kober_subnet.miner \
    --strategy "${strategies[$((i - 1))]}" --wallet "kober-local-miner$i" \
    --netuid "$netuid" --network "$KOBER_LOCALNET_ENDPOINT" --ip "$ip" --port "$port"
  echo "$name (${strategies[$((i - 1))]}) pid $(cat "$KOBER_LOCALNET_PIDS/$name.pid") on $ip:$port"
done

if kober_pid_alive validator; then
  echo "validator already running"
else
  kober_supervise validator "$PY" -m kober_subnet.validator \
    --wallet kober-local-validator --netuid "$netuid" --network "$KOBER_LOCALNET_ENDPOINT" \
    --task-source dev --checker dev --state-dir "$KOBER_LOCALNET_HOME/validator"
  echo "validator pid $(cat "$KOBER_LOCALNET_PIDS/validator.pid")"
fi
