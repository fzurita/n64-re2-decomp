#!/usr/bin/env bash
# setup_toolchain.sh — Reproducible installer for the authentic N64 compilers
# used by n64-re2-decomp:
#
#   1. SGI IDO 5.3 static recompilation (Emill/ido-static-recomp)
#      Compiles the IDO-era libultra helper TU.
#   2. KMC GCC 2.7.2 (decompals/mips-gcc-2.7.2 v0.2)
#      Compiles libultra and KMC-era TUs.
#   3. GCC 2.8.1 (pmret/gcc-papermario mips-nintendo-nu64)
#      Compiles Factor 5 engine, gameplay overlays, MusyX, audio, and zlib TUs.
#   4. Pre-July-11-1997 GCC 2.8.x + GNU binutils 2.8.1 (built from upstream FSF
#      tarballs + patches in tools/compiler_patches/gcc280_pre97/)
#      Compiles the 3 boot libgcc.a 64-bit integer helpers (__udivdi3, __divdi3, __umoddi3).
#
# Usage:
#   bash tools/setup_toolchain.sh [INSTALL_DIR] [JOBS]
#   Default INSTALL_DIR: ${RE2_TOOLCHAIN_DIR:-<repo>/.toolchain}
#   Default JOBS:        4
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
INSTALL_DIR="${1:-${RE2_TOOLCHAIN_DIR:-$REPO_ROOT/.toolchain}}"
JOBS="${2:-4}"

IDO53_URL="https://github.com/Emill/ido-static-recomp/releases/download/per-function/ido-5.3-recomp-ubuntu-latest.tar.gz"
IDO53_MD5="66f05cfeae14ce0825aba9d1b0d7921b"

KMC_URL="https://github.com/decompals/mips-gcc-2.7.2/releases/download/v0.2/gcc-2.7.2-linux.tar.gz"
GCC281_URL="https://github.com/pmret/gcc-papermario/releases/download/master/linux.tar.gz"

GCC281_SRC_URLS=(
    "https://mirrors.kernel.org/gnu/gcc/gcc-2.8.1.tar.gz"
    "https://ftp.nluug.nl/pub/gnu/gcc/gcc-2.8.1.tar.gz"
    "https://ftpmirror.gnu.org/gnu/gcc/gcc-2.8.1.tar.gz"
    "https://ftp.gnu.org/gnu/gcc/gcc-2.8.1.tar.gz"
)
GCC281_SRC_MD5="311829e9c36080fb54b0145285746a9e"

BINUTILS281_URLS=(
    "https://mirrors.kernel.org/gnu/binutils/binutils-2.8.1.tar.gz"
    "https://ftp.nluug.nl/pub/gnu/binutils/binutils-2.8.1.tar.gz"
    "https://ftpmirror.gnu.org/gnu/binutils/binutils-2.8.1.tar.gz"
    "https://ftp.gnu.org/gnu/binutils/binutils-2.8.1.tar.gz"
)
BINUTILS281_MD5="787229d600b8bb58fe7e75ea30445e44"

PATCH_DIR="$SCRIPT_DIR/compiler_patches/gcc280_pre97"

WORK="$(mktemp -d "${TMPDIR:-/tmp}/re2-toolchain.XXXXXX")"
trap 'rm -rf "$WORK"' EXIT

mkdir -p "$INSTALL_DIR"/{ido53,kmc,gcc2.8.1pm,gcc2.8.0-pre97}

fetch() {
    local out="$1"
    shift
    local url
    for url in "$@"; do
        echo "  downloading $url"
        if curl -fsSL --connect-timeout 20 --max-time 240 --retry 2 --retry-delay 2 -o "$out" "$url"; then
            return 0
        fi
        echo "  warning: failed to download from $url; trying next mirror..." >&2
    done
    echo "ERROR: all download mirrors failed for $out" >&2
    return 1
}

verify_md5() {
    local file="$1" expected="$2"
    local got
    got="$(md5sum "$file" | awk '{print $1}')"
    if [ "$got" != "$expected" ]; then
        echo "ERROR: MD5 mismatch for $file: got $got, expected $expected" >&2
        exit 1
    fi
}

echo "=== [1/4] Installing SGI IDO 5.3 static recompilation ==="
if [ ! -x "$INSTALL_DIR/ido53/cc" ]; then
    fetch "$WORK/ido-5.3.tar.gz" "$IDO53_URL"
    verify_md5 "$WORK/ido-5.3.tar.gz" "$IDO53_MD5"
    tar -xzf "$WORK/ido-5.3.tar.gz" -C "$INSTALL_DIR/ido53"
fi
echo "  -> $INSTALL_DIR/ido53/cc"

