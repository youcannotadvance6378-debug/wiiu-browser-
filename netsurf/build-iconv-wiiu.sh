#!/usr/bin/env bash
# Build GNU libiconv as a static Wii U/PowerPC dependency for NetSurf.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORK="${NETSURF_WORK:-$ROOT/build/netsurf-workspace}"
PREFIX="${NETSURF_PREFIX:-$WORK/inst-powerpc-eabi}"
BUILD_TRIPLET="$(gcc -dumpmachine)"
HOST_TRIPLET=powerpc-eabi
VERSION=1.18
ARCHIVE="$WORK/libiconv-$VERSION.tar.gz"
SOURCE="$WORK/libiconv-$VERSION"

mkdir -p "$WORK" "$PREFIX"
curl --fail --location --retry 3 \
  "https://ftp.gnu.org/gnu/libiconv/libiconv-$VERSION.tar.gz" \
  --output "$ARCHIVE"
tar -xzf "$ARCHIVE" -C "$WORK"

cd "$SOURCE"
./configure \
  --build="$BUILD_TRIPLET" \
  --host="$HOST_TRIPLET" \
  --prefix="$PREFIX" \
  --disable-shared \
  --enable-static \
  CC="$HOST_TRIPLET-gcc" \
  AR="$HOST_TRIPLET-ar" \
  RANLIB="$HOST_TRIPLET-ranlib" \
  CFLAGS="-O2"
make -C libcharset -j2 all install
cp libcharset/include/localcharset.h include/localcharset.h
make -C lib -j2 libiconv.la
make -C include install
make -C lib install

test -f "$PREFIX/lib/libiconv.a"
