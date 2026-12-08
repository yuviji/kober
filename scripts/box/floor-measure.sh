#!/usr/bin/env bash
# Measure the public reference (floor) miner on a native x86-64 Linux box, no Docker.
#
#   scripts/box/floor-measure.sh [--dry-run] [--hotkeys N] [--gated] [--only-dir DIR]
#
# Default: the record run. Writes the ungated distribution for N demo hotkeys (default 25, 8 tasks each:
# the proposal's 200-task sample) to .kt/box-floor/ungated and runs the floor miner on it with the published
# default budget. Only that run's report says "of_record": true and names its figure F.
# --gated       also run the 32 gated public samples (corpus/sample-tasks): "floor score on issued tasks"
# --only-dir D  run one task directory D instead (not of record unless it is an ungated directory)
# Environment: WORKERS (default 6). PERMUTE_EVALS and LIMIT exist for smoke runs and take a run off the record.
# Logs and reports land in .kt/box-floor/ under fixed names, so rerunning the same command resumes. --dry-run prints the commands and the estimate and runs nothing.
set -euo pipefail

dry=0; hotkeys=25; gated=0; only=
while [ $# -gt 0 ]; do
  case "$1" in
    --dry-run) dry=1 ;;
    --hotkeys) hotkeys=${2:?--hotkeys needs a count}; shift ;;
    --gated) gated=1 ;;
    --only-dir) only=$(cd "${2:?--only-dir needs a directory}" && pwd); shift ;;  # resolved before the cd below
    -h|--help) sed -n '2,13p' "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
  shift
done

cd "$(dirname "$0")/../.."
workers=${WORKERS:-6}
out=.kt/box-floor
export PYTHONHASHSEED=0
run() { echo "+ $*"; [ "$dry" = 1 ] || "$@"; }

if [ "$dry" = 0 ]; then
  [ "$(uname -s)" = Linux ] && [ "$(uname -m)" = x86_64 ] || { echo "needs native x86-64 Linux (got $(uname -sm))" >&2; exit 1; }
  for tool in uv bwrap prlimit; do command -v "$tool" >/dev/null || { echo "missing: $tool" >&2; exit 1; }; done
  grep -qm1 '^flags.* sse2' /proc/cpuinfo || { echo "no x86 flags in /proc/cpuinfo (emulated?)" >&2; exit 1; }
  if [ "$(cat /proc/sys/kernel/apparmor_restrict_unprivileged_userns 2>/dev/null || echo 0)" = 1 ]; then
    echo "run once: sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=0" >&2; exit 1
  fi
fi

evals=$(( 2 * 6 + ${PERMUTE_EVALS:-300} ))
if [ -n "$only" ]; then n=$(find "$only" -maxdepth 2 -name task.json | wc -l); else n=$(( hotkeys * 8 )); [ "$gated" = 1 ] && n=$(( n + 32 )); fi
[ -n "${LIMIT:-}" ] && [ "$LIMIT" -lt "$n" ] && n=$LIMIT
# Per compile 0.07 to 0.2 s is a guess (not yet measured on x86-64); the real run replaces it.
lo=$(( n * evals * 7 / 100 / workers )); hi=$(( n * evals * 20 / 100 / workers ))
echo "plan: $n tasks, up to $evals evaluations each, $workers workers"
echo "estimate (a guess, unmeasured on x86-64): floor run ${lo}s to ${hi}s; the first run also builds the corpus image index (4 tiers x 1290 units, about 2 to 8 min); ungated generation is serial and resumable, a few seconds per hotkey on a laptop CPU"

floor_run() {  # dir, label
  local cmd=(uv run python -m kober.floor.run --tasks "$1" --workers "$workers" --out "$out/report-$2.json")
  [ -n "${PERMUTE_EVALS:-}" ] && cmd+=(--permute-evals "$PERMUTE_EVALS")
  [ -n "${LIMIT:-}" ] && cmd+=(--limit "$LIMIT")
  echo "+ ${cmd[*]} | tee -a $out/run-$2.log"
  if [ "$dry" = 0 ]; then
    "${cmd[@]}" | tee -a "$out/run-$2.log"  # fixed names: a rerun resumes from $out/report-$2.*.rows.jsonl
    echo "report: $out/report-$2.json (see .of_record, .label and .floor)"
  fi
}

run mkdir -p "$out"
run uv sync --frozen
run ./toolchain/fetch.sh
if [ -n "$only" ]; then
  floor_run "$only" dir
else
  run uv run python -m kober.floor.ungated --hotkeys "$hotkeys" --emit "$out/ungated"
  floor_run "$out/ungated" ungated
  [ "$gated" = 1 ] && floor_run corpus/sample-tasks gated
fi
exit 0
