#!/usr/bin/env bash
# The package for players: tools/package.sh OUT [JOBS] [ISO] → OUT/turismo-pc-VERSION-linux-x86_64/ and its .tar.gz. What is committed is what is built.
# With the ISO of the game (what is given to players), three routes are played first to see what the game uses most: the package has only the order that comes of it.
# Needs podman and `tools/setup.sh`; about 4 GB of memory. The container goes in gt-heavy.slice by itself (AGENTS.md); what calls it should be there too.
set -euo pipefail
REPO="$(cd "$(dirname "$0")/.." && pwd)"; cd "$REPO"
out=$(mkdir -p "${1:?usage: tools/package.sh OUT [JOBS] [ISO]}" && cd "$1" && pwd) jobs=${2:-4} iso=${3:+$(realpath "$3")} plays=()
version=$(head -1 config/app_version.txt) name="turismo-pc-$(head -1 config/app_version.txt)-linux-x86_64"
[ ! -e "$out/$name" ] || { echo "$out/$name is there already: move it away first" >&2; exit 1; }
grep -q "gt-heavy" /proc/self/cgroup || echo "warning: outside gt-heavy.slice, so without a limit of memory" >&2
in=$(mktemp -d); trap 'rm -rf "${in:?}"' EXIT
git archive --format=tar -o "$in/source.tar" HEAD
podman build --isolation=chroot -q -t turismo-builder tools/package
container() { # STAGE
  podman run --rm --cgroup-parent=gt-heavy.slice --network=none -v "$in/source.tar:/in/source.tar:ro" -v "$(readlink -f tools/src):/in/src:ro" -v "$out:/out" -v "$REPO/tools/package/build.sh:/build.sh:ro" turismo-builder bash /build.sh "$version" "$jobs" "$1"
}
guide=
if [ -n "$iso" ]; then  # the program is compiled twice: the first one counts what a game uses most, and the second is ordered by that
  rm -rf "${out:?}/counts"; container count
  for route in race perf_seoul garage; do
    play="$in/play-$route"; mkdir -p "$play/save"; printf '[Rendering]\nBackend=Vulkan\nNativeGE=true\nInternalScale=2\n' > "$play/settings.ini"
    env SDL_VIDEODRIVER=offscreen SDL_AUDIODRIVER=dummy XDG_DATA_HOME="$play/data" PSPRECOMP_CONFIG="$play/settings.ini" GT_SAVEDATA_DIR="$play/save" GT_NO_MODS=1 \
      GT_FONT_DIR="$REPO/tools/src/ppsspp-fonts/assets/flash0/font" GT_FIXED_CLOCK=1796320055 LCS_UNCAPPED=1 GT_PAD_EXIT_AFTER=6000 GT_PAD_FILE="$REPO/config/pad_routes/$route.pad" \
      LLVM_PROFILE_FILE="$out/counts/$route.profraw" timeout 600 "$out/counts/gt_play" --game "$iso" --max-seconds 900 > "$play/log" 2>&1 &
    plays+=($!)
  done
  for play in "${plays[@]}"; do wait "$play" || { tail -3 "$in"/play-*/log >&2; echo "package: a play that counts failed" >&2; exit 1; }; done
  guide=guided
else echo "warning: no ISO given, so the program is not ordered by what a game uses: about an eighth slower" >&2; fi
container "${guide:-plain}"
.venv/bin/python -m tools.package_check "$out/$name"
tar -C "$out" --sort=name --owner=0 --group=0 --numeric-owner --mtime="$(git log -1 --format=%cI)" -czf "$out/$name.tar.gz" "$name"

# The same folder as one file that is opened with a double click. Both programs are pinned; no network is used.
app="$in/app"; cp -a "$out/$name" "$app"
cp tools/package/turismo-pc.desktop tools/package/turismo-pc.png "$app/"; ln -s turismo-pc "$app/AppRun"; ln -s turismo-pc.png "$app/.DirIcon"
.venv/bin/python -m tools.package_check "$app"
ARCH=x86_64 tools/src/appimage/appimagetool-x86_64.AppImage --appimage-extract-and-run --no-appstream --runtime-file tools/src/appimage/runtime-x86_64 "$app" "$out/Turismo_PC-$version-x86_64.AppImage" > "$in/appimage.log" 2>&1 || { tail -20 "$in/appimage.log" >&2; exit 1; }
ls -l "$out/$name.tar.gz" "$out/Turismo_PC-$version-x86_64.AppImage"
