#!/usr/bin/env bash
# The package for players: tools/package.sh OUT [JOBS] → OUT/turismo-pc-VERSION-linux-x86_64/ and its .tar.gz. What is committed is what is built.
# Needs podman and `tools/setup.sh`; about 4 GB of memory. Run it inside the memory cgroup (AGENTS.md): the container stays in the one that calls it.
set -euo pipefail
REPO="$(cd "$(dirname "$0")/.." && pwd)"; cd "$REPO"
out=$(mkdir -p "${1:?usage: tools/package.sh OUT [JOBS]}" && cd "$1" && pwd) jobs=${2:-4}
version=$(head -1 config/app_version.txt) name="turismo-pc-$(head -1 config/app_version.txt)-linux-x86_64"
[ ! -e "$out/$name" ] || { echo "$out/$name is there already: move it away first" >&2; exit 1; }
grep -q "gt-heavy" /proc/self/cgroup || echo "warning: outside gt-heavy.slice, so without a limit of memory" >&2
in=$(mktemp -d); trap 'rm -rf "${in:?}"' EXIT
git archive --format=tar -o "$in/source.tar" HEAD
podman build --isolation=chroot -q -t turismo-builder tools/package
podman run --rm --cgroups=disabled --network=none -v "$in/source.tar:/in/source.tar:ro" -v "$(readlink -f tools/src):/in/src:ro" -v "$out:/out" -v "$REPO/tools/package/build.sh:/build.sh:ro" turismo-builder bash /build.sh "$version" "$jobs"
.venv/bin/python -m tools.package_check "$out/$name"
tar -C "$out" --sort=name --owner=0 --group=0 --numeric-owner --mtime="$(git log -1 --format=%cI)" -czf "$out/$name.tar.gz" "$name"
ls -l "$out/$name.tar.gz"
