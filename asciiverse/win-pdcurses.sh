#!/bin/sh
# PDCurses 3.9 (public domain) for the Windows build:
# its wincon port draws in the Windows console, wide characters and UTF-8
# on, built once into build/pdcurses (curses.h, pdcurses.a) and linked in
# statically. Called by asciiverse/build-windows.sh (MSYS2), with CC
# set; not a build script of its own.
set -eu
PDCURSES_TAG=3.9
PDCURSES_COMMIT=6c1f95c4fa9f9f105879c2d99dd72a5bf335c046
[ -f build/pdcurses/pdcurses.a ] && exit 0
rm -rf build/pdcurses-src && mkdir -p build
git clone -q --depth 1 --branch "$PDCURSES_TAG" https://github.com/wmcbrine/PDCurses.git build/pdcurses-src
[ "$(git -C build/pdcurses-src rev-parse HEAD)" = "$PDCURSES_COMMIT" ] \
  || { echo "PDCurses $PDCURSES_TAG is not $PDCURSES_COMMIT" >&2; exit 1; }
make -C build/pdcurses-src/wincon CC="${CC:-cc}" WIDE=Y UTF8=Y libs >/dev/null
mkdir -p build/pdcurses
cp build/pdcurses-src/curses.h build/pdcurses-src/panel.h build/pdcurses/
cp build/pdcurses-src/wincon/pdcurses.a build/pdcurses/
echo "built PDCurses $PDCURSES_TAG"
