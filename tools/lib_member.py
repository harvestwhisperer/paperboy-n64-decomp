#!/usr/bin/env python3
"""Extract an archive member for the link, emulating the SN linker's relocation of a common.

    tools/lib_member.py ARCHIVE MEMBER OUT

The SN linker resolved an R_MIPS_32 (a pointer in .data/.rodata) against a common symbol to the
common's address plus the symbol's value, which for a common is its alignment: libultra's
`__osCurrentHandle` holds `&__Dom1SpeedParam + 8`, while code stores to `__Dom1SpeedParam` itself
(docs/rom_layout.md). GNU ld adds only the in-place addend, so this tool adds the alignment to the
in-place word of each such relocation (REL: the addend is the word).
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from ultralib import R_MIPS_32, parse_elf  # noqa: E402


def patch(blob: bytes) -> bytes:
    o = parse_elf(blob, "")
    out = bytearray(blob)
    shoff, = struct.unpack_from(">I", blob, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", blob, 0x2E)
    sh = [struct.unpack_from(">IIIIIIIIII", blob, shoff + i * shentsize) for i in range(shnum)]
    names = sh[shstrndx]
    sname = [blob[names[4] + s[0]:blob.index(b"\0", names[4] + s[0])].decode() for s in sh]
    for sect, rels in o.rels.items():
        if sect == ".text":
            continue
        start = sh[sname.index(sect)][4]
        for off, typ, sym in rels:
            if typ == R_MIPS_32 and sym.sect == "COM":
                w, = struct.unpack_from(">I", out, start + off)
                struct.pack_into(">I", out, start + off, (w + sym.value) & 0xFFFFFFFF)
    return bytes(out)


def main() -> int:
    archive, member, dest = sys.argv[1:4]
    blob = subprocess.run(["mips-linux-gnu-ar", "p", archive, member], capture_output=True, check=True).stdout
    Path(dest).write_bytes(patch(blob))
    return 0


if __name__ == "__main__":
    sys.exit(main())
