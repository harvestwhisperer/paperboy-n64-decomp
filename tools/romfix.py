#!/usr/bin/env python3
"""Finish a ROM whose content moved: pad it and write the header checksums.

    tools/romfix.py ROM

Pads with zeros, as the retail cartridges are, to the next multiple of 4 MiB (at least the retail
12 MiB), then recomputes CRC1/CRC2 at 0x10 for its IPL3.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

import ipl3checksum


def main() -> int:
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    path = Path(sys.argv[1])
    rom = bytearray(path.read_bytes())
    size = max(0xC00000, (len(rom) + 0x3FFFFF) // 0x400000 * 0x400000)
    rom += bytes(size - len(rom))
    cic = ipl3checksum.detectCIC(rom)
    if cic is None:
        sys.exit(f"{path}: IPL3 not recognised")
    struct.pack_into(">II", rom, 0x10, *ipl3checksum.calculateChecksum(rom, cic))
    path.write_bytes(rom)
    print(f"{path}: 0x{size:X} bytes, CRC {rom[0x10:0x14].hex()} {rom[0x14:0x18].hex()}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
