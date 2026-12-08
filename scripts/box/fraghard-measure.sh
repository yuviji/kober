#!/usr/bin/env bash
# Re-measure the hardened task generator on a native x86-64 Linux box (no Docker, bubblewrap sandbox).
#
#   WORKERS=6 scripts/box/fraghard-measure.sh            # full run, about 13 hours at 6 workers
#   scripts/box/fraghard-measure.sh --dry-run            # print the commands and estimates, run nothing
#
# Run it from anywhere inside the worktree; it changes to the worktree root. Everything it writes goes to
# .kt/box-fraghard/ (reports, timestamped logs, phase-N.done markers, summary.md), except phase 1, which replaces
# corpus/sample-tasks with the regenerated samples and deletes corpus/PRE_HARDENING_SAMPLES. A rerun skips every phase
# whose marker exists; delete .kt/box-fraghard/phase-N.done to redo one. Commit the regenerated samples and
# docs/taskgen.md yourself afterwards. Pass criteria (i)-(iii) are the ones in docs/taskgen.md "Fragment hardening".
#
# Environment:
#   WORKERS        parallel workers for every phase (default 6)
#   PHASE4_HOURS   target wall time of phase 4 (default 8)
#   HARVEST4       override phase 4's per-task harvest CPU budget in seconds (default: derived from PHASE4_HOURS)
#   HARVEST_SECONDS  per-task harvest budget for phase 2 (default 600, the pass criterion's budget)
set -euo pipefail

DRY=0
case "${1:-}" in
  --dry-run) DRY=1 ;;
  "") ;;
  *) echo "usage: $0 [--dry-run]" >&2; exit 2 ;;
esac

cd "$(git -C "$(dirname "${BASH_SOURCE[0]}")" rev-parse --show-toplevel)"
export TZ=UTC
WORKERS=${WORKERS:-6}
PHASE4_HOURS=${PHASE4_HOURS:-8}
HARVEST_SECONDS=${HARVEST_SECONDS:-600}
OUT=.kt/box-fraghard
SAMPLES=corpus/sample-tasks
BATCH=$OUT/batch
SOLVER_SECONDS=45
# CPU-seconds one attack spends per task outside the harvest: 64 draws plus a 300-step climb at about 0.2 s each,
# the 45 s bit-flip solver, and a margin. An assumption, not a measurement.
ATTACK_FIXED_CPU=150
GEN_CPU_PER_TASK=250   # assumed: 2x the pre-hardening 110 CPU-s for the oracle's second search, plus rejected attempts
NOMINAL_BATCH=128

now() { date -u +%Y-%m-%dT%H:%M:%SZ; }
LOG=/dev/null

say() { printf '[%s] %s\n' "$(now)" "$*" | tee -a "$LOG"; }

# run CMD...: log the command, then run it with every output line timestamped into the phase log.
run() {
  say "\$ $*"
  [ "$DRY" = 1 ] && return 0
  "$@" 2>&1 | while IFS= read -r line; do printf '[%s] %s\n' "$(now)" "$line"; done | tee -a "$LOG"
}

hours() { awk -v s="$1" 'BEGIN { printf "%.1f", s / 3600 }'; }

# phase N "title" "estimate text" function
phase() {
  local n=$1 title=$2 estimate=$3 fn=$4
  if [ "$DRY" = 0 ]; then
    mkdir -p "$OUT"
    LOG="$OUT/phase-$n-$(date -u +%Y%m%dT%H%M%SZ).log"
    if [ -e "$OUT/phase-$n.done" ]; then echo "phase $n already done, skipping"; return 0; fi
  fi
  say "=== phase $n: $title"
  say "estimate: $estimate"
  local t0=$SECONDS
  "$fn"
  if [ "$DRY" = 0 ]; then
    echo $((SECONDS - t0)) > "$OUT/phase-$n.secs"
    date -u +%FT%TZ > "$OUT/phase-$n.done"
  fi
  say "=== phase $n finished in $((SECONDS - t0)) s"
}

