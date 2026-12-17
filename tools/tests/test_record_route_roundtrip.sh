#!/usr/bin/env bash
# Round trip of the pad route recorder (heavy, runs the game; not part of pytest). Records the challenge route headless
# (its own GT_PAD script plays the part of the player), converts the recording into rt_challenge.pad, then:
#   1. sabotage: deletes the press that opens the block page; `check` must FAIL (the block page never loads),
#   2. the converted route as is: `check` must pass in every gate mode.
# Usage, from the repo root of a built tree: tools/tests/test_record_route_roundtrip.sh
set -uo pipefail
out=recomp/analysis/recordings; mkdir -p "$out"
rec="$out/rt_challenge.txt"; save=$(mktemp -d -p recomp/analysis)
GT_NO_MODS=1 GT_PAD_RECORD="$rec" GT_PAD_RECORD_ALLOW_SCRIPT=1 GT_FIXED_CLOCK=1700000000 GT_SAVEDATA_DIR="$save" \
  GT_FRAME_DUMP= GT_PAD_EXIT_AFTER=600 tools/pad_route.sh challenge 1800 "$out/rt_challenge_run" --decomp off > /dev/null 2>&1
grep -q 'script done' "$out/rt_challenge_run/run.log" || { echo "FAIL: the recording run did not finish"; exit 1; }
.venv/bin/python -m tools.pad_record convert "$rec" --name rt_challenge || exit 1
route=config/pad_routes/rt_challenge.pad; cp "$route" "$out/rt_challenge.pad.orig"
# sabotage: drop every press of the line that waits for the block map (0x1ce62e80), so the block page never opens
sed -i -E 's/^(WAIT:seek=0x1ce62e80[^,]*,).*/\1/' "$route"
if .venv/bin/python -m tools.pad_record check rt_challenge; then echo "FAIL: the sabotaged route passed the check"; rm -f "$route"; exit 1; fi
echo "sabotage detected"
cp "$out/rt_challenge.pad.orig" "$route"
.venv/bin/python -m tools.pad_record check rt_challenge; rc=$?
rm -f "$route"   # a test route, never committed
[ $rc -eq 0 ] && echo "ROUND TRIP OK" || echo "FAIL: the converted route does not replay"
exit $rc
