#!/usr/bin/env bash
# Re-measure the hardened task generator on a native x86-64 Linux box (no Docker, bubblewrap sandbox).
#
#   WORKERS=6 scripts/box/fraghard-measure.sh            # full run, about 14.5 hours at 6 workers
#   scripts/box/fraghard-measure.sh --dry-run            # print the commands and estimates, run nothing
#   scripts/box/fraghard-measure.sh --summary-only       # rewrite summary.md from the existing reports, nothing else
#
# Run it from anywhere inside the worktree; it changes to the worktree root. Everything it writes goes to
# .kt/box-fraghard/ (reports, timestamped logs, phase-N.done markers, summary.md), except phase 1, which replaces
# corpus/sample-tasks with the regenerated samples and deletes corpus/PRE_HARDENING_SAMPLES. A rerun skips every phase
# whose marker exists, and inside a phase skips every attack whose report already exists and resumes generation from
# measure's per-hotkey progress records; delete .kt/box-fraghard/phase-N.done to redo a phase. State from another
# commit is refused (remove .kt/box-fraghard first). Committing the regenerated samples moves HEAD, which makes a
# later rerun refuse the old state: so commit them (and docs/taskgen.md) only after summary.md is final, and use
# --summary-only to rewrite summary.md from the existing reports (it skips the commit check) before that. Pass criteria (i)-(iii) are the ones in docs/taskgen.md "Fragment hardening".
#
# Environment:
#   WORKERS        parallel workers for every phase (default 6; must not exceed the box's cores, because the harvest
#                  budget is wall-clock time per task per worker)
#   PHASE4_HOURS   target wall time of phase 4 (default 9). The batch fragments attack always gets the full
#                  600 s harvest (criterion (i)); the e2e attack gets whatever fits, at most 600 s
#   HARVEST4       override both phase 4 harvest budgets, in wall-clock seconds per task per worker
#   HARVEST_SECONDS  per-task harvest budget for phase 2 (default 600, the pass criterion's budget)
set -euo pipefail

DRY=0
SUMMARY_ONLY=0
case "${1:-}" in
  --dry-run) DRY=1 ;;
  --summary-only) SUMMARY_ONLY=1 ;;
  "") ;;
  *) echo "usage: $0 [--dry-run | --summary-only]" >&2; exit 2 ;;
esac

cd "$(git -C "$(dirname "${BASH_SOURCE[0]}")" rev-parse --show-toplevel)"
export TZ=UTC
WORKERS=${WORKERS:-6}
PHASE4_HOURS=${PHASE4_HOURS:-9}
HARVEST_SECONDS=${HARVEST_SECONDS:-600}
OUT=.kt/box-fraghard
SAMPLES=corpus/sample-tasks
BATCH=$OUT/batch
SOLVER_SECONDS=45
# Wall-clock seconds one attack spends per task outside the harvest: 64 draws plus a 300-step climb at about 0.2 s each,
# the 45 s bit-flip solver, and a margin. An assumption, not a measurement.
ATTACK_FIXED_CPU=150
GEN_CPU_PER_TASK=250   # assumed seconds per task and worker: 2x the pre-hardening 110 for the oracle's second search, plus rejected attempts
FULL_HARVEST=600       # criterion (i)'s harvest budget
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
  if [ "$DRY" = 0 ] && [ -s "$OUT/$name.json" ]; then say "$name.json exists, skipping this attack"; return 0; fi
  run uv run python -m kober.taskgen.attacks.invert --tasks "$tasks" ${modeflag[@]+"${modeflag[@]}"} --draws 64 --climb 300 \
    --solver-min-m 0 --solver-seconds "$SOLVER_SECONDS" --harvest-seconds "$harvest" --workers "$WORKERS" \
    --out "$OUT/$name.json"
}

phase1() {
  run uv sync --frozen
  run ./toolchain/fetch.sh
  run env PYTHONHASHSEED=0 uv run python -m kober.taskgen.measure --first-hotkey 0 --hotkeys 4 --workers "$WORKERS" \
    --emit "$OUT/samples-new" --progress "$OUT/samples.progress" --report "$OUT/samples-report.json"
  run rm -rf "$SAMPLES"
  run cp -r "$OUT/samples-new" "$SAMPLES"
  run rm -f corpus/PRE_HARDENING_SAMPLES
  # the enforced test generates with 4 workers: this shows hash-seed and worker-count independence together
  run env PYTHONHASHSEED=12345 uv run python -m kober.taskgen.measure --first-hotkey 0 --hotkeys 4 --workers 4 \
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
  run env PYTHONHASHSEED=0 uv run python -m kober.taskgen.measure --first-hotkey 4 --hotkeys 16 --workers "$WORKERS" \
    --emit "$BATCH" --progress "$OUT/batch.progress" --report "$OUT/batch-report.json"
}