attack() {  # attack NAME MODE TASKS HARVEST
  local name=$1 mode=$2 tasks=$3 harvest=$4
  local modeflag=()
  [ "$mode" != oracle ] && modeflag=(--mode "$mode")
  run uv run python -m kober.taskgen.attacks.invert --tasks "$tasks" ${modeflag[@]+"${modeflag[@]}"} --draws 64 --climb 300 \
    --solver-min-m 0 --solver-seconds "$SOLVER_SECONDS" --harvest-seconds "$harvest" --workers "$WORKERS" \
    --out "$OUT/$name.json"
}

phase1() {
  run uv sync --frozen
  run ./toolchain/fetch.sh
  run rm -rf "$OUT/samples-new" "$OUT/recheck" "$OUT/samples.progress" "$OUT/recheck.progress"
  run env PYTHONHASHSEED=0 uv run python -m kober.taskgen.measure --first-hotkey 0 --hotkeys 4 --workers "$WORKERS" \
    --emit "$OUT/samples-new" --progress "$OUT/samples.progress" --report "$OUT/samples-report.json"
  run rm -rf "$SAMPLES"
  run cp -r "$OUT/samples-new" "$SAMPLES"
  run rm -f corpus/PRE_HARDENING_SAMPLES
  run env PYTHONHASHSEED=12345 uv run python -m kober.taskgen.measure --first-hotkey 0 --hotkeys 4 --workers "$WORKERS" \
    --emit "$OUT/recheck" --progress "$OUT/recheck.progress" --report "$OUT/recheck-report.json"
  say "\$ diff -r $SAMPLES $OUT/recheck > $OUT/determinism.diff"
  if [ "$DRY" = 0 ]; then
    local rc=0
    diff -r "$SAMPLES" "$OUT/recheck" > "$OUT/determinism.diff" || rc=$?
    echo "$rc" > "$OUT/determinism.exit"
    say "determinism diff exit status $rc ($( [ "$rc" = 0 ] && echo identical || echo DIFFERENT, see determinism.diff ))"
  fi
}

phase2() {
  attack fragments-samples fragments "$SAMPLES" "$HARVEST_SECONDS"
  attack invert-samples oracle "$SAMPLES" "$HARVEST_SECONDS"
  attack e2e-samples e2e "$SAMPLES" "$HARVEST_SECONDS"
  run uv run python -m kober.taskgen.attacks.header --tasks "$SAMPLES" --out "$OUT/header-samples.json"
  run uv run python -m kober.taskgen.attacks.helpers --tasks "$SAMPLES" --out "$OUT/helpers-samples.json"
}

phase3() {
  run rm -rf "$BATCH" "$OUT/batch.progress"
  run env PYTHONHASHSEED=0 uv run python -m kober.taskgen.measure --first-hotkey 4 --hotkeys 16 --workers "$WORKERS" \
    --emit "$BATCH" --progress "$OUT/batch.progress" --report "$OUT/batch-report.json"
}

batch_size() {
  if [ "$DRY" = 1 ]; then echo "$NOMINAL_BATCH"; return; fi
  find "$BATCH" -mindepth 2 -maxdepth 2 -name task.json | wc -l
}

# Phase 4 harvest budget: two attacks per task, each ATTACK_FIXED_CPU + H CPU-seconds, spread over WORKERS workers,
# so wall = N * 2 * (FIXED + H) / WORKERS. Solve for H at the target wall time.
phase4_harvest() {
  local n=$1
  if [ -n "${HARVEST4:-}" ]; then echo "$HARVEST4"; return; fi
  awk -v n="$n" -v w="$WORKERS" -v hrs="$PHASE4_HOURS" -v fixed="$ATTACK_FIXED_CPU" \
    'BEGIN { h = int(hrs * 3600 * w / (2 * n) - fixed); print (h < 0 ? 0 : h) }'
}

