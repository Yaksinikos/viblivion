#!/bin/sh
# Static libuam for the Switch, and the host uam for dksh.pack.
# Usage: build-uam.sh [dest]   gives dest/lib/libuam.a and dest/bin/uam
# Needs DEVKITPRO, a host C/C++ compiler, meson, ninja, bison, flex, patch, mako.
set -e

VER=1.1.0
SHA256=81320b7824c2e7ed864952589a4b98f96541ad7a97605f46c4aa30981eb8dde3
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/../.." && pwd)
DEST="${1:-$ROOT/build/uam-switch}"
DKP="${DEVKITPRO:-/opt/devkitpro}"
export DEVKITPRO="$DKP"   # devkitA64's gcc and switch.specs read it
W=$(mktemp -d)
trap 'rm -rf "$W"' EXIT INT TERM

curl -sSfL -o "$W/src.tar.gz" "https://github.com/devkitPro/uam/archive/refs/tags/v$VER.tar.gz"
echo "$SHA256  $W/src.tar.gz" | sha256sum -c - >/dev/null
tar -xzf "$W/src.tar.gz" -C "$W"
S="$W/uam-$VER"
patch -s -p1 -d "$S" <"$HERE/uam/uam.patch"
# Some dual-issued pairs read wrong operands on hardware (emulators are fine).
patch -s -p1 -d "$S" <"$HERE/uam/no-dual-issue.patch"
cp "$HERE/uam/uam_switch.h" "$HERE/uam/uam_switch.cpp" "$S/source/"

# No FMA contraction, so constant folding matches uam.exe bit for bit.
B="$DKP/devkitA64/bin/aarch64-none-elf-"
ARCH="'-march=armv8-a+crc+crypto', '-mtune=cortex-a57', '-mtp=soft', '-fPIE'"
cat >"$W/cross.ini" <<EOF
[binaries]
c = '${B}gcc'
cpp = '${B}g++'
ar = '${B}gcc-ar'
strip = '${B}strip'

[built-in options]
c_args = [$ARCH, '-ffunction-sections', '-fdata-sections', '-ffp-contract=off', '-D__SWITCH__', '-isystem', '$DKP/libnx/include']
cpp_args = [$ARCH, '-ffunction-sections', '-fdata-sections', '-ffp-contract=off', '-D__SWITCH__', '-isystem', '$DKP/libnx/include']
c_link_args = ['-specs=$DKP/libnx/switch.specs', $ARCH, '-L$DKP/libnx/lib', '-lnx']
cpp_link_args = ['-specs=$DKP/libnx/switch.specs', $ARCH, '-L$DKP/libnx/lib', '-lnx']

[properties]
needs_exe_wrapper = true

[host_machine]
system = 'horizon'
cpu_family = 'aarch64'
cpu = 'cortex-a57'
endian = 'little'
EOF
# -Os: only runs on a pack miss. NDEBUG: uam lacks Mesa's debug files.
meson setup "$W/build" "$S" --cross-file "$W/cross.ini" -Dbuildtype=custom -Doptimization=s -Ddebug=false \
    -Db_ndebug=true >"$W/meson.log" 2>&1 || { tail -20 "$W/meson.log"; exit 1; }
ninja -C "$W/build" libuam.a >"$W/build.log" 2>&1 || { grep -m20 'error' "$W/build.log" | cut -c1-300; exit 1; }
meson setup "$W/host" "$S" -Dbuildtype=release -Db_ndebug=true -Dc_args=-ffp-contract=off -Dcpp_args=-ffp-contract=off \
    >"$W/meson-host.log" 2>&1 || { tail -20 "$W/meson-host.log"; exit 1; }
ninja -C "$W/host" uam >"$W/host.log" 2>&1 || { grep -m20 'error' "$W/host.log" | cut -c1-300; exit 1; }

# Only the C entry points stay global: libEGL.a has its own Mesa compiler.
# Groups dissolved: a kept COMDAT group would beat libEGL's at link.
(cd "$W/build" && "${B}ld" -r --force-group-allocation -o "$W/uam.o" --whole-archive libuam.a)
printf 'uam_compile_dksh\nuam_free\n' >"$W/keep.txt"
"${B}objcopy" --keep-global-symbols="$W/keep.txt" "$W/uam.o" "$W/uam-hidden.o"
extra=$("${B}nm" -g --defined-only "$W/uam-hidden.o" | awk 'NF==3 {print $3}' | grep -vxF -f "$W/keep.txt" || true)
[ -z "$extra" ] || { echo "build-uam.sh: still global: $(echo "$extra" | head -5)" >&2; exit 1; }

rm -rf "$DEST"
mkdir -p "$DEST/lib" "$DEST/include" "$DEST/bin"
cp "$W/host/uam" "$DEST/bin/"
"${B}ar" rcs "$DEST/lib/libuam.a" "$W/uam-hidden.o"
cp "$HERE/uam/uam_switch.h" "$DEST/include/"
cp "$S/LICENSE" "$DEST/LICENSE.txt"
echo "==> $DEST/lib/libuam.a ($(wc -c <"$DEST/lib/libuam.a") bytes), $DEST/bin/uam"
