#!/usr/bin/env bash
# The package for players: tools/package.sh OUT [JOBS] → OUT/turismo-pc-VERSION-linux-x86_64/ and its .tar.gz. What is committed is what is built.
# Needs podman and `tools/setup.sh`; about 4 GB of memory. The container goes in gt-heavy.slice by itself (AGENTS.md); what calls it should be there too.
set -euo pipefail
REPO="$(cd "$(dirname "$0")/.." && pwd)"; cd "$REPO"
out=$(mkdir -p "${1:?usage: tools/package.sh OUT [JOBS]}" && cd "$1" && pwd) jobs=${2:-4}
version=$(head -1 config/app_version.txt) name="turismo-pc-$(head -1 config/app_version.txt)-linux-x86_64"
[ ! -e "$out/$name" ] || { echo "$out/$name is there already: move it away first" >&2; exit 1; }
grep -q "gt-heavy" /proc/self/cgroup || echo "warning: outside gt-heavy.slice, so without a limit of memory" >&2
in=$(mktemp -d); trap 'rm -rf "${in:?}"' EXIT
git archive --format=tar -o "$in/source.tar" HEAD
podman build --isolation=chroot -q -t turismo-builder tools/package
podman run --rm --cgroup-parent=gt-heavy.slice --network=none -v "$in/source.tar:/in/source.tar:ro" -v "$(readlink -f tools/src):/in/src:ro" -v "$out:/out" -v "$REPO/tools/package/build.sh:/build.sh:ro" turismo-builder bash /build.sh "$version" "$jobs"
.venv/bin/python -m tools.package_check "$out/$name"
tar -C "$out" --sort=name --owner=0 --group=0 --numeric-owner --mtime="$(git log -1 --format=%cI)" -czf "$out/$name.tar.gz" "$name"

# The same folder as one file that is opened with a double click. Both programs are pinned; no network is used.
app="$in/app"; cp -a "$out/$name" "$app"
cp tools/package/turismo-pc.desktop tools/package/turismo-pc.png "$app/"; ln -s turismo-pc "$app/AppRun"; ln -s turismo-pc.png "$app/.DirIcon"
.venv/bin/python -m tools.package_check "$app"
ARCH=x86_64 tools/src/appimage/appimagetool-x86_64.AppImage --appimage-extract-and-run --no-appstream --runtime-file tools/src/appimage/runtime-x86_64 "$app" "$out/Turismo_PC-$version-x86_64.AppImage" > "$in/appimage.log" 2>&1 || { tail -20 "$in/appimage.log" >&2; exit 1; }
ls -l "$out/$name.tar.gz" "$out/Turismo_PC-$version-x86_64.AppImage"
