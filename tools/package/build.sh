#!/bin/bash
# Inside the container (tools/package.sh starts it): /in/source.tar is the repository, /in/src its tools/src; the folder for the player goes to /out.
set -euo pipefail
version=$1 jobs=$2 stage=$3  # stage: count (the program that counts), guided (ordered by those counts) or plain
mkdir -p /turismo/tools/src /turismo/.venv/bin && cd /turismo && tar -xf /in/source.tar
for folder in /in/src/*/; do ln -s "$folder" "tools/src/$(basename "$folder")"; done
ln -s /usr/bin/python3 .venv/bin/python

cp -r tools/src/pspdecrypt/. /tmp/pspdecrypt && make -C /tmp/pspdecrypt clean > /dev/null
make -C /tmp/pspdecrypt -j "$jobs" CC=clang CXX="clang++ -static-libstdc++ -static-libgcc -fuse-ld=lld" > /tmp/pspdecrypt.log 2>&1 || { tail -20 /tmp/pspdecrypt.log; exit 1; }

# What is inside the program comes last for the linker; what is beside it is looked for in lib/.
order=()
case $stage in
  count) order=(-DGT_PGO_GENERATE=ON) ;;
  guided) llvm-profdata-19 merge -o /tmp/counts.profdata /out/counts/*.profraw; order=(-DGT_PGO_PROFILE=/tmp/counts.profdata) ;;
esac
cmake -S . -B /build -G Ninja "${order[@]}" -DCMAKE_BUILD_TYPE=Release -DGT_PLAIN_MEMORY=ON -DGT_RECOMPILED=OFF -DCMAKE_BUILD_WITH_INSTALL_RPATH=ON '-DCMAKE_INSTALL_RPATH=$ORIGIN/lib' \
  -DCMAKE_EXE_LINKER_FLAGS="-fuse-ld=lld -static-libstdc++ -static-libgcc -Wl,--as-needed" -DCMAKE_CXX_STANDARD_LIBRARIES="-lssl -lcrypto -lz -ldl -lpthread" > /tmp/cmake.log 2>&1 || { tail -30 /tmp/cmake.log; exit 1; }
ninja -C /build -k 0 -j "$jobs" $([ "$stage" = count ] || echo turismo-pc) gt_play > /tmp/build.log 2>&1 || { grep -a "error\|undefined" /tmp/build.log | head -30; exit 1; }
if [ "$stage" = count ]; then
  mkdir -p /out/counts/lib; cp /build/gt_play /tmp/pspdecrypt/pspdecrypt /out/counts/
  for name in avcodec avformat avutil swresample swscale; do f=$(readelf -d "/usr/local/lib/lib$name.so" | sed -n 's/.*SONAME.*\[\(.*\)\]/\1/p'); cp -L "/usr/local/lib/$f" "/out/counts/lib/$f"; patchelf --set-rpath '$ORIGIN' "/out/counts/lib/$f"; done
  cp -L /usr/lib/x86_64-linux-gnu/libvulkan.so.1 /out/counts/lib/
  exit
fi

P=/out/turismo-pc-$version-linux-x86_64
mkdir "$P" "$P/lib" "$P/fonts" "$P/psp-fonts" "$P/licenses"
strip -o "$P/turismo-pc" /build/turismo-pc; strip -o "$P/gt_play" /build/gt_play; strip -o "$P/pspdecrypt" /tmp/pspdecrypt/pspdecrypt
cp config/gt_play.ini tools/package/README.txt "$P/"
cp tools/src/fonts/*.ttf tools/src/fonts/OFL.txt "$P/fonts/"; cp tools/src/ppsspp-fonts/assets/flash0/font/*.pgf "$P/psp-fonts/"
for name in avcodec avformat avutil swresample swscale; do f=$(readelf -d /usr/local/lib/lib$name.so | sed -n 's/.*SONAME.*\[\(.*\)\]/\1/p'); cp -L "/usr/local/lib/$f" "$P/lib/$f"; patchelf --set-rpath '$ORIGIN' "$P/lib/$f"; done
cp -L /usr/lib/x86_64-linux-gnu/libvulkan.so.1 "$P/lib/"
cp /opt/licenses/*.txt tools/package/licenses/*.txt "$P/licenses/"
cp tools/src/imgui/LICENSE.txt "$P/licenses/Dear-ImGui.txt"; cp tools/src/nfd/LICENSE "$P/licenses/nativefiledialog-extended.txt"; cp tools/src/pspdecrypt/LICENSE.TXT "$P/licenses/pspdecrypt.txt"
cp tools/src/lcs-recomp/LICENSE "$P/licenses/lcs-recomp.txt"
