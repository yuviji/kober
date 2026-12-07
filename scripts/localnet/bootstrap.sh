#!/usr/bin/env bash
# Idempotently set up the Kober subnet on the running localnet:
#   throwaway wallets -> funding from Alice -> subnet -> start-call ->
#   tempo -> validator + 3 miners registered -> validator stake.
# Re-running skips every step that is already done. Writes the netuid to
# $KOBER_LOCALNET_HOME/netuid.
#
# Wallets live in ~/.bittensor/wallets/kober-local-* with NO password. They
# are localnet-only throwaways; never fund them on a real network.
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

SUBNET_DIR="$KOBER_REPO_ROOT/subnet"
(cd "$SUBNET_DIR" && uv sync --quiet)
BTCLI="$SUBNET_DIR/.venv/bin/btcli"
PY="$SUBNET_DIR/.venv/bin/python"
export BT_NETWORK="$KOBER_LOCALNET_ENDPOINT"
export BT_FALLBACK_ENDPOINTS=none BT_ARCHIVE_ENDPOINTS=none
WALLETS="$HOME/.bittensor/wallets"
TEMPO="${KOBER_LOCALNET_TEMPO:-360}"
MINERS=(kober-local-miner1 kober-local-miner2 kober-local-miner3)

# Public Substrate dev seed for //Alice; only funded on a dev chain.
ALICE_SEED=0xe5be9a5092b81bca64be81d212e7f2f9eba183bb7a90954f7b76361f6edb5c0a

json() { "$PY" -c "import json,sys; d=json.load(sys.stdin); print($1)"; }
hotkey_of() { "$BTCLI" wallet show -w "$1" --json | json 'd["hotkey_ss58"]'; }
coldkey_of() { "$BTCLI" wallet show -w "$1" --json | json 'd["coldkey_ss58"]'; }
free_tao() { "$BTCLI" wallet balance -w "$1" --json | json 'd["free_tao"]'; }
tx() {
  echo "+ btcli tx $*"
  local out
  out="$("$BTCLI" tx "$@" -y --json 2>&1)" || true
  if ! json 'd["message"] if d.get("success") else sys.exit(d)' <<<"$out"; then
    echo "$out" >&2
    return 1
  fi
}

if ! "$BTCLI" query is-fast-blocks >/dev/null 2>&1; then
  echo "no chain at $BT_NETWORK; run scripts/localnet/start.sh first" >&2
  exit 1
fi

echo "== wallets"
if [ ! -f "$WALLETS/kober-local-alice/coldkeypub.txt" ]; then
  "$BTCLI" wallet regen-coldkey -w kober-local-alice --no-password --seed "$ALICE_SEED" >/dev/null
fi
for w in kober-local-owner kober-local-validator "${MINERS[@]}"; do
  if [ ! -f "$WALLETS/$w/hotkeys/default" ]; then
    "$BTCLI" wallet create -w "$w" -H default --no-password >/dev/null
    echo "created $w"
  fi
  echo "  $w coldkey $(coldkey_of "$w") hotkey $(hotkey_of "$w")"
done

echo "== funding from Alice"
fund() {
  local w="$1" want="$2" have
  have="$(free_tao "$w")"
  if "$PY" -c "import sys; sys.exit(0 if float('$have') < $want / 2 else 1)"; then
    tx transfer --dest "$w" --amount-tao "$want" -w kober-local-alice
  else
    echo "  $w has τ$have, skip"
  fi
}
fund kober-local-owner 5000
fund kober-local-validator 2000
for m in "${MINERS[@]}"; do fund "$m" 100; done

echo "== subnet"
owner_ck="$(coldkey_of kober-local-owner)"
netuid=""
if [ -f "$KOBER_LOCALNET_HOME/netuid" ]; then
  saved="$(cat "$KOBER_LOCALNET_HOME/netuid")"
  if [ "$("$BTCLI" subnets show "$saved" --json 2>/dev/null | json 'd.get("owner_coldkey")' 2>/dev/null)" = "$owner_ck" ]; then
    netuid="$saved"
  fi
fi
if [ -z "$netuid" ]; then
  echo "+ btcli tx register-subnet -w kober-local-owner"
  netuid="$("$BTCLI" tx register-subnet -w kober-local-owner -y --json | json 'd["data"]["netuid"]')"
  echo "  registered netuid $netuid"
fi
echo "$netuid" >"$KOBER_LOCALNET_HOME/netuid"

state="$("$BTCLI" subnets show "$netuid" --json | json 'd["state"]')"
if [ "$state" != "started" ]; then
  tx start-call --netuid "$netuid" -w kober-local-owner
fi

current_tempo="$("$BTCLI" subnets show "$netuid" --json | json 'd["tempo"]')"
if [ "$current_tempo" != "$TEMPO" ]; then
  # A fresh localnet subnet runs tempo 10, which sits permanently inside the
  # 10-block admin freeze window, so open the window, set tempo as sudo, close it.
  "$PY" "$KOBER_LOCALNET_SCRIPTS/sudo.py" "$BT_NETWORK" sudo_set_admin_freeze_window window=0
  "$PY" "$KOBER_LOCALNET_SCRIPTS/sudo.py" "$BT_NETWORK" sudo_set_tempo netuid="$netuid" tempo="$TEMPO"
  "$PY" "$KOBER_LOCALNET_SCRIPTS/sudo.py" "$BT_NETWORK" sudo_set_admin_freeze_window window=10
fi

# Commit-reveal needs fresh drand pulses on chain. This localnet's drand
# offchain worker stalls (see docs/localnet.md), so timelocked commits expire
# unrevealed and no weights land. Off by default here; testnet keeps it on.
want_cr="${KOBER_LOCALNET_COMMIT_REVEAL:-false}"
have_cr="$("$BTCLI" query commit-reveal-enabled --netuid "$netuid" --json)"
if [ "$have_cr" != "$want_cr" ]; then
  tx set-hyperparameter --netuid "$netuid" --name commit_reveal_weights_enabled \
    --value "$([ "$want_cr" = true ] && echo 1 || echo 0)" -w kober-local-owner
fi
echo "  commit-reveal enabled: $want_cr"

echo "== registrations"
for w in kober-local-validator "${MINERS[@]}"; do
  hk="$(hotkey_of "$w")"
  uid="$("$BTCLI" query uid --netuid "$netuid" --hotkey "$hk" --json)"
  if [ "$uid" = "null" ] || [ -z "$uid" ]; then
    tx burned-register --netuid "$netuid" -w "$w"
    uid="$("$BTCLI" query uid --netuid "$netuid" --hotkey "$hk" --json)"
  fi
  echo "  $w uid $uid"
done

echo "== validator stake"
val_hk="$(hotkey_of kober-local-validator)"
staked="$("$BTCLI" wallet balance -w kober-local-validator --json | json 'd["stake_value_tao"]')"
if "$PY" -c "import sys; sys.exit(0 if float('$staked') < 100 else 1)"; then
  tx add-stake --netuid "$netuid" --hotkey "$val_hk" --amount-tao 500 --no-slippage-protection -w kober-local-validator
else
  echo "  validator already has τ$staked staked"
fi

echo "== done: netuid $netuid on $BT_NETWORK"
"$BTCLI" subnets show "$netuid" --json | json '{k: d[k] for k in ("netuid","state","tempo","neurons","owner_hotkey")}'
