#!/usr/bin/env bash
# Refill: generate pool-v2b / pool-v3b (slots 6-11 of each validator's own private seed, so no task repeats an
# earlier pool), then restart each validator on its new pool with a fresh state dir as soon as the pool is ready.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"; LOGS="$ROOT/logs/testnet-run"; S="$HOME/kober-secrets"
v="$1"   # v2 or v3
cd "$ROOT"
nice -n 10 uv run python -m kober.taskgen.measure --seed-file "$S/seed-$v.bin" --first-hotkey 6 --hotkeys 6 \
  --workers 2 --emit "$S/pool-${v}b" > "$LOGS/poolgen-${v}b.log" 2>&1
chmod -R go-rwx "$S"
tmux kill-session -t "kober-validator-$v" 2>/dev/null || true
KOBER_POOL_TAG=b KOBER_ONLY="$v" "$ROOT/scripts/testnet/start-validators.sh" >> "$LOGS/refill-$v.log" 2>&1
echo "$(date) $v switched to pool-${v}b" >> "$LOGS/refill-$v.log"
