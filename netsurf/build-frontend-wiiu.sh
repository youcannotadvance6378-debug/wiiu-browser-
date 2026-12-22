#!/usr/bin/env bash
# Experimental cross-build of the upstream NetSurf framebuffer frontend.
# This validates whether the selected frontend can compile for Wii U; it is
# not yet an RPX and does not provide the SDL2/GX2 input/output bridge.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORK="${NETSURF_WORK:-$ROOT/build/netsurf-workspace}"
PREFIX="${NETSURF_PREFIX:-$WORK/inst-powerpc-eabi}"
SOURCE="$WORK/netsurf"
REVISION=a471a0d44274ec57fee5e5f30ae59fbd2ad02656
BUILD_TRIPLET="$(gcc -dumpmachine)"
HOST_TRIPLET=powerpc-eabi
NSSHARED="$WORK/buildsystem"

if [[ ! -d "$SOURCE/.git" ]]; then
  git clone https://github.com/NetSurf-browser/netsurf.git "$SOURCE"
fi
git -C "$SOURCE" checkout --detach "$REVISION"

# This platform has no mmap; NetSurf's file fetcher has a stdio fallback.
if git -C "$SOURCE" apply --check "$ROOT/netsurf/patches/netsurf-wiiu-no-mmap.patch" 2>/dev/null; then
  git -C "$SOURCE" apply "$ROOT/netsurf/patches/netsurf-wiiu-no-mmap.patch"
elif ! grep -q 'defined(__WIIU__))' "$SOURCE/utils/config.h"; then
  echo "Could not apply the Wii U no-mmap feature patch" >&2
  exit 1
fi

python3 - "$SOURCE" <<'PY'
from pathlib import Path
import sys

source = Path(sys.argv[1])
config_path = source / "utils/config.h"
config = config_path.read_text()
old_config = """#define HAVE_UTSNAME
#if (defined(_WIN32))
#undef HAVE_UTSNAME"""
new_config = """#define HAVE_UTSNAME
#if (defined(_WIN32) || defined(__WIIU__))
#undef HAVE_UTSNAME"""
if new_config not in config:
    if old_config not in config:
        raise SystemExit("Could not locate NetSurf HAVE_UTSNAME platform guard")
    config = config.replace(old_config, new_config, 1)

old_fs = """#define HAVE_DIRFD
#define HAVE_UNLINKAT
#define HAVE_FSTATAT
#if (defined(_WIN32) || defined(__riscos__) || defined(__HAIKU__) || defined(__BEOS__) || defined(__amigaos4__) || defined(__AMIGA__) || defined(__MINT__))
#undef HAVE_DIRFD
#undef HAVE_UNLINKAT
#undef HAVE_FSTATAT
#endif"""
new_fs = """#define HAVE_DIRFD
#define HAVE_UNLINKAT
#define HAVE_FSTATAT
#if (defined(_WIN32) || defined(__riscos__) || defined(__HAIKU__) || defined(__BEOS__) || defined(__amigaos4__) || defined(__AMIGA__) || defined(__MINT__) || defined(__WIIU__))
#undef HAVE_DIRFD
#undef HAVE_UNLINKAT
#undef HAVE_FSTATAT
#endif"""
if new_fs not in config:
    if old_fs not in config:
        raise SystemExit("Could not locate NetSurf *at syscall feature guard")
    config = config.replace(old_fs, new_fs, 1)

old_regex = """#define HAVE_REGEX
#if (defined(__serenity__))"""
new_regex = """#define HAVE_REGEX
#if (defined(__serenity__) || defined(__WIIU__))"""
if new_regex not in config:
    if old_regex not in config:
        raise SystemExit("Could not locate NetSurf regex feature guard")
    config = config.replace(old_regex, new_regex, 1)
config_path.write_text(config)

PY

export PKG_CONFIG_LIBDIR="$PREFIX/lib/pkgconfig:$DEVKITPRO/portlibs/ppc/lib/pkgconfig:$DEVKITPRO/portlibs/wiiu/lib/pkgconfig"
export PKG_CONFIG_PATH="$PKG_CONFIG_LIBDIR"
export CFLAGS="-O2 -D__WIIU__ -DNO_IPV6 -I$PREFIX/include -I$DEVKITPRO/wut/include -I$DEVKITPRO/portlibs/ppc/include -I$DEVKITPRO/portlibs/wiiu/include"
export LDFLAGS="-L$PREFIX/lib -L$DEVKITPRO/wut/lib -L$DEVKITPRO/portlibs/ppc/lib -L$DEVKITPRO/portlibs/wiiu/lib"

# newlib/WUT has no POSIX alarm(); mbedtls timing.o references it. Build the
# stub separately so the cross-compiler does not need WUT headers for it.
STUB_OBJ="$WORK/wiiu-stubs.o"
"$HOST_TRIPLET-gcc" -O2 -c "$ROOT/netsurf/wiiu-stubs.c" -o "$STUB_OBJ"

# NetSurf's link rule emits $(OBJECTS) before the environment LDFLAGS, and its
# own feature libraries are appended after those. Static archives must follow
# the objects that reference them, so append the Wii U/portlibs archives at
# the end of link commands only (not during compilation or dependency scans).
CC_WRAPPER="$WORK/wiiu-cc-wrapper.sh"
cat > "$CC_WRAPPER" <<WRAPPER
#!/usr/bin/env bash
set -euo pipefail
link=1
for arg in "\$@"; do
  case "\$arg" in
    -c|-E|-S|-MM|-MMD) link=0 ;;
  esac
done
if [[ \$link -eq 1 ]]; then
  exec "$HOST_TRIPLET-gcc" "\$@" "$STUB_OBJ" -liconv -lbrotlidec -lbrotlicommon -lwut -lm
fi
exec "$HOST_TRIPLET-gcc" "\$@"
WRAPPER
chmod +x "$CC_WRAPPER"

cat > "$SOURCE/Makefile.config" <<'CONFIG'
override NETSURF_USE_DUKTAPE := NO
override NETSURF_USE_SANITIZER := NO
override NETSURF_USE_UTF8PROC := NO
override NETSURF_USE_LIBICONV_PLUG := NO
override NETSURF_FB_FONTLIB := internal
override NETSURF_USE_NSSVG := YES
override NETSURF_USE_BMP := YES
override NETSURF_USE_GIF := YES
override NETSURF_USE_PNG := NO
override NETSURF_USE_JPEG := NO
override NETSURF_USE_WEBP := NO
override NETSURF_USE_MNG := NO
CONFIG

pkg-config --exists libcss || { echo "pkg-config cannot see libcss in $PKG_CONFIG_LIBDIR" >&2; exit 1; }

make -C "$SOURCE" \
  TARGET=framebuffer \
  BUILD="$BUILD_TRIPLET" \
  CC="$CC_WRAPPER" BUILD_CC=gcc \
  PKG_CONFIG=pkg-config \
  NSSHARED="$NSSHARED" \
  NETSURF_FB_FONTLIB=internal \
  NETSURF_FB_RESPATH="$SOURCE/frontends/framebuffer/res" \
  -j2

test -s "$SOURCE/nsfb"
ls -l "$SOURCE/nsfb"
"$HOST_TRIPLET-readelf" -h "$SOURCE/nsfb" | grep -E 'Class:|Data:|Type:|Machine:' || true
if command -v file >/dev/null 2>&1; then
  file "$SOURCE/nsfb"
fi
