#!/usr/bin/env bash
# Proves that the textures extracted from GT.VOL (gt_native --texture-extract) carry the names and pixels the running
# game gives them (spec docs/superpowers/specs/2026-12-11-texture-dump-design.md, "Textures straight from GT.VOL").
#   tools/texture_extract_check.sh [--sabotage palette|pixels] <dumped pack>
# <dumped pack> is a pack the in-game dump wrote (tools/texture_dump.sh: <out dir>/pack). The script extracts GT.VOL's
# files from the ISO when they are not there yet (tools/gtvol.py), extracts the textures into a fresh pack, and compares
# (tools/texture_extract_compare.py): at least 60 % of the dump's names must come out of the extraction too, and a
# sample of 300 shared pictures must be equal on every texel the dump kept. --sabotage hashes a wrong palette mode or
# flips a bit of every pixel hash (GT_TEXTURE_EXTRACT_SABOTAGE) and must fail.
# Output in recomp/analysis/texture_extract_check/ and recomp/analysis/gtvol/ (game data: never commit them).
set -euo pipefail
cd "$(dirname "$0")/.."
sabotage=
if [ "${1:-}" = --sabotage ]; then sabotage=${2:?palette or pixels}; shift 2; fi
[ $# = 1 ] || { sed -n 2,11p "$0" >&2; exit 2; }
dumped=$1
[ -f "$dumped/textures.ini" ] || { echo "no textures.ini in $dumped" >&2; exit 2; }
[ -x build/gt_native ] || { echo "build/gt_native missing" >&2; exit 2; }
files=recomp/analysis/gtvol/files
tools/gtvol_extract.sh "$files"
out=recomp/analysis/texture_extract_check
rm -rf "$out" && mkdir -p "$out"
env_sab=(); [ -n "$sabotage" ] && env_sab=(GT_TEXTURE_EXTRACT_SABOTAGE="$sabotage")
env "${env_sab[@]}" build/gt_native --texture-extract "$files" "$out/pack" 2> "$out/extract.log" ||
  { cat "$out/extract.log" >&2; exit 2; }
tail -n 3 "$out/extract.log"
.venv/bin/python -m tools.texture_extract_compare "$out/pack" "$dumped"