batch_size() {
  if [ "$DRY" = 1 ]; then echo "$NOMINAL_BATCH"; return; fi
  find "$BATCH" -mindepth 2 -maxdepth 2 -name task.json | wc -l
}

# Phase 4 harvest budgets, in wall-clock seconds per task per worker. The fragments attack gets the full FULL_HARVEST
# (criterion (i)). The e2e attack gets what is left of PHASE4_HOURS, at most FULL_HARVEST:
# wall = N * (2 * FIXED + H_fragments + H_e2e) / WORKERS.
phase4_harvests() {  # prints "H_fragments H_e2e"
  local n=$1
  if [ -n "${HARVEST4:-}" ]; then echo "$HARVEST4 $HARVEST4"; return; fi
  awk -v n="$n" -v w="$WORKERS" -v hrs="$PHASE4_HOURS" -v fixed="$ATTACK_FIXED_CPU" -v full="$FULL_HARVEST" \
    'BEGIN { e = int(hrs * 3600 * w / n - 2 * fixed - full); if (e > full) e = full; if (e < 0) e = 0; print full, e }'
}

phase4() {
  local n hf he
  n=$(batch_size)
  [ "$n" -gt 0 ] || { say "no batch tasks under $BATCH; run phase 3 first"; return 1; }
  read -r hf he <<< "$(phase4_harvests "$n")"
  say "batch tasks: $n; harvest budget per task per worker (wall-clock): fragments ${hf} s, e2e ${he} s (criterion (i) names ${FULL_HARVEST} s)"
  if [ "$hf" -lt "$FULL_HARVEST" ] || [ "$he" -lt "$FULL_HARVEST" ]; then
    say "NOTE: a budget below ${FULL_HARVEST} s does not meet criterion (i)'s target on the batch and must not be read as if it did."
  fi
  if [ "$DRY" = 0 ]; then
    printf '{"batch_tasks": %s, "harvest_seconds_fragments": %s, "harvest_seconds_e2e": %s, "criterion_i_harvest_seconds": %s, "workers": %s, "target_hours": %s, "attack_fixed_seconds_assumed": %s, "unit": "wall-clock seconds per task per worker"}\n' \
      "$n" "$hf" "$he" "$FULL_HARVEST" "$WORKERS" "$PHASE4_HOURS" "$ATTACK_FIXED_CPU" > "$OUT/phase4-budget.json"
  fi
  attack fragments-batch fragments "$BATCH" "$hf"
  attack e2e-batch e2e "$BATCH" "$he"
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
            "all_sites": a["harvest_all_sites_tried"] == a["harvest_ran"],
            "ran": a["harvest_ran"], "guess": a.get("host_guess_correct"),
            # a crashed task must not read as a pass, and the harvest must have run on every task that was not already exact
            "complete": a["errors"] == 0 and a["harvest_seconds"] > 0 and a["harvest_ran"] == t - a["exact"]}

rows = [r for r in (attack_row("fragments-samples.json", "fragments, samples"), attack_row("invert-samples.json", "invert (oracle), samples"),
                    attack_row("e2e-samples.json", "e2e, samples"), attack_row("fragments-batch.json", "fragments, batch"),
                    attack_row("e2e-batch.json", "e2e, batch")) if r]
print("## Attacks\n")
print("| attack | tasks | harvest wall-s/task | exact | s > 0 (m >= 0.9) | m >= 0.6 | harvest ran | harvest sites all tried | sites tried share | errors | header top-1 was the host |")
print("|---|---|---|---|---|---|---|---|---|---|---|")
for r in rows:
    guess = "n/a" if r["guess"] is None else f'{r["guess"]}/{r["tasks"]}'
    print(f'| {r["label"]} | {r["tasks"]} | {r["harvest_seconds"]:g} | {r["exact"]} | {r["s_gt_0"]} | {r["m06"]} ({r["m06_share"]:.1%}) | {r["ran"]} | {r["sites_all"]} | {r["sites_share"]} | {r["errors"]} | {guess} |')
