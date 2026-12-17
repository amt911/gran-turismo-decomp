#!/usr/bin/env bash
# Dumps the game's textures into a PPSSPP 1.20.4 texture pack folder, unattended (spec
# docs/superpowers/specs/2026-12-11-texture-dump-design.md): first every texture GT.VOL's files hold, named without
# playing (gt_native --texture-extract: cars, wheels, courses, menus), then what only the running game has (car paint,
# pictures it builds) through a garage tour with a save that owns every car (GT_TEXTURE_DUMP).
#   tools/texture_dump.sh <save dir> <out dir> [cars per run, default 80]
# <save dir> is a GAMEDAT save folder (with SFOPARAM.BIN) owning every car, e.g. game_files/UCES01245-GAMEDAT-todos-los-coches.
# The tour is split into runs of whole makers (tools/texture_dump_route.py); each boots afresh, and its frames are
# checked: every car's view must be on screen (the route is open loop). A run out of step is played once more with
# slower timings. Done runs are skipped when the script is run again, and the pack keeps what earlier runs wrote.
# Output: <out dir>/pack/ (the PNGs and textures.ini: game-derived, never commit them), <out dir>/runs/<run>/run.log.
set -euo pipefail
cd "$(dirname "$0")/.."
[ $# -ge 2 ] || { sed -n 2,9p "$0" >&2; exit 2; }
save=$1 out=$2 per=${3:-80}
[ -f "$save/SFOPARAM.BIN" ] || { echo "no save at $save (SFOPARAM.BIN missing)" >&2; exit 2; }
[ -x build/gt_native ] || { echo "build/gt_native is missing: build first (docs/COMPILAR.md)" >&2; exit 2; }
out=$(realpath -m "$out")
mkdir -p "$out/routes" "$out/runs" "$out/pack"
# Textures straight from the files: <out dir>/pack/<GT.VOL path>/, listed under [hashes]. The tour then skips them.
tools/gtvol_extract.sh recomp/analysis/gtvol/files
build/gt_native --texture-extract recomp/analysis/gtvol/files "$out/pack"
.venv/bin/python -m tools.texture_dump_route --out "$out/routes" --cars-per-run "$per"

# play <route> <run dir>: one run from boot, the pack shared by all runs.
play() {
  local route=$1 run=$2
  rm -rf "$run" && mkdir -p "$run/save/UCES01245-GAMEDAT"
  cp -r "$save/." "$run/save/UCES01245-GAMEDAT/"
  GT_SAVEDATA_DIR="$run/save" GT_TEXTURE_DUMP="$out/pack" GT_FRAME_EVERY=30 LCS_UNCAPPED=1 GT_PAD_EXIT_AFTER=300 \
    tools/pad_route.sh "$route" 1800 "$run" --decomp off
  .venv/bin/python -m tools.texture_dump_route --check "$run" --route "$route"
}

failed=0
for route in "$out"/routes/run*.pad; do
  name=$(basename "$route" .pad)
  run="$out/runs/$name"
  if [ -f "$run/ok" ]; then echo "$name: done before"; continue; fi
  if play "$route" "$run" || {
       range=${name#*_makers}; first=$((10#${range%-*})); last=$((10#${range#*-} + 1))
       echo "$name: out of step, once more with slower timings (the first try is kept in $run.try1)"
       rm -rf "$run.try1" && mv "$run" "$run.try1"
       .venv/bin/python -m tools.texture_dump_route --out "$out/routes/$name.slow" --from "$first" --to "$last" \
         --view 420 --back 260 --folder 320 --move 45 > /dev/null
       play "$out/routes/$name.slow" "$run"
     }; then
    touch "$run/ok"
    rm -rf "$run/frames"  # about 500 MB a run; kept only for a run that failed
  else
    failed=$((failed + 1))
  fi
done
# Pictures dumped under several names (a hidden part of the texture kept changing) become one PNG plus aliases.
.venv/bin/python -m tools.texture_pack_dedupe "$out/pack"
# The pack stays grouped by section (user, 2026-12-11): what only the running game has goes to garaje/.
.venv/bin/python -m tools.texture_pack_folder "$out/pack" garaje
echo "$(find "$out/pack" -mindepth 2 -name '*.png' -not -path '*/vram/*' -not -path '*/garaje/*' | wc -l)" \
  "textures from GT.VOL and $(find "$out/pack/garaje" -name '*.png' | wc -l) from the running game (garaje/)" \
  "in $out/pack ($(find "$out/pack/vram" -name '*.png' 2>/dev/null | wc -l) more in vram/)"
[ "$failed" = 0 ] || { echo "$failed runs out of step: see their frames and run.log, then run this again" >&2; exit 1; }
