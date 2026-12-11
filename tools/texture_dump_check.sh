#!/usr/bin/env bash
# Proves that GT_TEXTURE_DUMP names textures as PPSSPP 1.20.4 does (spec docs/superpowers/specs/2026-12-11-texture-dump-design.md).
# Boots the user's ISO in PPSSPP (PPSSPPSDL under xvfb-run, OpenGL, a config of its own inside the output folder,
# never the user's) with texture saving on, and build/gt_native with GT_TEXTURE_DUMP for the same time, without pad
# input (logos, intro movie, title screen), then compares the file names.
#   tools/texture_dump_check.sh [--sabotage] [SECONDS, default 90]
# A texture's name depends on its bytes, and some bytes legitimately differ between the two (glyphs our font HLE
# antialiases differently, a picture PPSSPP hashed while the game was still loading it), so names are only compared for
# textures whose pictures are identical: for each PPSSPP picture with a twin of ours (same palette/size key, same
# pixels), the two names must be equal. Passes when at least one such twin exists and every twin has PPSSPP's name;
# --sabotage flips one bit of every hash of ours (GT_TEXTURE_DUMP_SABOTAGE) and must fail. PPSSPP's 512x512
# direct-colour pictures (key 00000909, the intro movie's frames in a boot) are left out. The PPSSPP dump is kept and
# reused for the same SECONDS. Output in recomp/analysis/texture_dump_check/ (pictures from the game: never commit them).
set -euo pipefail
cd "$(dirname "$0")/.."
sabotage=0
if [ "${1:-}" = --sabotage ]; then sabotage=1; shift; fi
seconds=${1:-90}
out=recomp/analysis/texture_dump_check
iso=$(ls game_files/*.iso 2>/dev/null | head -n 1)
[ -n "$iso" ] || { echo "no ISO in game_files/" >&2; exit 2; }
command -v PPSSPPSDL >/dev/null && command -v xvfb-run >/dev/null || { echo "needs PPSSPPSDL and xvfb-run" >&2; exit 2; }
version=$(PPSSPPSDL --version 2>/dev/null | head -n 1)
[ "$version" = v1.20.4 ] || { echo "PPSSPP $version: the names were read from v1.20.4" >&2; exit 2; }
[ -x build/gt_native ] || { echo "build/gt_native missing" >&2; exit 2; }

# 1. PPSSPP's own dump (kept for the next run with the same SECONDS).
home="$PWD/$out/ppsspp-home"
pack="$home/.config/ppsspp/PSP/TEXTURES/UCES01245"
if [ "$(cat "$out/ppsspp.seconds" 2>/dev/null)" != "$seconds" ]; then
  rm -rf "$home" && mkdir -p "$home/.config/ppsspp/PSP/SYSTEM" "$pack"
  printf '[General]\nFirstRun = False\nCheckForNewVersion = False\n[Graphics]\nGraphicsBackend = 0 (OPENGL)\nReplaceTextures = True\nSaveNewTextures = True\nTexScalingLevel = 1\n' \
    > "$home/.config/ppsspp/PSP/SYSTEM/ppsspp.ini"
  printf '[options]\nversion = 1\nhash = xxh64\nignoreAddress = true\n' > "$pack/textures.ini"
  echo "PPSSPP $version, $seconds s..."
  (cd "$home" && HOME="$home" XDG_CONFIG_HOME="$home/.config" \
    timeout "$seconds" xvfb-run -a -s "-screen 0 1280x720x24" PPSSPPSDL "$OLDPWD/$iso" > "$home/run.log" 2>&1) || true
  echo "$seconds" > "$out/ppsspp.seconds"
fi
ls "$pack/new" 2>/dev/null | sed -n 's/\.png$//p' | sort -u > "$out/ppsspp.all"
grep -v '^0000000000000909' "$out/ppsspp.all" > "$out/ppsspp.names" || true

# 2. Ours, the same time.
ours="$out/gt"
rm -rf "$ours"
echo "gt_native, $seconds s$([ $sabotage = 1 ] && echo ', sabotaged')..."
env_sab=(); [ $sabotage = 1 ] && env_sab=(GT_TEXTURE_DUMP_SABOTAGE=1)
# Uncapped (LCS_UNCAPPED=1): the same wall time takes us at least as far as PPSSPP (past the movie, to the title).
# Like PPSSPP: whole textures (with the texels the game never draws) and movie pictures, as PPSSPP dumps them.
systemd-run --user --scope --quiet --slice=gt-heavy.slice -- env GT_TEXTURE_DUMP="$PWD/$ours" GT_TEXTURE_DUMP_LIKE_PPSSPP=1 LCS_UNCAPPED=1 "${env_sab[@]}" \
  timeout "$((seconds + 60))" build/gt_native --max-seconds "$seconds" --decomp off > "$out/gt.log" 2>&1 || true
find "$ours" -name '*.png' -printf '%f\n' | sed 's/\.png$//' | sort -u > "$out/gt.names"

# 3. Compare: names in common, then every PPSSPP picture against our pictures with the same key.
total=$(wc -l < "$out/ppsspp.names")
common=$(comm -12 "$out/ppsspp.names" "$out/gt.names" | wc -l)
echo "PPSSPP $(wc -l < "$out/ppsspp.all") names ($(( $(wc -l < "$out/ppsspp.all") - total )) movie-sized left out), ours $(wc -l < "$out/gt.names"), same name $common"
twins=0 wrong=0
: > "$out/twins.txt"
while read -r name; do
  key=${name:0:16}
  for mine in $(grep "^$key" "$out/gt.names"); do
    a=$(find "$ours" -name "$mine.png" | head -n 1)
    diff_pixels=$(magick compare -metric AE "$pack/new/$name.png" "$a" null: 2>&1 | cut -d' ' -f1) || true
    [ "$diff_pixels" = 0 ] || continue
    twins=$((twins + 1))
    if [ "$mine" = "$name" ]; then echo "same picture, same name: $name" >> "$out/twins.txt"
    else wrong=$((wrong + 1)); echo "same picture, PPSSPP $name, ours $mine" >> "$out/twins.txt"; fi
    break
  done
done < "$out/ppsspp.names"
echo "identical pictures: $twins, named differently: $wrong ($out/twins.txt)"
if [ "$twins" -gt 0 ] && [ "$wrong" = 0 ]; then
  echo "PASS: identical pictures get PPSSPP's names"
  exit 0
fi
echo "FAIL: $([ "$twins" = 0 ] && echo 'no identical picture to compare' || echo "$wrong identical pictures named differently")"
exit 1
