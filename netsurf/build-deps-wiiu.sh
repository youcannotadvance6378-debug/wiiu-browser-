#!/usr/bin/env bash
# Cross-build NetSurf support libraries for Wii U's powerpc-eabi toolchain.
# Revisions are the known-good pins used by the NetSurf Wii port (not Wii binaries).
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORK="${NETSURF_WORK:-$ROOT/build/netsurf-workspace}"
PREFIX="${NETSURF_PREFIX:-$WORK/inst-powerpc-eabi}"
BUILD_TRIPLET="$(gcc -dumpmachine)"
HOST_TRIPLET=powerpc-eabi
NSSHARED="$WORK/buildsystem"
mkdir -p "$WORK" "$PREFIX"

clone_at() {
  local name="$1" revision="$2" dir="$WORK/$1"
  if [[ ! -d "$dir/.git" ]]; then
    git clone "https://github.com/NetSurf-browser/$name.git" "$dir"
  fi
  git -C "$dir" checkout --detach "$revision"
}

# Pin the NetSurf library set to the revisions used by the experimental Wii
# framebuffer port; these are source inputs only and are rebuilt for Wii U.
clone_at buildsystem 0005ae300283
clone_at libwapcaplet c7c128d3eb32
clone_at libparserutils 6b0cbf086ca8
clone_at libhubbub 6651b8cf87a4
clone_at libdom f69781e1f062
clone_at libcss 58bff86fa858
clone_at libnsgif 5d5d750f3275
clone_at libnsbmp ea063c9f46ac
clone_at libnsutils 0bd39060740b
clone_at libnspsl 82815c2bc7fd
clone_at libnslog bedff2146270
clone_at libsvgtiny 073283b29dd8
clone_at libnsfb b701cdce7241

# libnsfb assumes glibc's <endian.h>; Wii U's GCC target macro is sufficient
# to identify the big-endian pixel layout without a host-specific header.
if git -C "$WORK/libnsfb" apply --check "$ROOT/netsurf/patches/libnsfb-wiiu-endian.patch" 2>/dev/null; then
  git -C "$WORK/libnsfb" apply "$ROOT/netsurf/patches/libnsfb-wiiu-endian.patch"
elif ! grep -q 'Wii U.*big-endian' "$WORK/libnsfb/src/plot.h"; then
  echo "Could not apply the expected libnsfb Wii U endian patch" >&2
  exit 1
fi

export PKG_CONFIG_LIBDIR="$PREFIX/lib/pkgconfig:$DEVKITPRO/portlibs/ppc/lib/pkgconfig:$DEVKITPRO/portlibs/wiiu/lib/pkgconfig"
export PKG_CONFIG_PATH="$PREFIX/lib/pkgconfig:$DEVKITPRO/portlibs/ppc/lib/pkgconfig:$DEVKITPRO/portlibs/wiiu/lib/pkgconfig"

# GNU libiconv must be installed before libparserutils: its <iconv.h> maps
# iconv_open/iconv/iconv_close to libiconv_* symbols, so libparserutils and
# the final NetSurf link agree on which iconv implementation is used.
bash "$ROOT/netsurf/build-iconv-wiiu.sh"

export CFLAGS="-O2 -I$PREFIX/include -I$DEVKITPRO/portlibs/ppc/include -I$DEVKITPRO/portlibs/wiiu/include"
export LDFLAGS="-L$PREFIX/lib -L$DEVKITPRO/portlibs/ppc/lib -L$DEVKITPRO/portlibs/wiiu/lib"

for library in \
  libwapcaplet libparserutils libhubbub libdom libcss \
  libnsgif libnsbmp libnsutils libnspsl libnslog libsvgtiny libnsfb; do
  echo "==> Cross-building $library for $HOST_TRIPLET"
  make -C "$WORK/$library" install \
    NSSHARED="$NSSHARED" \
    HOST="$HOST_TRIPLET" BUILD="$BUILD_TRIPLET" \
    CC="$HOST_TRIPLET-gcc" AR="$HOST_TRIPLET-ar" \
    RANLIB="$HOST_TRIPLET-ranlib" \
    PKG_CONFIG="$HOST_TRIPLET-pkg-config" \
    PREFIX="$PREFIX" VARIANT=release
done

echo "NetSurf support libraries installed at $PREFIX"
find "$PREFIX/lib" -maxdepth 1 -type f -name '*.a' -print | sort
