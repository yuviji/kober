#!/usr/bin/env bash
# Start the two Kober testnet validators (NetUID 691) on this host, each in its own tmux session, each with
# its own private pool (generated from its own seed, kept outside the repo) and its own state directory.
# The miners run on this same host with loopback axons, so each validator names them with --colocated-miner.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
LOGS="$ROOT/logs/testnet-run"; mkdir -p "$LOGS"
SECRETS="${KOBER_SECRETS:-$HOME/kober-secrets}"
TAG="${KOBER_POOL_TAG:-}"   # e.g. "b": use pool-v2b / state-v2b (a refilled pool needs its own state dir)
MINERS=(5GnDgboHCpLc9MYYQhS6L7Myj38q3G1cW6b94h2Tjby85UBy 5DvrSoEUFHdnC74TCeW9vgdm441sqpumx1SX8V6apvghvGej
        5CvkexWT9M3krs7zBMB9xFexi9QSY22GascqnHBeBR6Qaph7)   # miner-floor, miner-base, miner-null
COLO=(); for h in "${MINERS[@]}"; do COLO+=(--colocated-miner "$h"); done
start() {  # tag hotkey
  tmux has-session -t "kober-validator-$1" 2>/dev/null && { echo "kober-validator-$1 already running"; return; }
  test -f "$SECRETS/pool-$1$TAG/index.json" || { echo "no pool at $SECRETS/pool-$1$TAG"; exit 1; }
  tmux new-session -d -s "kober-validator-$1" \
    "cd '$ROOT/subnet' && nice -n 10 uv run python -m kober_subnet.validator --wallet kober-test --hotkey $2 \
      --netuid 691 --network test --task-source pool --pool-dir '$SECRETS/pool-$1$TAG' --checker kober --workers 3 \
      --state-dir '$SECRETS/state-$1$TAG' ${COLO[*]} >> '$LOGS/validator-$1.log' 2>&1"
  echo "started kober-validator-$1 ($2)"
}
for v in ${KOBER_ONLY:-v2 v3}; do start "$v" "validator${v#v}"; done
