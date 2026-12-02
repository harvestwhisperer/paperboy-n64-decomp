# Versions

Two retail builds; no prototypes or demos are known.

| Id | ROM file (repo root, untracked) | sha1 | Size | Header name / ID | Description |
|---|---|---|---|---|---|
| `us` | `baserom.z64` | `b043c47b9758fa6bb289ca7dba2068bda6cafa3a` | 12 MB | `PAPERBOY` / `NYPE` | NTSC-U retail. **Reference version**: placeholders are named after its addresses |
| `pal` | `baserom.pal.z64` | `7db4808042b9651b47592e814ac4c125b51d4d2f` | 12 MB | `PAPERBOY` / `NYPP` | PAL (Europe) retail, English |

Both: CIC-6102 (`ipl3checksum`; the IPL3 bytes are identical), entry point 0x80000400, clock rate
field 0x0F, header libultra field `0x00001444` (`D`). The header differs only in the CRCs and the
region byte (0x3E: `E` / `P`).

## How the builds relate

Same code base, rebuilt for PAL. Per section (sizes in bytes; layout in `docs/rom_layout.md`):

| Section | `us` | `pal` | Δ | Notes |
|---|---|---|---|---|
| main `.rodata` | 0x5B70 | 0x5B70 | 0 | not identical (relocated pointers, junk pads) |
| main `.text` | 0x5E390 | 0x5E440 | +0xB0 | first delta (+0x10) before 0x8000B800 |
| main `.data` | 0x14B80 | 0x14B80 | 0 | |
| main `.bss` | 0x38820 | 0x38820 | 0 | |
| seg2 `.rodata` | 0xC0E0 | 0xC130 | +0x50 | PAL adds at least "INSERT CONTROLLER%CPAK NOW" |
| seg2 `.text` | 0x680A0 | 0x681A0 | +0x100 | |
| seg2 `.data` | 0x3D60 | 0x3D70 | +0x10 | |
| seg2 `.bss` | 0xB0 | 0xB0 | 0 | |
| seg3 `.rodata`/`.text`/`.data` | 0x3A70/0x1B0A0/0x1D0 | same | 0 | not byte-identical (relocations into seg2) |
| `jam` (LJAM archive) | 0xACE0A0 | 0xACE0A0 | 0 | **byte-identical** |

Every segment after the first difference moves: main's `.bss` by +0xB0, seg2 by +0xB0 (vram) /
+0xB0 (ROM), seg3 by +0x210 (vram and ROM), the archive by +0x210 in ROM.

Strings (`research/strings/README.md`): no `__FILE__` paths, build dates or debug strings; the
game text is English in both. Apart from junk pads the string sets are the same.

Function- and data-level differences: `docs/version_diffs.md` (phase 4 mapping: 6167 functions
identical, 33 with changed immediates, 13 changed, 5 `us`-only, 6 `pal`-only; a class grows by 4
bytes in `pal`).

## Related projects

| Project | Relation | Use |
|---|---|---|
| [lego-racers](https://github.com/marijnvdwerf/lego-racers) (Lego Racers, N64) | same engine (the `Gol*`/`Gdb*` class families paperboy-n64 adopted), C++ with SN 2.8.1 | class names, engine code to compare (coddog), C++ conventions |
| [paperboy-n64](https://github.com/marijnvdwerf/paperboy-n64) | earlier Paperboy decomp (branch `more-garbage-identification`) | C++/SN notes (vtable layout, mangling, devirtualization), modern-asn64, a list of junk-pad sites (`garbage.py`), some matched functions |

Earlier projects are used for setup, toolchain and as cross-checks; library identification, TU
boundaries and code purpose are redone here from the ROMs.
