#!/bin/sh
# Build libgultra_rom 2.0J from the ultralib submodule (decompals/ultralib); the build links its objects.
#
#   tools/setup/setup_ultralib.sh          with ultralib's own GCC 2.7.2, into ultralib/build/J/
#   tools/setup/setup_ultralib.sh modern   with ${CROSS}gcc, into ultralib/build/modern/J/
#                                          (make MODERN_GCC=1 runs this)
#
# ultralib's setup downloads its own GCC 2.7.2 / binutils / IDO into ultralib/tools/ (gitignored
# there). With ULTRALIB_TOOLS=<checkout>/tools those are copied from another ultralib checkout instead.
set -e
cd "$(dirname "$0")/../.."
[ -e ultralib/Makefile ] || git submodule update --init ultralib

if [ "$1" = modern ]; then
    CROSS="${CROSS:-mips-linux-gnu-}"
    log=ultralib/build/modern/J.log
    mkdir -p "$(dirname "$log")"
    echo "building libgultra_rom 2.0J with ${CROSS}gcc (log: $log)"
    # What ultralib's modern makefile leaves out:
    # - AS: a Linux toolchain assembles position-independent code by default, and `la` then loads
    #   from a GOT that does not exist here
    # - WARNINGS (part of its CFLAGS; its -Wno- options GCC 14 needs are repeated):
    #   -fno-merge-constants keeps strings in .rodata, as in the game's objects;
    #   -fno-builtin-bcopy calls libultra's bcopy, not memmove, which the game does not have;
    #   -fcommon leaves uninitialized globals to config/<ver>'s libultra commons
    # - CPATH: include/sgidefs.h includes "gcc/sgidefs.h", which is in include/compiler/
    CPATH="$PWD/ultralib/include/compiler" make -C ultralib VERSION=J TARGET=libgultra_rom MODERN_GCC=1 \
        BUILD_ROOT=build/modern CROSS="$CROSS" \
        AS="${CROSS}gcc -x assembler-with-cpp -mno-abicalls -fno-PIC" \
        WARNINGS="-fno-merge-constants -fno-builtin-bcopy -fcommon -w -Wno-int-conversion -Wno-incompatible-pointer-types -Wno-implicit-function-declaration" \
        -j"${JOBS:-$(nproc)}" > "$log" 2>&1 || { tail -20 "$log"; exit 1; }
    exit
fi

git submodule update --init ultralib
if [ -n "$ULTRALIB_TOOLS" ]; then
    for d in gcc ido; do [ -e "ultralib/tools/$d" ] || cp -r "$ULTRALIB_TOOLS/$d" ultralib/tools/; done
else
    make -C ultralib VERSION=J TARGET=libgultra_rom MODERN_LD=1 COMPARE=0 setup
fi
make -C ultralib VERSION=J TARGET=libgultra_rom MODERN_LD=1 COMPARE=0 -j"$(nproc)"
