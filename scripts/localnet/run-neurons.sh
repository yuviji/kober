#!/usr/bin/env bash
# Start the four dev miners and the validator against the localnet, detached
# and supervised (each restarts 5 s after it exits).
#   miner1 echo_oracle: DEV ORACLE, reads the public dev seed (perfect answers, decompiles nothing)
#   miner2 llm_stub:    reads the dev seed too, then changes one constant (near misses)
#   miner3 null:        answers with text that is not C
#   miner4 echo_oracle, slow: releases the 1st task of each batch at the deadline block
#                       + KOBER_SLOW_OFFSETS[0] (-100: on time) and the 2nd at + [1] (10: late,
#                       inside the validator's 25-block late grace, so it is logged as late)
# Logs: $KOBER_LOCALNET_HOME/logs/{validator,miner1,...,miner4}.log
# Verdicts and weights: $KOBER_LOCALNET_HOME/validator/{verdicts,weights}.jsonl
# Stop with: scripts/localnet/stop.sh neurons
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

: "${KOBER_MINER_BASE_PORT:=8101}"
: "${KOBER_SLOW_OFFSETS:=-100,10}"
# Blocks the validator may start a round after its epoch began. 250 ms blocks
# under emulation need more than the testnet default of 50 (10 min at 12 s).
: "${KOBER_MAX_ISSUE_LAG:=120}"
netuid="$(cat "$KOBER_LOCALNET_HOME/netuid")"
PY="$KOBER_PY"
ip="$(hostname -I | awk '{print $1}')"
cd "$KOBER_REPO_ROOT/subnet"

strategies=(echo_oracle llm_stub null echo_oracle)
offsets=("" "" "" "$KOBER_SLOW_OFFSETS")
for i in 1 2 3 4; do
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
    --netuid "$netuid" --network "$KOBER_LOCALNET_ENDPOINT" --ip "$ip" --port "$port" \
    --answer-offsets="${offsets[$((i - 1))]}"
  echo "$name (${strategies[$((i - 1))]}${offsets[$((i - 1))]:+, answers at deadline ${offsets[$((i - 1))]}}) pid $(cat "$KOBER_LOCALNET_PIDS/$name.pid") on $ip:$port"
done

if kober_pid_alive validator; then
  echo "validator already running"
else
  kober_supervise validator "$PY" -m kober_subnet.validator \
    --wallet kober-local-validator --netuid "$netuid" --network "$KOBER_LOCALNET_ENDPOINT" \
    --task-source dev --checker dev --state-dir "$KOBER_LOCALNET_HOME/validator" \
    --max-issue-lag "$KOBER_MAX_ISSUE_LAG" --allow-private-axons
  echo "validator pid $(cat "$KOBER_LOCALNET_PIDS/validator.pid")"
fi
