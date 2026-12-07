# Shared settings for the Kober localnet scripts. Source, do not execute.
#
# KOBER_LOCALNET_PORT   RPC/WebSocket port (default 9944)
# KOBER_LOCALNET_P2P    libp2p port (default 30334)
# KOBER_LOCALNET_HOME   state, logs, binaries (default ~/.kober-localnet)
# KOBER_LOCALNET_TAG    localnet image tag to take node binaries from (default testnet)
# KOBER_LOCALNET_FAST   True = fast-runtime binary (default), False = mainnet timing constants
# KOBER_LOCALNET_SEAL_MS  block interval in ms (default 250 with fast runtime, 12000 without)

: "${KOBER_LOCALNET_PORT:=9944}"
: "${KOBER_LOCALNET_P2P:=30334}"
: "${KOBER_LOCALNET_HOME:=$HOME/.kober-localnet}"
: "${KOBER_LOCALNET_TAG:=testnet}"
: "${KOBER_LOCALNET_FAST:=True}"

KOBER_LOCALNET_SCRIPTS="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KOBER_REPO_ROOT="$(cd "$KOBER_LOCALNET_SCRIPTS/../.." && pwd)"
KOBER_LOCALNET_LOGS="$KOBER_LOCALNET_HOME/logs"
KOBER_LOCALNET_PIDS="$KOBER_LOCALNET_HOME/pids"
KOBER_LOCALNET_DATA="$KOBER_LOCALNET_HOME/chain"
KOBER_LOCALNET_ENDPOINT="ws://127.0.0.1:$KOBER_LOCALNET_PORT"

if [ "$KOBER_LOCALNET_FAST" = "False" ]; then
  KOBER_LOCALNET_FLAVOUR=non-fast-runtime
  : "${KOBER_LOCALNET_SEAL_MS:=12000}"
else
  KOBER_LOCALNET_FLAVOUR=fast-runtime
  : "${KOBER_LOCALNET_SEAL_MS:=250}"
fi

mkdir -p "$KOBER_LOCALNET_LOGS" "$KOBER_LOCALNET_PIDS"

# Is a process from a pid file alive?
kober_pid_alive() {
  local f="$KOBER_LOCALNET_PIDS/$1.pid"
  [ -f "$f" ] && kill -0 "$(cat "$f")" 2>/dev/null
}

# Start a detached process in its own session (survives the calling shell),
# append its output to logs/<name>.log and record its real pid in pids/<name>.pid.
kober_spawn() {
  local name="$1"; shift
  local pidf="$KOBER_LOCALNET_PIDS/$name.pid"
  rm -f "$pidf"
  setsid nohup bash -c 'echo $$ >"$0"; exec "$@"' "$pidf" "$@" \
    >>"$KOBER_LOCALNET_LOGS/$name.log" 2>&1 </dev/null &
  for _ in $(seq 1 50); do
    [ -s "$pidf" ] && return 0
    sleep 0.1
  done
  echo "could not start $name" >&2
  return 1
}

kober_port_busy() {
  ss -ltnH "sport = :$1" 2>/dev/null | grep -q .
}
