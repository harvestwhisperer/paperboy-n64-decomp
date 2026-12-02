# Roadmap

Phases follow the n64-decomp guidebook. Every commit keeps `make all-versions` green.

## 0. Intake
- [x] ROMs hashed, versions table (`docs/versions.md`): `us` (reference), `pal`; no prototypes
- [x] Header, IPL3 (CIC-6102), entry point; F3DEX.NoN fifo 2.08 string in main `.data`
- [x] Related projects listed (`docs/versions.md`)
- [x] String survey (`research/strings/README.md`): no `__FILE__` paths or build dates; an assert
  format (`%s,\nfile %s, line %d, (%s)`) and error tables; `us`/`pal` differ only in junk and a
  PAL Controller Pak prompt

## 1. Split and asm-only build
- [x] Segments: `entry`, `main`, `seg2` (DMA'd after main's `.bss`), `seg3` (loaded by seg2),
  `jam` (LJAM archive), `romfill` (`docs/rom_layout.md`)
- [x] Section bounds per segment and version; every code segment is rodata-first
- [x] `make all-versions` rebuilds `us` and `pal` byte-identically
- [x] Junk pads whose words decode as jumps out of every segment cut as `pad/` `textbin` pieces (4)
- [x] Segment ROM symbols (`seg2_ROM_START`, ...) named from the atlas (kind `segsym`)

Open from phase 1:
- [ ] Junk pads that do not break the link are still disassembled as code (phase 4/5 finds them all;
  cross-check against paperboy-n64's `garbage.py`)
- [ ] `.ctors`/`.dtors`-like tables at the end of main's `.rodata` (0x6B40–0x6BD0): what are they?
- [ ] Vtables in the `.rodata` regions (`{0, fn}` pairs): label them (phase 4/5)
- [ ] seg2/seg3 roles and names; seg3 `.data` junk vs real data
- [ ] `D_72C30` (physical address of `D_80072C30`): an atlas row computed from its symbol?
- [ ] `config/n64_fixed_syms.ld`: regenerate from spimdisasm if symbols are missing

## 2. Compiler identification
- [ ] Probe functions: SN `cc1pln64`/`cc1n64` 2.7.2 Build 0001 vs 2.8.1 Build 4.0.0010
  (paperboy-n64, Lego Racers); flags; assembler (modern-asn64)
- [ ] C++ specifics: mangling, vtable layout, `__builtin_new`/`delete`, exceptions off?

## 3. Library identification
- [ ] libultra version; libmus/libnaudio; libc; C++ runtime; libgcc; RSP microcode

## 4. Cross-version mapping
- [ ] Port `version_map.py`/`data_map.py`; atlas rows for every function and data label

## 5. TU boundaries
- [ ] Junk pads everywhere; `.rodata`/`.data`/`.bss` per TU

## 6. C skeleton
- [ ] `gen_c.py` for C++ TUs (`.cpp` of `INCLUDE_ASM`); libraries from source/archive; `make progress`
