"""splat segment type `ultralib`: a libultra object linked from ultralib's libgultra_rom 2.0J archive.

    - [0x558D0, ultralib, lib/libultra/src/os/createthread]

The object is the archive member (the Makefile extracts `<name>.o` from
ultralib/build/J/libgultra_rom/libgultra_rom.a to build/<ver>/<tu>.o); there is no source file in
this repo, the source is ultralib/src/. The code is still disassembled into asm/<ver>/ for
reference. Its .rodata/.data/.bss pieces are linked from the object like a C TU's (`.rodata`,
`.data`, `.bss` subsegments).
"""
from splat.segtypes.common.c import CommonSegC


class N64SegUltralib(CommonSegC):
    pass