phase4() {
  local n h
  n=$(batch_size)
  [ "$n" -gt 0 ] || { say "no batch tasks under $BATCH; run phase 3 first"; return 1; }
  h=$(phase4_harvest "$n")
  say "batch tasks: $n; harvest budget $h CPU-seconds per task per attack ($(awk -v h="$h" 'BEGIN { printf "%.1f", h / 60 }') CPU-minutes)"
  say "NOTE: criterion (i) names a 600 CPU-second harvest per task. This phase uses $h, which is $(awk -v h="$h" 'BEGIN { printf "%.0f", 100 * h / 600 }')% of it: a batch result at this budget does not meet criterion (i)'s 10 CPU-minute target and must not be read as if it did."
  if [ "$DRY" = 0 ]; then
    printf '{"batch_tasks": %s, "harvest_seconds_per_task_per_attack": %s, "criterion_i_harvest_seconds": 600, "workers": %s, "target_hours": %s, "attack_fixed_cpu_assumed": %s}\n' \
      "$n" "$h" "$WORKERS" "$PHASE4_HOURS" "$ATTACK_FIXED_CPU" > "$OUT/phase4-budget.json"
  fi
  attack fragments-batch fragments "$BATCH" "$h"
  attack e2e-batch e2e "$BATCH" "$h"
  run uv run python -m kober.taskgen.attacks.header --tasks "$BATCH" --out "$OUT/header-batch.json"
}

