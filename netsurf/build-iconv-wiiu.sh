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
# libiconv 1.18 has no install rule in lib/ or include/; install the static
# library and the configured public header explicitly.
install -d "$PREFIX/lib" "$PREFIX/include"
if [[ -f lib/.libs/libiconv.a ]]; then
  install -m 644 lib/.libs/libiconv.a "$PREFIX/lib/libiconv.a"
else
  install -m 644 lib/libiconv.a "$PREFIX/lib/libiconv.a"
fi
if [[ -f include/iconv.h.inst ]]; then
  install -m 644 include/iconv.h.inst "$PREFIX/include/iconv.h"
else
  install -m 644 include/iconv.h "$PREFIX/include/iconv.h"
fi

test -f "$PREFIX/lib/libiconv.a"
test -f "$PREFIX/include/iconv.h"
