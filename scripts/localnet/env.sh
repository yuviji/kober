# Shared settings for the Kober localnet scripts. Source, do not execute.
#
# KOBER_LOCALNET_PORT   RPC/WebSocket port (default 9944)
# KOBER_LOCALNET_P2P    libp2p port (default 30334)
# KOBER_LOCALNET_HOME   state, logs, binaries (default ~/.kober-localnet)
# KOBER_LOCALNET_TAG    label for the node install dir: the tag the digest was read from (default testnet)
# KOBER_LOCALNET_DIGEST this host's (linux/amd64 or linux/arm64) manifest digest of the localnet image; the fetch is pinned to it
# KOBER_LOCALNET_FAST   True = fast-runtime binary (default), False = mainnet timing constants
# KOBER_LOCALNET_SEAL_MS  block interval in ms (default 250 with fast runtime, 12000 without)
# KOBER_LOCALNET_RPC_EXTERNAL  1 = RPC on all interfaces (container with the port published to host loopback only)
# UV_PROJECT_ENVIRONMENT  the subnet venv, if not subnet/.venv (the Mac container keeps it in a volume)

: "${KOBER_LOCALNET_PORT:=9944}"
: "${KOBER_LOCALNET_P2P:=30334}"
: "${KOBER_LOCALNET_HOME:=$HOME/.kober-localnet}"
: "${KOBER_LOCALNET_TAG:=testnet}"
# Both read from the testnet tag's index (Dec 6, 2026).
case "$(uname -m)" in
  aarch64|arm64) : "${KOBER_LOCALNET_DIGEST:=sha256:485bfb1242f18899e3b03cddad3c48f619d16887682bc39f502e803e29891c16}" ;;
  *)             : "${KOBER_LOCALNET_DIGEST:=sha256:2f52022563f13a0e3912dc0c1b7f4588e353923e029e89acbaf3fcbd889faed6}" ;;
esac
: "${KOBER_LOCALNET_FAST:=True}"

KOBER_LOCALNET_SCRIPTS="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KOBER_REPO_ROOT="$(cd "$KOBER_LOCALNET_SCRIPTS/../.." && pwd)"
KOBER_LOCALNET_LOGS="$KOBER_LOCALNET_HOME/logs"
KOBER_LOCALNET_PIDS="$KOBER_LOCALNET_HOME/pids"
KOBER_LOCALNET_DATA="$KOBER_LOCALNET_HOME/chain"
KOBER_LOCALNET_ENDPOINT="ws://127.0.0.1:$KOBER_LOCALNET_PORT"
KOBER_VENV="${UV_PROJECT_ENVIRONMENT:-$KOBER_REPO_ROOT/subnet/.venv}"
KOBER_PY="$KOBER_VENV/bin/python"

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
# append its output to logs/<name>.log and record the session leader's pid in
# pids/<name>.pid. stop.sh signals the whole session (process group).
kober_spawn() {
  local name="$1"; shift
  _kober_detach "$name" 'echo $$ >"$0"; exec "$@"' "$@"
}

# Like kober_spawn, but restart the command 5 s after it exits, for neurons
# that must outlive a crash or a chain restart.
kober_supervise() {
  local name="$1"; shift
  _kober_detach "$name" 'echo $$ >"$0"; while true; do "$@"; echo "[supervisor] exited with $?; restarting in 5 s"; sleep 5; done' "$@"
}

_kober_detach() {
  local name="$1" script="$2"; shift 2
  local pidf="$KOBER_LOCALNET_PIDS/$name.pid"
  rm -f "$pidf"
  setsid nohup bash -c "$script" "$pidf" "$@" \
    >>"$KOBER_LOCALNET_LOGS/$name.log" 2>&1 </dev/null &
  for _ in $(seq 1 50); do
    [ -s "$pidf" ] && return 0
    sleep 0.1
  done
  echo "could not start $name" >&2
  return 1
}

# Is something listening on 127.0.0.1:<port>? (bash /dev/tcp: no ss in slim images)
kober_port_busy() {
  (exec 3<>"/dev/tcp/127.0.0.1/$1") 2>/dev/null
}
