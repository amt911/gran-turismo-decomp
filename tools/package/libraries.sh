#!/bin/bash
# Inside the container: the libraries of the package, with only what the game uses. Each one leaves its licence in /opt/licenses.
set -euo pipefail
mkdir -p /opt/libraries /opt/licenses && cd /opt/libraries
curl -sSfL --retry 8 --retry-all-errors --retry-delay 5 --remote-name-all https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.tar.gz \
  https://github.com/curl/curl/releases/download/curl-8_24_0/curl-8.24.0.tar.xz \
  https://github.com/libarchive/libarchive/releases/download/v3.8.12/libarchive-3.8.12.tar.xz https://ffmpeg.org/releases/ffmpeg-9.0.3.tar.xz
sha256sum --quiet -c /opt/libraries.sha256
for file in *.tar.*; do tar -xf "$file"; done
jobs=${JOBS:-4}
# build NAME OPTION...: a static library with CMake
build() {
  cmake -S "$1" -B "b-$1" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr/local -DCMAKE_INSTALL_LIBDIR=lib -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON "${@:2}" > "$1.log" 2>&1 \
    && ninja -C "b-$1" -j "$jobs" install >> "$1.log" 2>&1 || { tail -30 "$1.log"; exit 1; }
}
build SDL2-2.32.10 -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST=OFF
build curl-8.24.0 -DBUILD_CURL_EXE=OFF -DBUILD_STATIC_LIBS=ON -DHTTP_ONLY=ON -DCURL_USE_OPENSSL=ON -DCURL_USE_LIBPSL=OFF -DCURL_USE_LIBSSH2=OFF -DUSE_NGHTTP2=OFF -DUSE_LIBIDN2=OFF -DCURL_BROTLI=OFF -DCURL_ZSTD=OFF \
  -DCURL_CA_BUNDLE=none -DCURL_CA_PATH=none -DBUILD_TESTING=OFF -DBUILD_LIBCURL_DOCS=OFF -DBUILD_MISC_DOCS=OFF -DENABLE_CURL_MANUAL=OFF
build libarchive-3.8.12 -DENABLE_TEST=OFF -DENABLE_TAR=OFF -DENABLE_CPIO=OFF -DENABLE_CAT=OFF -DENABLE_UNZIP=OFF -DENABLE_ACL=OFF -DENABLE_XATTR=OFF -DENABLE_ICONV=OFF -DENABLE_LIBXML2=OFF -DENABLE_EXPAT=OFF \
  -DENABLE_LZMA=OFF -DENABLE_ZSTD=OFF -DENABLE_LZ4=OFF -DENABLE_BZip2=OFF -DENABLE_LIBB2=OFF -DENABLE_OPENSSL=OFF -DENABLE_NETTLE=OFF -DENABLE_PCREPOSIX=OFF -DENABLE_PCRE2POSIX=OFF
# LGPL 2.1: shared, so that a player can put their own in lib/. No GPL part, and only what the game plays.
(cd ffmpeg-9.0.3 && ./configure --prefix=/usr/local --cc="$CC" --cxx="$CXX" --enable-shared --disable-static --disable-programs --disable-doc --disable-network --disable-autodetect --disable-everything --disable-debug \
  --enable-decoder=atrac3,atrac3p,atrac3pal,h264,mp3,aac --enable-parser=h264,mpegaudio,aac --enable-demuxer=wav,oma,mpegps,mp3,h264 --enable-protocol=file > ../ffmpeg.log 2>&1 \
  && make -j "$jobs" install >> ../ffmpeg.log 2>&1) || { tail -30 ffmpeg.log; exit 1; }
cp SDL2-2.32.10/LICENSE.txt /opt/licenses/SDL2.txt; cp curl-8.24.0/COPYING /opt/licenses/curl.txt; cp libarchive-3.8.12/COPYING /opt/licenses/libarchive.txt; cp ffmpeg-9.0.3/COPYING.LGPLv2.1 /opt/licenses/FFmpeg.txt
cp /usr/share/doc/libssl-dev/copyright /opt/licenses/OpenSSL.txt; cp /usr/share/doc/zlib1g-dev/copyright /opt/licenses/zlib.txt; cp /usr/share/doc/libvulkan1/copyright /opt/licenses/Vulkan-Loader.txt
grep -h "^configuration:\|^License:" ffmpeg.log || true
rm -rf /opt/libraries; ldconfig
