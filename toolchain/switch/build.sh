#!/bin/sh
# Switch build from a clean checkout: deps, then Oblivion.nro; --package zips.
# Usage: build.sh [--package] [cmake -D options...]
#   devkitPro: dkp-pacman -S switch-dev deko3d uam switch-sdl2
#   host: clang, cmake 3.20+, ninja, python3, curl, make, zip (+ build-uam.sh's)
#   VIBLIVION_STOCK_UAM=1: go on without libuam
set -e

HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/../.." && pwd)
export DEVKITPRO="${DEVKITPRO:-/opt/devkitpro}"
PACKAGE=
if [ "$1" = --package ]; then
    PACKAGE=1
    shift
fi

cd "$ROOT"
python3 -I toolchain/tools/get_deps.py
[ -f build/openal-switch/lib/libopenal.a ] || sh toolchain/switch/build-openal.sh
[ -f build/ffmpeg-switch/lib/libavcodec.a ] || bash toolchain/tools/build_ffmpeg.sh switch "$ROOT/build/ffmpeg-switch"
# No bin/uam: an old build with dual issue on.
if [ ! -x build/uam-switch/bin/uam ] && ! sh toolchain/switch/build-uam.sh; then
    if [ -z "$VIBLIVION_STOCK_UAM" ]; then
        echo "build.sh: build-uam.sh failed; install its tools, or set VIBLIVION_STOCK_UAM=1 to build without it" >&2
        exit 1
    fi
    echo "build.sh: no libuam (VIBLIVION_STOCK_UAM): shaders come only from dksh.pack" >&2
fi
cmake --preset switch "$@"
cmake --build --preset switch
[ -z "$PACKAGE" ] || sh toolchain/switch/package.sh
