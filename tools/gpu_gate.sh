#!/usr/bin/env bash
# GPU gate (docs/superpowers/specs/2026-10-12-gpu-ge-backend-design.md): runs gt_play headless on the
# three pad routes with the Vulkan GE backend AND the software rasterizer drawing the same frames, dumps
# the pairs (GT_GPU_DUMP) and compares them with tools/gpu_compare.py.
#
# Usage: tools/gpu_gate.sh BUILD_DIR OUT_DIR [SCALE] [ROUTES]
#   SCALE   InternalScale for the GPU (default 1: the pixel-equality gate; >1 only for speed and visual checks); the GPU frame is box-downsampled to 480x272.
#   ROUTES  space-separated route:seconds (default "race:600 dealer:300 garage:310"); save_* and perf_* routes start
#           from a fresh copy of the user's save (game_files/UCES01245-GAMEDAT), e.g. "perf_tt_newyork:470".
# The race samples mip level 0 like the software reference (see below); GPU_GATE_LOD0=1 forces it on every route, 0 on none.
# The GPU keeps GT's half-pixel temporal jitter here (KeepTemporalJitter=true), as the software reference draws it.
# GPU_GATE_DECOMP=off plays the recompiled code (default on: ours, the only one that can draw without lists).
# GPU_GATE_DIRECT=false draws with the PSP's lists of commands (default: without them, as the game is played).
# OUT_DIR/ROUTE.draws says what the card got for each picture (host/draw_log.hpp): two builds that draw the same leave the same file.
# Exit code: 0 every route passes, 1 some route fails, 2 a run or the setup failed.
# The dumps are game output: OUT_DIR must stay out of git (use recomp/analysis/gpu/...).
# SDL_VIDEODRIVER=dummy: with "offscreen" SDL gives a window that Vulkan presents to, and no picture comes back to be compared.
# One route at a time, each inside the memory cgroup and the shared heavy-job lock.
# To play the routes at the same time, call it once for each with its own OUT_DIR and its own GPU_GATE_LOCK.
set -u
export GT_NO_MODS=1  # verification runs never load mods (a mods/ dir next to gt_play would change what is measured)
build=${1:?build dir}
out=${2:?output dir}
scale=${3:-1}
routes=${4:-"race:600 dealer:300 garage:310"}
repo=$(cd "$(dirname "$0")/.." && pwd)
cd "$repo" || exit 2
[ -x "$build/gt_play" ] || { echo "gpu_gate: no $build/gt_play" >&2; exit 2; }
mkdir -p "$out"
ini="$out/gt_play.ini"
cat > "$ini" <<EOF
[Rendering]
Backend=Vulkan
NativeGE=true
InternalResolutionMode=Scale
InternalScale=$scale
KeepTemporalJitter=true
Direct=${GPU_GATE_DIRECT:-true}
EOF
# Mip level 0 (TextureLodBias=-8): the software reference never applies the automatic mip level (docs/FINDINGS.md), so
# every race frame failed on distant textures and the race checked nothing else. The race samples level 0 by default
# (923/923 frames pass, 2026-10-19), comparing everything but the level choice; the dealer and garage keep the real
# levels (they pass with them, patch 0043). GPU_GATE_LOD0=1 forces level 0 on every route, GPU_GATE_LOD0=0 on none.
route_ini() {  # $1 route -> the run's ini path
  local file="$out/$1.ini"
  cp "$ini" "$file"
  case "${GPU_GATE_LOD0:-race}" in
    0) ;;
    race) [ "$1" = race ] && echo "TextureLodBias=-8" >> "$file" ;;
    *) echo "TextureLodBias=-8" >> "$file" ;;
  esac
  echo "$file"
}
status=0
for entry in $routes; do
  route=${entry%:*}; seconds=${entry#*:}
  pad=$(grep -v '^#' "config/pad_routes/$route.pad") || { echo "gpu_gate: no pad route $route" >&2; exit 2; }
  # A fresh save for every run: gt_play keeps saves in build/savedata/ otherwise, and a save another run
  # changed (Options, a bought car) makes the route's presses land on other screens.
  rm -rf "${out:?}/$route" "${out:?}/$route-diff" "${out:?}/$route-savedata"
  mkdir -p "$out/$route-savedata"
  # Routes that start from the user's save (save_*, and perf_* like perf_tt_newyork) get a fresh copy of it.
  case $route in save_*|perf_*) cp -r game_files/UCES01245-GAMEDAT "$out/$route-savedata/" || exit 2 ;; esac
  flock "${GPU_GATE_LOCK:-/tmp/claude-1000/gt-heavy.lock}" systemd-run --user --scope --quiet -p MemoryHigh=11G -p MemoryMax=12G \
    -p MemorySwapMax=0 -- env SDL_VIDEODRIVER=dummy PSPRECOMP_CONFIG="$(route_ini "$route")" \
    GT_SAVEDATA_DIR="$out/$route-savedata" PSPRECOMP_GE_GPU_DUAL=1 GT_FRAMESKIP=0 GT_GPU_NO_DROP=1 GT_PAD="$pad" GT_GPU_DUMP="$out/$route" \
    GT_DRAW_LOG="$out/$route.draws" \
    GT_FRAME_EVERY="${GT_FRAME_EVERY:-30}" timeout $((seconds + 300)) "$build/gt_play" --max-seconds "$seconds" --decomp "${GPU_GATE_DECOMP:-on}" \
    > "$out/$route.log" 2>&1
  rc=$?
  if [ $rc -ne 0 ]; then echo "gpu_gate: $route run exited $rc (log $out/$route.log)" >&2; status=2; continue; fi
  if [ "${GPU_GATE_DIRECT:-true}${GPU_GATE_DECOMP:-on}" = trueon ] && ! grep -aq "the first picture without a list" "$out/$route.log"; then
    echo "gpu_gate: $route was to be drawn without lists and was not (log $out/$route.log)" >&2; status=2; continue
  fi
  echo "== $route"
  .venv/bin/python -m tools.gpu_compare "$out/$route" --report "$out/$route.txt" --diff-dir "$out/$route-diff"
  rc=$?
  [ $rc -eq 2 ] && status=2
  [ $rc -eq 1 ] && [ $status -eq 0 ] && status=1
done
exit $status
