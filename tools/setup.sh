#!/usr/bin/env bash
# Fetch and build the pinned tools for gran-turismo-decomp.
# Idempotent; writes only under tools/ and .venv/; never uses sudo.
set -euo pipefail

REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SRC="$REPO/tools/src"
BIN="$REPO/tools/bin"
GHIDRA_DIR="$REPO/tools/ghidra"

PSPDECRYPT_URL=https://github.com/John-K/pspdecrypt.git
PSPDECRYPT_REV=c156627db7634d395c380c0a9589130f603307fc
# Recompiler framework: lcs-recomp's copy of PSPRecomp (Linux-tested, carries codegen fixes GT needs).
LCSRECOMP_URL=https://github.com/elmasas/lcs-recomp.git
LCSRECOMP_REV=ab91e87fe38f3efc5e4443069e7ce6b5a43e615b
PATCHES="$REPO/tools/patches/lcs-recomp"
# Vulkan headers for gt_play's GE backend (the system has the loader, not always the headers): the tag
# matching the installed loader, v1.4.357.
VKHEADERS_URL=https://github.com/KhronosGroup/Vulkan-Headers.git
VKHEADERS_REV=354fab82dbd91d2526a41ee4dbfff1012a623798
# PSP font files (PGF) for the sceLibFont HLE, from PPSSPP's repo (the same files its package installs
# in /usr/share/ppsspp/assets/flash0/font), tag v1.20.4; hashes in config/ppsspp_fonts.sha256.
PPSSPP_URL=https://github.com/hrydgard/ppsspp.git
PPSSPP_REV=3a31057b7e44270b4d5cef8c31b6559d51802a3b
# Host UI (cheat device panel, F9 / F10): Barlow (SIL OFL 1.1) from google/fonts and stb_truetype (public domain) from
# nothings/stb, both at a pinned commit and a sha256 (config/ui_assets.sha256), never committed.
UIFONTS_COMMIT=3e5667764ccfea32ce0c3d58a3a4756de890adc1
STB_COMMIT=9600522de53973336fa033a289858a4354cbb04c
# Texture dump (host/texture_dump.cpp): stb_image_write (public domain, same stb commit) writes the PNGs, and xxHash
# v0.8.3 (BSD-2-Clause) gives the XXH32/XXH64 PPSSPP names its texture dumps with; both header-only, never committed.
XXHASH_COMMIT=e626a72bc2321cd320e953a0ccf1584cad60f363
# Overlay and launcher (docs/superpowers/plans/2027-01-01-app-overlay.md): Dear ImGui v1.93.1 (MIT), with its Vulkan backend.
IMGUI_URL=https://github.com/ocornut/imgui.git
IMGUI_REV=1ddd7ee13d12cf2663ca175141e38398fab39711
# The home screen's "choose a file" (host/app/): nativefiledialog-extended v1.4.1 (zlib), through the desktop's portal.
NFD_URL=https://github.com/btzy/nativefiledialog-extended.git
NFD_REV=65b2f070a0fcfee0d453a64e770a217ab0b6ff4f
GHIDRA_URL=https://github.com/NationalSecurityAgency/ghidra/releases/download/Ghidra_12.1.3_build/ghidra_12.1.3_PUBLIC_20260817.zip
GHIDRA_SHA256=93a5d11a9ad510622acaaf908c556a7b9b764d338e78a7567f3689bf5081fd54
GHIDRA_HOME="$GHIDRA_DIR/ghidra_12.1.3_PUBLIC"
ALLEGREX_URL=https://github.com/kotcrab/ghidra-allegrex/releases/download/v21.4/ghidra_12.1.3_PUBLIC_20260825_ghidra-allegrex.zip
ALLEGREX_SHA256=62e829fa9e6ed6f2bd343763fb339a3f8812b02a4e0ed5a9409b14007b408243
# ESBMC (bounded model checker, clang C++ front end) for formal equivalence (tools.equiv,
# docs/superpowers/specs/2026-12-03-formal-equivalence-design.md); chosen over CBMC 6.11.0, whose C++ front end
# (C++11 at most) cannot parse the system's libstdc++ headers (docs/FINDINGS.md).
ESBMC_URL=https://github.com/esbmc/esbmc/releases/download/v8.8/esbmc-linux.zip
ESBMC_SHA256=6ca6ea531ce680924145fd3058fc3a22a8485153dea0ccd7e4a213cf59da230a
ESBMC_DIR="$REPO/tools/esbmc"

