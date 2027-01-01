# The computer where the package for players is built: an old C library, so that the program starts on any system since 2022 (tools/package.sh).
FROM docker.io/library/debian@sha256:89752e4ca018819124905ecbc6990f385c0e2aab3b7cf7ccb104d7ad3fc5ab5b
RUN apt-get update && apt-get install -y --no-install-recommends ca-certificates curl xz-utils file make ninja-build cmake pkg-config python3 binutils patchelf nasm clang-19 lld-19 llvm-19 libclang-rt-19-dev \
    libssl-dev zlib1g-dev libdbus-1-dev libvulkan-dev glslang-tools \
    libx11-dev libxext-dev libxcursor-dev libxi-dev libxfixes-dev libxrandr-dev libxss-dev libxkbcommon-dev libwayland-dev wayland-protocols libdecor-0-dev libegl-dev libgl-dev libgles-dev \
    libasound2-dev libpulse-dev libpipewire-0.3-dev libudev-dev libibus-1.0-dev \
    && rm -rf /var/lib/apt/lists/*
ENV CC=clang-19 CXX=clang++-19
RUN ln -s clang-19 /usr/bin/clang && ln -s clang++-19 /usr/bin/clang++ && ln -s ld.lld-19 /usr/bin/ld.lld && ln -s llvm-ar-19 /usr/bin/llvm-ar
# What is not of every system goes inside the program: these three without their shared form, so that nothing else can be picked.
RUN rm /usr/lib/x86_64-linux-gnu/libssl.so /usr/lib/x86_64-linux-gnu/libcrypto.so /usr/lib/x86_64-linux-gnu/libz.so
COPY libraries.sh libraries.sha256 /opt/
RUN bash /opt/libraries.sh
