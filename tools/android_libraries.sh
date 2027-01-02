#!/usr/bin/env bash
# android_libraries.sh ROOT [JOBS]: for tools/setup.sh --with-android. With the Android compiler in ROOT/ndk and the sources in ROOT/downloads, builds what
# gt_native needs for 64-bit ARM and Android 10, static, in ROOT/arm64: FFmpeg, with only what the game plays (the options of tools/package/libraries.sh), and OpenSSL's libcrypto.
set -euo pipefail
root=$(cd "$1" && pwd); jobs=${2:-4}
bin=$root/ndk/toolchains/llvm/prebuilt/linux-x86_64/bin
[ -x "$bin/aarch64-linux-android29-clang" ] || { echo "$root/ndk has no compiler for Android 10" >&2; exit 1; }
made=$root/arm64; stamp=$made/.made
want=$(cat "$root/downloads/"*.sum "${BASH_SOURCE[0]}" | sha256sum)
[ "$(cat "$stamp" 2> /dev/null)" != "$want" ] || { echo "    up to date"; exit 0; }
rm -rf "$made" "$root/work"; mkdir -p "$made" "$root/work"
tar -xf "$root/downloads/ffmpeg-9.0.3.tar.xz" -C "$root/work"; tar -xf "$root/downloads/openssl-3.5.10.tar.gz" -C "$root/work"
export ANDROID_NDK_ROOT=$root/ndk PATH=$bin:$PATH

ffmpeg() {
  cd "$root/work/ffmpeg-9.0.3"
  ./configure --prefix="$made" --enable-cross-compile --target-os=android --arch=aarch64 --cc=aarch64-linux-android29-clang --cxx=aarch64-linux-android29-clang++ \
    --ar=llvm-ar --nm=llvm-nm --ranlib=llvm-ranlib --strip=llvm-strip --pkg-config=false --enable-static --disable-shared --enable-pic --disable-programs --disable-doc --disable-network \
    --disable-autodetect --disable-jni --disable-mediacodec --disable-everything --disable-debug --enable-decoder=atrac3,atrac3p,atrac3pal,h264,mp3,aac --enable-parser=h264,mpegaudio,aac \
    --enable-demuxer=wav,oma,mpegps,mp3,h264 --enable-protocol=file
  make -j "$jobs" install
  # The compiler adds the maths library by itself; named there, CMake takes Android's shared one, which a static program cannot. The other two are written there
  # because they exist, and nothing that is built uses them.
  sed -i -E '/^Libs/s/ -l(m|android|mediandk)\b//g' "$made"/lib/pkgconfig/*.pc
}
crypto() {
  cd "$root/work/openssl-3.5.10"
  ./Configure android-arm64 -D__ANDROID_API__=29 --prefix="$made" --libdir=lib no-shared no-tests no-apps no-docs no-engine no-legacy no-dso
  make -j "$jobs" build_generated   # first and alone: the libraries do not wait for their own generated headers
  make -j "$jobs" build_libs
  make install_dev   # libcrypto.pc as installed: the one left in the sources points at them
}
(ffmpeg > "$root/work/ffmpeg.log" 2>&1) & one=$!
(crypto > "$root/work/crypto.log" 2>&1) & two=$!
bad=0
wait $one || { tail -20 "$root/work/ffmpeg.log"; bad=1; }
wait $two || { tail -20 "$root/work/crypto.log"; bad=1; }
[ $bad = 0 ] || exit 1
rm -rf "$root/work"
echo "$want" > "$stamp"