with_ghidra=0
with_equiv=0
with_android=0
for arg in "$@"; do
  case "$arg" in
    --with-ghidra) with_ghidra=1 ;;
    --with-equiv) with_equiv=1 ;;
    --with-android) with_android=1 ;;
    -h|--help) echo "usage: tools/setup.sh [--with-ghidra] [--with-equiv] [--with-android]"; exit 0 ;;
    *) echo "unknown option: $arg" >&2; exit 2 ;;
  esac
done

step() { printf '==> %s\n' "$*"; }
need() { command -v "$1" >/dev/null || { echo "missing required command: $1" >&2; exit 1; }; }

# checkout URL REV DIR — shallow fetch of exactly REV; no-op if DIR is already at REV
checkout() {
  local url=$1 rev=$2 dir=$3
  if [ -d "$dir/.git" ] && [ "$(git -C "$dir" rev-parse HEAD)" = "$rev" ]; then
    echo "    up to date"; return 0
  fi
  rm -rf "$dir"; mkdir -p "$dir"
  git -C "$dir" init --quiet
  git -C "$dir" fetch --quiet --depth 1 "$url" "$rev"
  git -C "$dir" checkout --quiet FETCH_HEAD
}

# fetch_verified URL SHA256 DEST — download once, refuse a wrong hash
fetch_verified() {
  local url=$1 sum=$2 dest=$3
  if [ -f "$dest" ] && echo "$sum  $dest" | sha256sum -c --status; then
    echo "    cached $(basename "$dest")"; return 0
  fi
  curl -fsSL --retry 3 -o "$dest.part" "$url"
  if ! echo "$sum  $dest.part" | sha256sum -c --status; then
    rm -f "$dest.part"; echo "SHA256 mismatch for $url" >&2; exit 1
  fi
  mv "$dest.part" "$dest"
}

# capped CMD... — run a parallel job under the project's memory ceiling (AGENTS.md § memory cgroup)
capped() {
  if command -v systemd-run >/dev/null; then
    systemd-run --user --scope --quiet -p MemoryHigh=11G -p MemoryMax=12G -p MemorySwapMax=0 -- "$@"
  else
    "$@"
  fi
}

# unpack ZIP PARENT TOP — extract ZIP's top-level dir TOP into PARENT atomically (marker on success),
# so an interrupted unzip is redone on the next run instead of being trusted
unpack() {
  local zip=$1 parent=$2 top=$3 tmp="$2/.unpack-$3"
  [ -f "$parent/$top/.unpacked" ] && return 0
  rm -rf "$parent/$top" "$tmp"; mkdir -p "$tmp"
  unzip -q "$zip" -d "$tmp"
  mv "$tmp/$top" "$parent/$top"; rmdir "$tmp"
  touch "$parent/$top/.unpacked"
}

need git
mkdir -p "$SRC" "$BIN"

step "python venv (.venv) from tools/requirements.txt"
need uv
[ -x "$REPO/.venv/bin/python" ] || uv venv --quiet "$REPO/.venv"
uv pip install --quiet --python "$REPO/.venv/bin/python" -r "$REPO/tools/requirements.txt"

step "pspdecrypt @ ${PSPDECRYPT_REV:0:7}"
need make; need clang++
checkout "$PSPDECRYPT_URL" "$PSPDECRYPT_REV" "$SRC/pspdecrypt"
if [ ! -x "$BIN/pspdecrypt" ] || [ "$(cat "$BIN/.pspdecrypt.rev" 2>/dev/null)" != "$PSPDECRYPT_REV" ]; then
  log="$SRC/pspdecrypt.build.log"
  if ! capped make -C "$SRC/pspdecrypt" -j8 >"$log" 2>&1; then
    tail -n 20 "$log" >&2; echo "pspdecrypt build failed (full log: $log)" >&2; exit 1
  fi
  install -m 755 "$SRC/pspdecrypt/pspdecrypt" "$BIN/pspdecrypt"
  echo "$PSPDECRYPT_REV" > "$BIN/.pspdecrypt.rev"
fi

