#!/usr/bin/env bash
# Record a pad route while you play (spec docs/superpowers/specs/2026-11-30-pad-route-recorder-design.md § 4).
#   tools/record_route.sh NAME [--save]
# Starts build/gt_play with the original code (--decomp off), no mods, a fixed game clock and a fresh save directory:
# empty (the game boots new), or with --save a fresh copy of your save in game_files/ (the route is then save_NAME).
# Play, then close the game window. The recording is converted into config/pad_routes/[save_]NAME.pad and checked in
# every gate mode; the next step it prints (reach) says whether the route is worth wiring into the gates.
set -uo pipefail
name=${1:?usage: tools/record_route.sh NAME [--save]}; save=${2:-}
stamp=$(date +%Y%m%d-%H%M%S); dir=recomp/analysis/recordings; mkdir -p "$dir"
rec="$dir/$name-$stamp.txt"; savedir="$dir/$name-$stamp-save"; mods=$(mktemp -d)
mkdir -p "$savedir"
if [ "$save" = "--save" ]; then cp -rL game_files/UCES01245-GAMEDAT "$savedir/" || exit 1; fi
unset GT_PAD GT_PAD_FILE
echo "Recording to $rec. Play, then close the window."
GT_NO_MODS=1 GT_MODS_DIR="$mods" GT_FIXED_CLOCK=$(date +%s) GT_PAD_RECORD="$rec" GT_SAVEDATA_DIR="$savedir" \
  build/gt_play --decomp off
rmdir "$mods" 2>/dev/null
args=(convert "$rec" --name "$name"); [ "$save" = "--save" ] && args+=(--save)
.venv/bin/python -m tools.pad_record "${args[@]}" || exit 1
route=$name; [ "$save" = "--save" ] && route=save_$name
echo "Saved config/pad_routes/$route.pad. Now checking that it replays the same in every gate mode: this takes"
echo "several minutes and prints nothing until the end. Do not press Ctrl+C (closing the terminal is fine: the route is"
echo "already saved and the check can be run later with: .venv/bin/python -m tools.pad_record check $route)."
.venv/bin/python -m tools.pad_record check "$route" && echo "OK: the route replays. Next: .venv/bin/python -m tools.pad_record reach $route" \
  || echo "The route does not replay the same (see above): play it again, or look at the first divergence"
