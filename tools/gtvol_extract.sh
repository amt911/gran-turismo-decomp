#!/usr/bin/env bash
# Extracts the files of the user's GT.VOL that hold pictures (all but sound and movies) into a folder, for the texture
# extraction (gt_native --texture-extract). GT.VOL is taken from the ISO in game_files/ (verified by tools.extract)
# into recomp/analysis/gtvol/; the volume's key table is read from extracted/EBOOT.elf (tools/gtvol.py).
#   tools/gtvol_extract.sh <out folder>
# A folder already filled is left alone (tools/gtvol.py only writes missing files). Game data: never commit it.
set -euo pipefail
cd "$(dirname "$0")/.."
[ $# = 1 ] || { sed -n 2,6p "$0" >&2; exit 2; }
out=$1
vol=recomp/analysis/gtvol/GT.VOL
[ -f extracted/EBOOT.elf ] || { echo "extracted/EBOOT.elf missing: run .venv/bin/python -m tools.extract" >&2; exit 2; }
if [ ! -f "$vol" ]; then
  iso=$(ls game_files/*.iso 2>/dev/null | head -n 1)
  [ -n "$iso" ] || { echo "no ISO in game_files/" >&2; exit 2; }
  mkdir -p "$(dirname "$vol")"
  7z e -y -o"$(dirname "$vol")" "$iso" PSP_GAME/USRDIR/GT.VOL > /dev/null
fi
.venv/bin/python -m tools.gtvol extract --vol "$vol" --out "$out" --exclude sound_gt/ --exclude carsound/ --exclude movie/
