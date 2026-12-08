#!/usr/bin/env bash
# Measure the public reference (floor) miner on a native x86-64 Linux box, no Docker.
#
#   scripts/box/floor-measure.sh [--dry-run] [--ungated HOTKEYS] [TASKS_DIR]
#
# TASKS_DIR defaults to corpus/sample-tasks (the 32 gated public samples). `--ungated N` first writes the
# ungated distribution for N demo hotkeys (8 tasks each) to .kt/box-floor/ungated, which is the
# distribution F is defined on (proposal 4.5); generation is serial and resumable.
# Environment: WORKERS (default 6), PERMUTE_EVALS (default: the published 300), LIMIT (first N tasks only).
# Logs and the report land in .kt/box-floor/. --dry-run prints the commands and the estimate and runs nothing.
set -euo pipefail

dry=0; ungated=0; tasks=corpus/sample-tasks
while [ $# -gt 0 ]; do
  case "$1" in
    --dry-run) dry=1 ;;
    --ungated) ungated=${2:?--ungated needs a hotkey count}; shift ;;
    -h|--help) sed -n '2,11p' "$0"; exit 0 ;;
    -*) echo "unknown option: $1" >&2; exit 2 ;;
    *) tasks=$1 ;;
  esac
  shift
done

cd "$(dirname "$0")/../.."
workers=${WORKERS:-6}
out=.kt/box-floor
stamp=$(date -u +%Y%m%dT%H%M%SZ)
run() { echo "+ $*"; [ "$dry" = 1 ] || "$@"; }

if [ "$dry" = 0 ]; then
  [ "$(uname -s)" = Linux ] && [ "$(uname -m)" = x86_64 ] || { echo "needs native x86-64 Linux (got $(uname -sm))" >&2; exit 1; }
  for tool in uv bwrap prlimit; do command -v "$tool" >/dev/null || { echo "missing: $tool" >&2; exit 1; }; done
  grep -qm1 '^flags.* sse2' /proc/cpuinfo || { echo "no x86 flags in /proc/cpuinfo (emulated?)" >&2; exit 1; }
  if [ "$(cat /proc/sys/kernel/apparmor_restrict_unprivileged_userns 2>/dev/null || echo 0)" = 1 ]; then
    echo "run once: sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=0" >&2; exit 1
  fi
fi

# Time per task: evaluations x ~0.05 to 0.2 s per sandboxed compile (about 0.05 s measured on an
# Apple-silicon arm64 container with the cross compiler; the x86-64 box may differ, this is a guess).
evals=$(( 2 * 6 + ${PERMUTE_EVALS:-300} ))
if [ "$dry" = 1 ]; then n=${LIMIT:-$(( ungated > 0 ? ungated * 8 : 32 ))}; else
  n=$(find "$tasks" -maxdepth 2 -name task.json 2>/dev/null | wc -l); [ "$ungated" -gt 0 ] && n=$(( ungated * 8 ))
  [ -n "${LIMIT:-}" ] && [ "$LIMIT" -lt "$n" ] && n=$LIMIT
fi
lo=$(( n * evals * 5 / 100 / workers )); hi=$(( n * evals * 20 / 100 / workers ))
echo "plan: $n tasks, up to $evals evaluations each, $workers workers"
echo "estimate: floor run ${lo}s to ${hi}s; first run also builds the corpus image index (4 tiers x 1290 units, about 2 to 8 min)"
[ "$ungated" -gt 0 ] && echo "ungated generation is serial (one hotkey at a time, resample gate off) and has no estimate yet; it resumes from groups.json if interrupted"

run mkdir -p "$out"
run uv sync --frozen
run ./toolchain/fetch.sh
if [ "$ungated" -gt 0 ]; then
  tasks=$out/ungated
  run env PYTHONHASHSEED=0 uv run python -m kober.floor.ungated --hotkeys "$ungated" --emit "$tasks"
fi
cmd=(uv run python -m kober.floor.run --tasks "$tasks" --workers "$workers" --out "$out/report-$stamp.json")
[ -n "${PERMUTE_EVALS:-}" ] && cmd+=(--permute-evals "$PERMUTE_EVALS")
[ -n "${LIMIT:-}" ] && cmd+=(--limit "$LIMIT")
echo "+ ${cmd[*]} | tee $out/run-$stamp.log"
if [ "$dry" = 0 ]; then
  "${cmd[@]}" | tee "$out/run-$stamp.log"
  echo "report: $out/report-$stamp.json (F is under .floor; the log has one JSON row per task)"
fi
