# The release build environment, used by ../release.sh. Ubuntu 22.04 (glibc 2.35), so that the Linux
# build runs on that and anything newer, including the Steam Deck. MinGW-w64 makes the Windows build.
FROM ubuntu:22.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
    build-essential ca-certificates cmake git python3 python3-pil pkg-config binutils g++-mingw-w64-x86-64-posix \
    libx11-dev libxext-dev libxcursor-dev libxi-dev libxrandr-dev libxss-dev libxkbcommon-dev \
    libwayland-dev wayland-protocols libdecor-0-dev libpipewire-0.3-dev libpulse-dev libasound2-dev \
    libgl-dev libegl-dev libdbus-1-dev libudev-dev
