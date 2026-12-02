#!/bin/sh
# Build libgultra_rom 2.0J from the ultralib submodule (decompals/ultralib); the build links its objects.
# ultralib's setup downloads its own GCC 2.7.2 / binutils / IDO into ultralib/tools/ (gitignored
# there). With ULTRALIB_TOOLS=<checkout>/tools those are copied from another ultralib checkout instead.
set -e
cd "$(dirname "$0")/../.."
git submodule update --init ultralib
if [ -n "$ULTRALIB_TOOLS" ]; then
    for d in gcc ido; do [ -e "ultralib/tools/$d" ] || cp -r "$ULTRALIB_TOOLS/$d" ultralib/tools/; done
else
    make -C ultralib VERSION=J TARGET=libgultra_rom MODERN_LD=1 COMPARE=0 setup
fi
make -C ultralib VERSION=J TARGET=libgultra_rom MODERN_LD=1 COMPARE=0 -j"$(nproc)"
