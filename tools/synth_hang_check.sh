#!/usr/bin/env bash
# Sabotage check of the per-case timeout of the synthetic gate (spec 2026-12-21-synth-small-gate-features-design.md B3).
# Runs one installed function's synthetic cases with GT_SYNTH_FAULT (a case's original or decompiled run spins forever) and
# asserts what the timeout must do. Each assertion fails without the feature (GT_SYNTH_RESUME=off is the proof).
#   tools/synth_hang_check.sh [ADDRESS]      default 0x088EFD54 (new_batch_main_220), a function that compares in the dealer scene
set -u
cd "$(dirname "$0")/.."
addr="${1:-0x088EFD54}"
bare="${addr#0x}"
tag="hang$$"
fail=0
run() {  # run NAME FAULT [ENV=VAL...]
    local name=$1 fault=$2; shift 2
    env GT_SYNTH_FAULT="$fault" "$@" .venv/bin/python -m tools.decomp_gate synth "${tag}$name" --only "$addr" > "/tmp/${tag}$name.out" 2>&1
}
show() { grep -A6 "@0x${bare}" "$(log "$1")" | head -8; }  # show NAME: the function's report lines
expect() {  # expect WHAT PATTERN FILE
    if grep -Eq "$2" "$3"; then echo "ok: $1"; else echo "FAIL: $1 (no match for $2)"; fail=1; fi
}
log() { echo "recomp/analysis/gt_diff_${tag}$1_dealer.log"; }

cores() { coredumpctl list --no-pager --since "$1" 2>/dev/null | grep -c "$PWD/build/gt_native"; }
since="$(date '+%F %T')"
# the cases are independent runs of about 50 s each: all at once (tools.decomp_gate's heavy slots cap how many really run)
run a "$addr:dec:3" &
run c "$addr:orig:3" &
run d "$addr:slow:3" &
run e "$addr:crash:3" &
run b "$addr:orig:3" GT_SYNTH_RESUME=off &
wait

echo "== (a) decompiled run hangs on case 3 where the original returned: a mismatch, exit 2"
show a
expect "mismatch reported" "mismatched [1-9]" "$(log a)"
expect "hung line" "hung cases: 1 \(original 0, decompiled 1\)" "$(log a)"
expect "reason" "decompiled run hung where the original returned" "$(log a)"
route_rc="$(cat "recomp/analysis/gt_diff_${tag}a_dealer.exit" 2>/dev/null)"  # the gate's own exit is 1; the route's is 2 (mismatches)
[ "$route_rc" = 2 ] && echo "ok: route exit 2" || { echo "FAIL: route exit $route_rc"; fail=1; }

echo "== (c) the original hangs on case 3: the other cases compare, none mismatches"
show c
expect "hung line" "hung cases: 1 \(original 1, decompiled 0\)" "$(log c)"
expect "no mismatch" "mismatched 0, not comparable" "$(log c)"
expect "compared > 0" "compared [1-9]" "$(log c)"
expect "reason" "original hung \(case 3\)|not comparable" "$(log c)"

echo "== (d) slow but finishing: the original takes 0.4 s, the decompiled run 4 s (over 3 s, under 20 x 0.4 s): equal, no hang"
show d
expect "no hung line" "mismatched 0, not comparable" "$(log d)"
if grep -q "hung cases" "$(log d)"; then echo "FAIL: a slow body was counted as hung"; fail=1; else echo "ok: not counted as hung"; fi
expect "compared > 0" "compared [1-9]" "$(log d)"

echo "== (e) the decompiled run crashes on case 3 where the original returned: a mismatch, the other cases still compare, no core dump"
show e
expect "mismatch reported" "mismatched 1, not comparable" "$(log e)"
expect "the other cases compared" "compared ([2-9]|[1-9][0-9])," "$(log e)"
expect "reason" "decompiled run crashed \(signal 7\) where the original returned" "$(log e)"
sleep 2
if command -v coredumpctl > /dev/null; then
    [ "$(cores "$since")" = 0 ] && echo "ok: no core dump" || { echo "FAIL: the crash was dumped (a dump slower than the case limit reads as a hang)"; fail=1; }
fi

echo "== (b) GT_SYNTH_RESUME=off: the whole function hangs, as before the feature"
show b
expect "whole function hung" "synthetic: hung \(killed after" "$(log b)"
expect "nothing compared" "compared 0," "$(log b)"
rm -f /tmp/${tag}*.out
exit $fail