summary() {
  [ "$DRY" = 1 ] && { echo "summary: would write $OUT/summary.md from the reports"; return 0; }
  uv run python - "$OUT" "$WORKERS" "$PHASE4_HOURS" <<'PY' > "$OUT/summary.md"
import json, subprocess, sys
from pathlib import Path

out, workers, hours = Path(sys.argv[1]), sys.argv[2], sys.argv[3]
def load(name):
    p = out / name
    return json.loads(p.read_text()) if p.exists() else None
def secs(n):
    p = out / f"phase-{n}.secs"
    return int(p.read_text()) if p.exists() else None
def fmt(s):
    return "n/a" if s is None else f"{s} s ({s / 3600:.2f} h)"
sha = subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()
dirty = bool(subprocess.run(["git", "status", "--porcelain", "--untracked-files=no"], capture_output=True, text=True).stdout.strip())
det = (out / "determinism.exit").read_text().strip() if (out / "determinism.exit").exists() else None
budget = load("phase4-budget.json")

print("# Fragment hardening re-measurement\n")
print(f"- commit: `{sha}`{' (working tree had uncommitted changes, including the regenerated samples)' if dirty else ''}")
print(f"- workers: {workers}; command: `WORKERS={workers} PHASE4_HOURS={hours} scripts/box/fraghard-measure.sh`")
print("- wall time per phase: " + "; ".join(f"phase {n}: {fmt(secs(n))}" for n in (1, 2, 3, 4)))
rep = load("samples-report.json")
if rep:
    print(f"- machine: {json.dumps(rep.get('machine'))}")
print()

def attack_row(name, label):
    a = load(name)
    if not a:
        return None
    t = a["tasks"]
    return {"label": label, "tasks": t, "exact": a["exact"], "s_gt_0": a["best_m_at_least_0.9"],
            "m06": a["best_m_at_least_0.6"], "m06_share": a["best_m_at_least_0.6"] / max(1, t),
            "harvest_seconds": a["harvest_seconds"], "sites_all": f'{a["harvest_all_sites_tried"]}/{a["harvest_ran"]}',
            "sites_share": a["harvest_sites_tried_share"], "errors": a["errors"],
            "all_sites": a["harvest_all_sites_tried"] == a["harvest_ran"]}

rows = [r for r in (attack_row("fragments-samples.json", "fragments, samples"), attack_row("invert-samples.json", "invert (oracle), samples"),
                    attack_row("e2e-samples.json", "e2e, samples"), attack_row("fragments-batch.json", "fragments, batch"),
                    attack_row("e2e-batch.json", "e2e, batch")) if r]
print("## Attacks\n")
print("| attack | tasks | harvest s/task | exact | s > 0 (m >= 0.9) | m >= 0.6 | harvest sites all tried | sites tried share | errors |")
print("|---|---|---|---|---|---|---|---|---|")
for r in rows:
    print(f'| {r["label"]} | {r["tasks"]} | {r["harvest_seconds"]:g} | {r["exact"]} | {r["s_gt_0"]} | {r["m06"]} ({r["m06_share"]:.1%}) | {r["sites_all"]} | {r["sites_share"]} | {r["errors"]} |')
print()

by = {r["label"]: r for r in rows}
def verdict(ok):
    return "PASS" if ok else "FAIL"
print("## Pass criteria (docs/taskgen.md)\n")
print("Verdicts are mechanical readings of the numbers above; read the reports before quoting them.\n")
f = by.get("fragments, samples")
if f:
    ok = f["exact"] == 0 and f["s_gt_0"] == 0 and f["m06_share"] <= 0.10 and f["all_sites"]
    print(f'- (i) fragment oracle + harvest, samples ({f["harvest_seconds"]:g} s/task): 0 exact, 0 s > 0, <= 10% at m >= 0.6, every harvest site tried: **{verdict(ok)}** (exact {f["exact"]}, s > 0 {f["s_gt_0"]}, m >= 0.6 {f["m06"]}/{f["tasks"]}, sites all tried {f["sites_all"]})')
fb = by.get("fragments, batch")
if fb and budget:
    full = budget["harvest_seconds_per_task_per_attack"] >= 600
    ok = fb["exact"] == 0 and fb["s_gt_0"] == 0 and fb["m06_share"] <= 0.10 and fb["all_sites"]
    note = "" if full else f' **budget-limited: {budget["harvest_seconds_per_task_per_attack"]} CPU-s per task per attack, not the 600 CPU-s (10 CPU-minute) target, so this does not satisfy (i) on the batch even if every number is zero**'
    print(f'- (i) fragment oracle + harvest, batch: exact {fb["exact"]}, s > 0 {fb["s_gt_0"]}, m >= 0.6 {fb["m06"]}/{fb["tasks"]}, sites all tried {fb["sites_all"]}, reading {verdict(ok)}.{note}')
e = by.get("e2e, samples")
eb = by.get("e2e, batch")
if e:
    ok = e["exact"] == 0 and e["s_gt_0"] == 0 and (eb is None or (eb["exact"] == 0 and eb["s_gt_0"] == 0))
    extra = f'; batch exact {eb["exact"]}, s > 0 {eb["s_gt_0"]} (budget-limited harvest)' if eb else ""
    print(f'- (ii) e2e, no oracle input: 0 exact and 0 s > 0: **{verdict(ok)}** (samples: exact {e["exact"]}, s > 0 {e["s_gt_0"]}{extra}). Not a template-matching lifter.')
hb = load("header-batch.json")
if hb:
    print(f'- (iii) header attack on the regenerated batch, published either way: {hb["tasks"]} tasks, host rank 1: {hb["host_rank_1"]}, top 3: {hb["host_top_3"]}, top 10: {hb["host_top_10"]}, unranked: {hb["host_unranked"]}, host and every donor in top 10: {hb["host_and_every_donor_top_10"]}')
hs = load("header-samples.json")
if hs:
    print(f'  - samples: {hs["tasks"]} tasks, host rank 1: {hs["host_rank_1"]}, top 3: {hs["host_top_3"]}, top 10: {hs["host_top_10"]}')
hp = load("helpers-samples.json")
if hp:
    print(f'- helpers attack, samples: {hp["surviving_helpers"]} surviving helpers, {hp["identical_to_unmutated_corpus_function"]} identical to an unmutated corpus function')
print(f'- determinism recheck (PYTHONHASHSEED 0 vs 12345, `diff -r`): ' + ("not run" if det is None else ("identical" if det == "0" else f"**DIFFERENT** (exit {det}, see determinism.diff)")))
print()

print("## Generation cost and acceptance\n")
for name, label in (("samples-report.json", "samples"), ("batch-report.json", "batch")):
    r = load(name)
    if not r:
        continue
    print(f"- {label}:")
    for tier, t in sorted(r.get("tiers", {}).items()):
        sp = t.get("seconds_per_task") or {}
        print(f'  - {tier}: {t["tasks"]} issued, {t["failed_tasks"]} failed, acceptance {t["acceptance_rate"]}, seconds per task median {sp.get("median")} max {sp.get("max")}, rejections {json.dumps(t["rejections"])}')
    sim = r.get("similarity", {})
    for k in ("fragoracle_best_m", "fragoracle_best_mnemonic", "fragoracle_min_unaligned", "resample_best_m"):
        if k in sim:
            print(f"  - {k}: {json.dumps(sim[k])}")
print()
if budget:
    print("## Phase 4 budget\n")
    print(f'- {budget["batch_tasks"]} batch tasks, {budget["workers"]} workers, target {budget["target_hours"]} h: harvest {budget["harvest_seconds_per_task_per_attack"]} CPU-s per task per attack ({budget["harvest_seconds_per_task_per_attack"] / 60:.1f} CPU-minutes), against 600 CPU-s in criterion (i). The derivation assumes {budget["attack_fixed_cpu_assumed"]} CPU-s of non-harvest work per attack per task; compare with the `seconds` fields in the raw reports.')
print()
print("## Exact commands\n")
print("Every command, with its timestamp, is in the `phase-N-*.log` files next to this summary. Reports: `*-report.json` (generation), `fragments-*.json`, `invert-samples.json`, `e2e-*.json` (attacks), `header-*.json`, `helpers-samples.json`.")
PY
  say "wrote $OUT/summary.md"
}

