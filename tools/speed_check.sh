#!/usr/bin/env bash
# Whether the played game stalls: two routes in Seoul without a limit of speed, and the time of every picture of the race (tools/slow_pictures.py).
#
# Usage: tools/speed_check.sh BUILD_DIR OUT_DIR [LIMIT_MS]      (two to three minutes; BUILD_DIR/gt_play; default 33.4 ms, two pictures of 60 a second)
#   perf_seoul        driving, twice: a picture that is slow in both runs is the game's, not the computer's.
#   perf_seoul_stand  the car stays at the start and some 9,000 textures come in: what is kept must be let go, or the run never ends.
# For a change of what draws. Nothing else heavy may run at the same time. The first run after the shaders change warms the driver's cache: run it twice.
# Exit code: 0 no stalls, 1 some picture is too slow, 2 a run failed or did not arrive. OUT_DIR keeps the logs; it stays out of git.
set -u
build=$(realpath "${1:?build dir}") out=$(mkdir -p "${2:?output dir}" && realpath "$2") limit=${3:-33.4}
cd "$(dirname "$0")/.." || exit 2
[ -x "$build/gt_play" ] || { echo "speed_check: no $build/gt_play" >&2; exit 2; }
printf '[Rendering]\nBackend=Vulkan\nNativeGE=true\n' > "$out/settings.ini"
python=$(command -v .venv/bin/python || echo python3)

play() {  # ROUTE RUN: both routes start a new game, so the save starts empty
  local dir="$out/$1.$2"
  rm -rf "${dir:?}"; mkdir -p "$dir/save"
  SDL_VIDEODRIVER=offscreen SDL_AUDIODRIVER=dummy PSPRECOMP_CONFIG="$out/settings.ini" GT_SAVEDATA_DIR="$dir/save" GT_NO_MODS=1 GT_FIXED_CLOCK=1796320055 \
    LCS_UNCAPPED=1 GT_FRAME_LOG="$dir/pictures" GT_PAD_EXIT_AFTER=300 GT_PAD_FILE="config/pad_routes/$1.pad" \
    timeout 150 "$build/gt_play" --max-seconds 1500 > "$dir/log" 2>&1 || echo "$1.$2: gt_play ended with $?"
}

status=0
check() { "$python" -m tools.slow_pictures "$@" --limit "$limit" --reaches 26000 || { local rc=$?; [ $rc -le $status ] || status=$rc; }; }
play perf_seoul 1; play perf_seoul 2; play perf_seoul_stand 1
echo "== driving"; check "$out/perf_seoul.1/pictures" "$out/perf_seoul.2/pictures"
echo "== standing"; check "$out/perf_seoul_stand.1/pictures"
exit $status