print()

by = {r["label"]: r for r in rows}
def verdict(ok, row):
    """FAIL on bad numbers; INCOMPLETE when tasks errored or the harvest did not run on every non-exact task."""
    if not ok:
        return "FAIL"
    return "PASS" if row["complete"] else f'INCOMPLETE (errors {row["errors"]}, harvest ran on {row["ran"]} of {row["tasks"] - row["exact"]} non-exact tasks)'
def clean(r):
    return r["exact"] == 0 and r["s_gt_0"] == 0
print("## Pass criteria (docs/taskgen.md)\n")
print("Verdicts are mechanical readings of the numbers above; read the reports before quoting them.\n")
f = by.get("fragments, samples")
if f:
    ok = clean(f) and f["m06_share"] <= 0.10 and f["all_sites"]
    print(f'- (i) fragment oracle + harvest, samples ({f["harvest_seconds"]:g} s/task): 0 exact, 0 s > 0, <= 10% at m >= 0.6, every harvest site tried, no errors: **{verdict(ok, f)}** (exact {f["exact"]}, s > 0 {f["s_gt_0"]}, m >= 0.6 {f["m06"]}/{f["tasks"]}, sites all tried {f["sites_all"]})')
fb = by.get("fragments, batch")
if fb and budget:
    full = budget["harvest_seconds_fragments"] >= budget["criterion_i_harvest_seconds"]
    ok = clean(fb) and fb["m06_share"] <= 0.10 and fb["all_sites"]
    note = "" if full else f' **budget-limited: {budget["harvest_seconds_fragments"]} wall-s per task, not the {budget["criterion_i_harvest_seconds"]} s target, so this does not satisfy (i) on the batch even if every number is zero**'
    print(f'- (i) fragment oracle + harvest, batch ({fb["harvest_seconds"]:g} s/task): exact {fb["exact"]}, s > 0 {fb["s_gt_0"]}, m >= 0.6 {fb["m06"]}/{fb["tasks"]}, sites all tried {fb["sites_all"]}: **{verdict(ok, fb)}**.{note}')
e = by.get("e2e, samples")
eb = by.get("e2e, batch")
if e:
    ok = clean(e) and (eb is None or clean(eb))
    complete = e["complete"] and (eb is None or eb["complete"])
    shown = e if complete or not ok else (eb if eb and not eb["complete"] else e)
    guess = f'header top-1 was the true host on {e["guess"]}/{e["tasks"]} samples' + (f' and {eb["guess"]}/{eb["tasks"]} batch tasks' if eb else "")
    print(f'- (ii) e2e (public layout given, true host, donors and fragments hidden): 0 exact and 0 s > 0: **{verdict(ok, {**shown, "complete": complete})}** (samples: exact {e["exact"]}, s > 0 {e["s_gt_0"]}' + (f'; batch exact {eb["exact"]}, s > 0 {eb["s_gt_0"]}' if eb else "") + f'). {guess}: with a wrong host an exact match is out of reach, so read this reading together with that rate. Not a template-matching lifter.')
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
    traps = sum(t.get("rejections", {}).get("ud2_trap", 0) for t in r.get("tiers", {}).values())
    print(f"  - ud2_trap rejections: {traps}")
    sim = r.get("similarity", {})
    for k in ("fragoracle_best_m", "fragoracle_best_mnemonic", "fragoracle_min_unaligned", "resample_best_m"):
        if k in sim:
            print(f"  - {k}: {json.dumps(sim[k])}")
print()
if budget:
    print("## Phase 4 budget\n")
    print(f'- {budget["batch_tasks"]} batch tasks, {budget["workers"]} workers, target {budget["target_hours"]} h: harvest {budget["harvest_seconds_fragments"]} wall-s per task (fragments) and {budget["harvest_seconds_e2e"]} (e2e), against {budget["criterion_i_harvest_seconds"]} in criterion (i). The unit is wall-clock seconds per task per worker; the derivation assumes {budget["attack_fixed_seconds_assumed"]} s of non-harvest work per attack per task, compare with the `seconds` fields in the raw reports.')
print()
print("## Exact commands\n")
print("Every command, with its timestamp, is in the `phase-N-*.log` files next to this summary. Reports: `*-report.json` (generation), `fragments-*.json`, `invert-samples.json`, `e2e-*.json` (attacks), `header-*.json`, `helpers-samples.json`.")
PY
  say "wrote $OUT/summary.md"
}