preflight() {
  [ "$DRY" = 1 ] && return 0
  [ "$(uname -s)" = Linux ] && [ "$(uname -m)" = x86_64 ] || { echo "needs a native x86-64 Linux box (found $(uname -s) $(uname -m))" >&2; exit 1; }
  command -v bwrap >/dev/null || { echo "bubblewrap (bwrap) not found" >&2; exit 1; }
  command -v uv >/dev/null || { echo "uv not found" >&2; exit 1; }
  mkdir -p "$OUT"
}

preflight
W=$WORKERS
p1=$(awk -v w="$W" -v c="$GEN_CPU_PER_TASK" 'BEGIN { print int(2 * 32 * c / w) }')
p2=$(awk -v w="$W" -v f="$ATTACK_FIXED_CPU" -v h="$HARVEST_SECONDS" 'BEGIN { print int(32 * 3 * (f + h) / w) }')
p3=$(awk -v w="$W" -v c="$GEN_CPU_PER_TASK" -v n="$NOMINAL_BATCH" 'BEGIN { print int(n * c / w) }')
p4=$(awk -v h="$PHASE4_HOURS" 'BEGIN { print int(h * 3600) }')
echo "WORKERS=$W; estimates are upper-bound assumptions (generation ${GEN_CPU_PER_TASK} CPU-s per task; attacks use their whole harvest budget plus ${ATTACK_FIXED_CPU} CPU-s), not measurements"
phase 1 "regenerate the 32 samples into $SAMPLES, then the determinism recheck" "about $(hours "$p1") h (2 x 32 tasks)" phase1
phase 2 "attacks on the samples: fragments, invert, e2e (harvest ${HARVEST_SECONDS} s), header, helpers" "up to about $(hours "$p2") h (32 tasks x 3 attacks)" phase2
phase 3 "generate the 128-task batch (hotkeys 4-19) into $BATCH" "about $(hours "$p3") h (128 tasks; rejected attempts may add more)" phase3
phase 4 "attacks on the batch: fragments and e2e with a derived harvest budget, header" "about $(hours "$p4") h by construction (harvest budget derived from PHASE4_HOURS=$PHASE4_HOURS)" phase4
LOG=${LOG:-/dev/null}
summary