echo "=== [2/4] Installing KMC GCC 2.7.2 ==="
if [ ! -x "$INSTALL_DIR/kmc/cc1" ]; then
    fetch "$WORK/kmc.tar.gz" "$KMC_URL"
    tar -xzf "$WORK/kmc.tar.gz" -C "$INSTALL_DIR/kmc"
    chmod +x "$INSTALL_DIR/kmc/cc1"
fi
echo "  -> $INSTALL_DIR/kmc/cc1"

echo "=== [3/4] Installing GCC 2.8.1 (mips-nintendo-nu64) ==="
if [ ! -x "$INSTALL_DIR/gcc2.8.1pm/cc1" ]; then
    fetch "$WORK/gcc281.tar.gz" "$GCC281_URL"
    tar -xzf "$WORK/gcc281.tar.gz" -C "$INSTALL_DIR/gcc2.8.1pm"
    chmod +x "$INSTALL_DIR/gcc2.8.1pm/cc1"
fi
echo "  -> $INSTALL_DIR/gcc2.8.1pm/cc1"

echo "=== [4/4] Building pre-Jul-11-1997 GCC 2.8.x + binutils 2.8.1 (for boot libgcc) ==="
if [ ! -x "$INSTALL_DIR/gcc2.8.0-pre97/cc1" ] || [ ! -x "$INSTALL_DIR/gcc2.8.0-pre97/cpp" ] || [ ! -x "$INSTALL_DIR/gcc2.8.0-pre97/as" ]; then
    fetch "$WORK/gcc-2.8.1.tar.gz" "${GCC281_SRC_URLS[@]}"
    verify_md5 "$WORK/gcc-2.8.1.tar.gz" "$GCC281_SRC_MD5"
    fetch "$WORK/binutils-2.8.1.tar.gz" "${BINUTILS281_URLS[@]}"
    verify_md5 "$WORK/binutils-2.8.1.tar.gz" "$BINUTILS281_MD5"

    mkdir -p "$WORK/src" "$WORK/build-gcc" "$WORK/build-binutils"
    tar -xzf "$WORK/gcc-2.8.1.tar.gz" -C "$WORK/src"
    tar -xzf "$WORK/binutils-2.8.1.tar.gz" -C "$WORK/src"
    chmod -R u+w "$WORK/src"

    patch -d "$WORK/src" -p1 < "$PATCH_DIR/gcc-2.8.1-host-x86_64.patch"
    patch -d "$WORK/src" -p1 < "$PATCH_DIR/gcc-2.8.1-revert-jul11-1997-mips-epilogue.patch"
    patch -d "$WORK/src" -p1 < "$PATCH_DIR/binutils-2.8.1-trad-elf.patch"

    HOST_CFLAGS="-g -O2 -std=gnu89 -fcommon -fwrapv -fno-strict-aliasing \
        -Wno-error=implicit-int -Wno-error=implicit-function-declaration \
        -Wno-error=int-conversion -Wno-error=return-mismatch \
        -Wno-error=incompatible-pointer-types -Wno-error=builtin-declaration-mismatch"

    (
        cd "$WORK/build-gcc"
        CFLAGS="$HOST_CFLAGS" "$WORK/src/gcc-2.8.1/configure" \
            --target=mips-elf \
            --host=i386-pc-linux-gnu \
            --build=i386-pc-linux-gnu \
            --enable-languages=c
        make -j"$JOBS" cc1 cpp "CFLAGS=$HOST_CFLAGS"
    )
    (
        cd "$WORK/build-binutils"
        CFLAGS="$HOST_CFLAGS" "$WORK/src/binutils-2.8.1/configure" \
            --target=mips-elf \
            --host=i386-pc-linux-gnu \
            --build=i386-pc-linux-gnu \
            --disable-nls
        make -j"$JOBS" all-gas "CFLAGS=$HOST_CFLAGS"
    )

    install -m 755 "$WORK/build-gcc/cc1" "$INSTALL_DIR/gcc2.8.0-pre97/cc1"
    install -m 755 "$WORK/build-gcc/cpp" "$INSTALL_DIR/gcc2.8.0-pre97/cpp"
    install -m 755 "$WORK/build-binutils/gas/as.new" "$INSTALL_DIR/gcc2.8.0-pre97/as"
fi
echo "  -> $INSTALL_DIR/gcc2.8.0-pre97/{cpp,cc1,as}"

echo "=== Verifying compiler binaries ==="
echo 'int x;' | "$INSTALL_DIR/kmc/cc1" -quiet -version -o /dev/null 2>&1 || true
echo 'int x;' | "$INSTALL_DIR/gcc2.8.1pm/cc1" -quiet -version -o /dev/null 2>&1 || true
echo 'int x;' | "$INSTALL_DIR/gcc2.8.0-pre97/cc1" -quiet -version -o /dev/null 2>&1 || true
test -x "$INSTALL_DIR/ido53/cc" && echo "IDO 5.3 cc ready"

echo "TOOLCHAIN READY: $INSTALL_DIR"