positive_int() {  # positive_int NAME VALUE
  case "$2" in ''|*[!0-9]*|0|0[0-9]*) echo "$1 must be a positive integer (got '$2')" >&2; exit 2 ;; esac
}

validate() {
  positive_int WORKERS "$WORKERS"
  positive_int PHASE4_HOURS "$PHASE4_HOURS"
  positive_int HARVEST_SECONDS "$HARVEST_SECONDS"
  [ -z "${HARVEST4:-}" ] || positive_int HARVEST4 "$HARVEST4"
}

preflight() {
  [ "$DRY" = 1 ] && return 0
  [ "$(uname -s)" = Linux ] && [ "$(uname -m)" = x86_64 ] || { echo "needs a native x86-64 Linux box (found $(uname -s) $(uname -m))" >&2; exit 1; }
  local cores
  cores=$(nproc)
  [ "$WORKERS" -le "$cores" ] || { echo "WORKERS=$WORKERS exceeds the $cores cores here: the harvest budget is wall-clock time per worker" >&2; exit 1; }
  for tool in bwrap prlimit uv; do
    command -v "$tool" >/dev/null || { echo "$tool not found" >&2; exit 1; }
  done
  mkdir -p "$OUT"
  local sha
  sha=$(git rev-parse HEAD)
  if [ -e "$OUT/commit" ] && [ "$(cat "$OUT/commit")" != "$sha" ]; then
    echo "$OUT holds state from commit $(cat "$OUT/commit"), this is $sha: remove $OUT to start over" >&2
    exit 1
  fi
  echo "$sha" > "$OUT/commit"
  uv sync --frozen
  ./toolchain/fetch.sh
  # one real sandboxed compile now, so a denied user namespace or a missing limit fails in seconds, not mid-phase
  uv run python - <<'PY'
from kober.taskgen.toolchain import Toolchain
obj = Toolchain().compile("int f(int x) { return x + 1; }", "O2", "")
assert obj, "the sandboxed compile of a trivial function failed"
print("preflight: sandboxed compile ok,", len(obj), "byte object")
PY
}

validate
if [ "$SUMMARY_ONLY" = 1 ]; then
  [ -d "$OUT" ] || { echo "no $OUT to summarise" >&2; exit 1; }
  summary
  exit 0
fi
preflight
W=$WORKERS
p1=$(awk -v w="$W" -v c="$GEN_CPU_PER_TASK" 'BEGIN { print int(2 * 32 * c / w) }')
p2=$(awk -v w="$W" -v f="$ATTACK_FIXED_CPU" -v h="$HARVEST_SECONDS" 'BEGIN { print int(32 * 3 * (f + h) / w) }')
p3=$(awk -v w="$W" -v c="$GEN_CPU_PER_TASK" -v n="$NOMINAL_BATCH" 'BEGIN { print int(n * c / w) }')
read -r hf he <<< "$(phase4_harvests "$NOMINAL_BATCH")"
p4=$(awk -v w="$W" -v f="$ATTACK_FIXED_CPU" -v n="$NOMINAL_BATCH" -v a="$hf" -v b="$he" 'BEGIN { print int(n * (2 * f + a + b) / w) }')
echo "WORKERS=$W; estimates are upper-bound assumptions (generation ${GEN_CPU_PER_TASK} s per task and worker; attacks use their whole harvest budget plus ${ATTACK_FIXED_CPU} s), not measurements"
phase 1 "regenerate the 32 samples into $SAMPLES, then the determinism recheck (4 workers)" "about $(hours "$p1") h (2 x 32 tasks)" phase1
phase 2 "attacks on the samples: fragments, invert, e2e (harvest ${HARVEST_SECONDS} s), header, helpers" "up to about $(hours "$p2") h (32 tasks x 3 attacks)" phase2
phase 3 "generate the 128-task batch (hotkeys 4-19) into $BATCH" "about $(hours "$p3") h (128 tasks; rejected attempts may add more)" phase3
phase 4 "attacks on the batch: fragments (${hf} s harvest) and e2e (${he} s), header" "about $(hours "$p4") h (budgets derived from PHASE4_HOURS=$PHASE4_HOURS)" phase4
echo "total estimate: about $(hours $((p1 + p2 + p3 + p4))) h"
LOG=${LOG:-/dev/null}
summary