step "lcs-recomp framework @ ${LCSRECOMP_REV:0:7} + our patches"
need cmake; need ninja
fw="$SRC/lcs-recomp"
checkout "$LCSRECOMP_URL" "$LCSRECOMP_REV" "$fw"
# The series is applied as a whole onto the pinned tree; a marker holds its hash. (Checking each patch
# with --reverse stops working once a later patch touches the same lines.)
series=$(cat "$PATCHES"/*.patch | sha256sum | cut -d' ' -f1)
if [ "$(cat "$fw/.gt-patches" 2>/dev/null)" = "$series" ]; then
  echo "    patches up to date"
else
  git -C "$fw" checkout --quiet -- .
  # files a patch creates (since 0069) are untracked: remove them so the series applies again onto the pinned tree
  grep -h -A1 '^--- /dev/null' "$PATCHES"/*.patch | sed -n 's|^+++ b/||p' | while read -r created; do rm -f "$fw/$created"; done
  for patch in "$PATCHES"/*.patch; do
    git -C "$fw" apply "$patch" || { echo "patch does not apply: $patch" >&2; exit 1; }
    echo "    applied $(basename "$patch")"
  done
  echo "$series" > "$fw/.gt-patches"
fi
log="$fw/tools-build.log"
if ! capped sh -c "cmake -S '$fw' -B '$fw/out/tools' -G Ninja -DPSPRECOMP_PROFILE= -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=clang++ && cmake --build '$fw/out/tools' -j6 --target psp_analyze psp_recomp psprecomp_tests && '$fw/out/tools/psprecomp_tests'" >"$log" 2>&1; then
  tail -n 20 "$log" >&2; echo "lcs-recomp tools build/tests failed (full log: $log)" >&2; exit 1
fi
echo "    psp_recomp: $fw/out/tools/psp_recomp"

step "Vulkan-Headers v1.4.357 @ ${VKHEADERS_REV:0:7} (gt_play)"
checkout "$VKHEADERS_URL" "$VKHEADERS_REV" "$REPO/tools/src/Vulkan-Headers"

step "PSP fonts from PPSSPP v1.20.4 @ ${PPSSPP_REV:0:7} (sceLibFont, no PPSSPP install needed)"
fonts="$SRC/ppsspp-fonts"
if [ ! -d "$fonts/.git" ] || [ "$(git -C "$fonts" rev-parse HEAD 2>/dev/null)" != "$PPSSPP_REV" ]; then
  rm -rf "$fonts"; mkdir -p "$fonts"
  git -C "$fonts" init --quiet
  git -C "$fonts" config core.sparseCheckout true
  echo "assets/flash0/font/" > "$fonts/.git/info/sparse-checkout"
  git -C "$fonts" fetch --quiet --depth 1 --filter=blob:none "$PPSSPP_URL" "$PPSSPP_REV"
  git -C "$fonts" checkout --quiet FETCH_HEAD
else
  echo "    up to date"
fi
(cd "$fonts/assets/flash0/font" && sha256sum --quiet -c "$REPO/config/ppsspp_fonts.sha256") \
  || { echo "PSP font hashes do not match config/ppsspp_fonts.sha256" >&2; exit 1; }

if [ "$with_ghidra" = 1 ]; then
  step "Ghidra 12.1.3 + ghidra-allegrex v21.4 (repo-local)"
  need curl; need unzip; need sha256sum
  mkdir -p "$GHIDRA_DIR/downloads"
  fetch_verified "$GHIDRA_URL" "$GHIDRA_SHA256" "$GHIDRA_DIR/downloads/ghidra.zip"
  fetch_verified "$ALLEGREX_URL" "$ALLEGREX_SHA256" "$GHIDRA_DIR/downloads/ghidra-allegrex.zip"
  unpack "$GHIDRA_DIR/downloads/ghidra.zip" "$GHIDRA_DIR" "$(basename "$GHIDRA_HOME")"
  unpack "$GHIDRA_DIR/downloads/ghidra-allegrex.zip" "$GHIDRA_HOME/Ghidra/Extensions" ghidra-allegrex
  # Ghidra 12.1 needs Java >= 21; pick the newest JDK >= 21 under /usr/lib/jvm without touching the system default.
  jdk=""
  for d in $(ls -d /usr/lib/jvm/java-*-openjdk 2>/dev/null | sort -V -r); do
    v=$(basename "$d" | sed -E 's/java-([0-9]+)-openjdk/\1/')
    if [ "$v" -ge 21 ] && [ -x "$d/bin/java" ]; then jdk=$d; break; fi
  done
  [ -n "$jdk" ] || { echo "no JDK >= 21 found under /usr/lib/jvm (install e.g. jdk21-openjdk)" >&2; exit 1; }
  props="$GHIDRA_HOME/support/launch.properties"
  if grep -q '^JAVA_HOME_OVERRIDE=' "$props"; then
    sed -i "s|^JAVA_HOME_OVERRIDE=.*|JAVA_HOME_OVERRIDE=$jdk|" "$props"
  else
    echo "JAVA_HOME_OVERRIDE=$jdk" >> "$props"
  fi
  grep -qx "JAVA_HOME_OVERRIDE=$jdk" "$props" || { echo "could not set JAVA_HOME_OVERRIDE in $props" >&2; exit 1; }
  echo "    GHIDRA_INSTALL_DIR=$GHIDRA_HOME"
  echo "    JAVA_HOME=$jdk"
fi

step "Host UI font (Barlow, SIL OFL) + stb_truetype/stb_image_write @ ${STB_COMMIT:0:7} + xxHash @ ${XXHASH_COMMIT:0:7}"
mkdir -p "$SRC/fonts" "$SRC/stb" "$SRC/xxhash"
gf="https://raw.githubusercontent.com/google/fonts/$UIFONTS_COMMIT/ofl"
while read -r sum name; do
  case "$name" in
    stb_truetype.h|stb_image_write.h|stb_image.h) fetch_verified "https://raw.githubusercontent.com/nothings/stb/$STB_COMMIT/$name" "$sum" "$SRC/stb/$name" ;;
    xxhash.h) fetch_verified "https://raw.githubusercontent.com/Cyan4973/xxHash/$XXHASH_COMMIT/xxhash.h" "$sum" "$SRC/xxhash/$name" ;;
    BarlowCondensed-*) fetch_verified "$gf/barlowcondensed/$name" "$sum" "$SRC/fonts/$name" ;;
    *) fetch_verified "$gf/barlow/$name" "$sum" "$SRC/fonts/$name" ;;
  esac
done < "$REPO/config/ui_assets.sha256"

step "Dear ImGui v1.93.1 @ ${IMGUI_REV:0:7}"
checkout "$IMGUI_URL" "$IMGUI_REV" "$SRC/imgui"

step "nativefiledialog-extended v1.4.1 @ ${NFD_REV:0:7}"
checkout "$NFD_URL" "$NFD_REV" "$SRC/nfd"

step "appimagetool 1.9.1 and its runtime 20251108 (tools/package.sh)"
mkdir -p "$SRC/appimage"
fetch_verified https://github.com/AppImage/appimagetool/releases/download/1.9.1/appimagetool-x86_64.AppImage \
  ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0 "$SRC/appimage/appimagetool-x86_64.AppImage"
fetch_verified https://github.com/AppImage/type2-runtime/releases/download/20251108/runtime-x86_64 \
  2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d "$SRC/appimage/runtime-x86_64"
chmod +x "$SRC/appimage/appimagetool-x86_64.AppImage"

# ccache 4.10.2 (pinned release binary, GPL-3.0, sha256 below): the verdict build regenerates the recompiled units
# every time (tools.recomp rewrites them) although most are byte-identical; ccache recompiles only units whose content
# changed, so the result is exactly a clean build's (user 2026-11-22: faster verdicts "que no bajen la calidad").
step "ccache 4.10.2"
mkdir -p "$SRC/ccache"
fetch_verified https://github.com/ccache/ccache/releases/download/v4.10.2/ccache-4.10.2-linux-x86_64.tar.xz \
  80cab87bd510eca796467aee8e663c398239e0df1c4800a0b5dff11dca0b4f18 "$SRC/ccache/ccache.tar.xz"
[ -x "$SRC/ccache/ccache-4.10.2-linux-x86_64/ccache" ] || tar -xJf "$SRC/ccache/ccache.tar.xz" -C "$SRC/ccache"

if [ "$with_equiv" = 1 ]; then
  step "ESBMC v8.8 (repo-local, for python -m tools.equiv)"
  need curl; need unzip; need sha256sum
  mkdir -p "$ESBMC_DIR/downloads"
  fetch_verified "$ESBMC_URL" "$ESBMC_SHA256" "$ESBMC_DIR/downloads/esbmc-linux.zip"
  unpack "$ESBMC_DIR/downloads/esbmc-linux.zip" "$ESBMC_DIR" release
  chmod +x "$ESBMC_DIR/release/bin/esbmc"
  "$ESBMC_DIR/release/bin/esbmc" --version | grep -q 'ESBMC version 8.8.0' \
    || { echo "tools/esbmc: unexpected ESBMC version" >&2; exit 1; }
fi

if [ "$with_android" = 1 ]; then
  step "Android compiler (NDK r30), FFmpeg 9.0.3 and OpenSSL 3.5.10 for 64-bit ARM (about 3 GB)"
  need curl; need unzip; need sha256sum; need make; need perl
  android="$REPO/tools/android"; mkdir -p "$android/downloads"
  while read -r sum url; do
    fetch_verified "$url" "$sum" "$android/downloads/${url##*/}"
    echo "$sum" > "$android/downloads/${url##*/}.sum"
  done < "$REPO/config/android.sha256"
  unpack "$android/downloads/android-ndk-r30-linux.zip" "$android" android-ndk-r30
  ln -sfn android-ndk-r30 "$android/ndk"
  capped "$REPO/tools/android_libraries.sh" "$android" "${GT_JOBS:-4}"
fi

step "done"
