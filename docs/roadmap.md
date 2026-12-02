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
- [ ] Junk pads that do not break the link are still disassembled as code (phase 4 lists them in
  `research/version_map/pads_<ver>.tsv`; phase 5 cuts them; cross-check against paperboy-n64's
  `garbage.py`)
- [x] `.ctors`/`.dtors`-like tables at the end of main's `.rodata` (0x6B40–0x6BD0): the static
  constructor/destructor lists (phase 5, `docs/rom_layout.md`)
- [ ] Vtables in the `.rodata` regions (`{0, fn}` pairs): label them (phase 4/5)
- [ ] seg2/seg3 roles and names; seg3 `.data` junk vs real data
- [ ] `D_72C30` (physical address of `D_80072C30`): an atlas row computed from its symbol?
- [ ] `config/n64_fixed_syms.ld`: regenerate from spimdisasm if symbols are missing

## 2. Compiler identification
- [x] ROM evidence counted (`docs/compiler.md`): `jr $ra` slots mostly filled (2.8.1/egcs sign)
- [x] SN "2.8.1 SN32 BUILD 4.0.0010" `cc1pln64` `-O2 -G0` + asn64 (emulated, and the real ASN64
  2.78): 8/8 probes (main, seg2, seg3; free functions and C++ methods), `pal` too. SN 2.7.2 Build
  0001 1/8, KMC 1/8
- [x] C/C++ pipeline in the Makefile; `tools/compare_func.py` (C++: `mangled:rom` pairs) reads it
- [x] Two splat boundary misses found by the probes: `func_8004AD70` (an `alabel`),
  `func_8004AE98` (merged into its predecessor); atlas rows added

Open from phase 2:
- [ ] `-O2` vs `-O3`: look for inlined small static functions
- [ ] Builtins (`sqrtf`/`fabsf` as calls or inline? 50 `sqrt.s` in game code)
- [ ] C++: exceptions/RTTI (none seen), vtable/destructor conventions (paperboy-n64's notes)
- [ ] First real C++ TU (phase 6): check `.rdata` → `.rodata`, INCLUDE_ASM and the
  modern-asn64 switches (`--keep-commons`, `--bss-align4`) end to end
- [ ] Junk-filled linker pads: which linker (psylink version)?

## 3. Library identification
- [x] libultra 2.0J `libgultra_rom`: 130 objects in `.text` (`pal` 132), cut and named in every
  version (`tools/ultralib.py scan`, `research/libs/README.md`)
- [x] libmus: 3.14 with `SUPPORT_NAUDIO`, all 135 functions exact with the game's compiler
- [x] n_audio (the `n_gaudio_sc` source): 29 objects inside game code; 50/52 functions
  exact, three objects are a different revision (`lib/n_audio/README.md`)
- [x] libgcc 2.8.1: `__divdi3`, `__udivdi3`, `__umoddi3`, `__builtin_vec_new`/`delete`, exact
  (`lib/gcc/src/libgcc2.c`)
- [x] libc: the developer's MSVC-style C runtime, one object (names tentative)
- [x] RSP: `rspboot`, F3DEX2.NoN fifo 2.08, `n_aspMain` (text and data pieces, segment symbols)
- [x] Every junk pad around the library objects cut (`pad/` pieces, 29); seg2/seg3 hold no library code
- [x] modern-asn64: 32-bit `li`/`la` count as two instructions in the hi/lo hazard

Open from phase 3:
- [ ] Vendor libmus/n_audio source and link libultra from the archive (phase 6); port the rest of
  `tools/ultralib.py` (check/apply/objs/pieces assume a text-first layout)
- [ ] libultra statics and data/bss objects; libultra/libmus/n_audio `.rodata`/`.data`/`.bss` pieces
- [ ] The 0x60 zero bytes inside libultra (`pad/main_80062E00`): a zero-filled object?
- [ ] `n_alSynSetFXtype`, `_n_timeToSamples`: the n_audio revision the game has
- [ ] `nnsched` (Nintendo's kantan-demo scheduler, C++) and the game's `__builtin_new`/`delete`:
  game code with SDK-sample names (phase 8)
- [ ] Lego Racers: measure the shared engine code (coddog / function cross-match)
- [ ] splat `gfx_ucode: f3dex` → `f3dex2` once display lists are disassembled

## 4. Cross-version mapping
- [x] `tools/version_map.py`: one atlas row per function with both addresses (6104
  paired, 7 `pal`-only, after the phase 5 fixes); re-cuts splat's functions the same way in both versions
  (data pointers, returns, junk heads/tails/fragments; `docs/rom_layout.md`); 388 `us` and 393
  `pal` junk pads listed in `research/version_map/pads_<ver>.tsv`
- [x] `tools/data_map.py`: 2954/2962 `.rodata`, 400/400 `.data`, 163/163 `.bss` labels
  paired, mostly by code evidence; code inside junk pads ignored
- [x] Mapping converges: a second `--apply` after re-splitting adds nothing; both versions match
- [x] `docs/version_diffs.md`: the differing functions; `pal`-only `osViSetYScale`/`osAfterPreNMI`
  rows (`lib_text.py` now reads every version's libultra members)

Open from phase 4:
- [x] Junk the pad checks missed (phase 5): the four `us`-only 2-word pieces (stray jumps, stale
  epilogues), two seg3 heads (`func_80140630`, `func_80147E30`); the `pal` setter
  `func_pal_800DFCB8` is real (a pad must end where the next function starts aligned in both versions)
- [x] Local labels were never parsed (`  .Lxxx:` is indented), so branch checks did nothing: real
  functions were split at early returns (109 placeholder rows pruned, e.g. pieces of `memcmp`,
  `atof`); pieces that branch into each other are joined, junk heads/tails excluded
- [ ] Splat still splits a few functions at entries of jump tables it misses (`D_800B5738`):
  name those tables `jtbl_` in the atlas before C (phase 6)
- [ ] Unreferenced well-formed small functions inside pad runs, identical in both versions (e.g. `jr
  $ra; sw $a1, 0x190($a0)` after `func_800D71AC`): real methods or stale copies? Cut as junk for now
- [ ] ~15 `imm` pairs differ only in `%lo` offsets splat left unsymbolized (hi/lo pairs it did not
  resolve): symbolize them once TUs are cut
- [ ] `D_800B67C0`/`D_800B67F0` (`us`) vs 0x800B6890/0x800B68DC (`pal`): pair by hand once the
  changed function using them is read
- [ ] Labels inside big `.data` blocks (vtables, tables) beyond the ones code refers to (phase 5)
- [ ] What the `pal` changes do (`docs/version_diffs.md`): the class that grows by 4 bytes, the
  extra switch case, 110 → 112

## 5. TU boundaries
- [x] Every junk pad in game `.text` cut as a `pad/` piece; the runs between them are 258 game TUs
  (`src/<seg>/tu_<us rom>`: main 93, seg2 138, seg3 27), status `coarse` (`tools/tu_split.py`,
  `research/tu/*.spec`); both versions agree on every cut
- [x] `.rodata`/`.data`/`.bss` per TU (`tools/tu_owner.py`, `tools/sect_split.py`): 251/135/35
  pieces per version; `.rodata` is file-local but for 4 vtables; libgcc `.rodata` before libultra's
- [x] Linker-built constructor/destructor lists found (end of main and seg2 `.rodata`, 0x10 slots):
  data-only TUs `link/*` (answers the phase 1 question)
- [ ] Cuts without a pad (an object ending on a 0x10 boundary): semantic review of the 745
  candidate starts `tools/tu_scan.py` lists (`research/tu/scan/`), with call graphs and strings
- [ ] libultra/libmus/n_audio/libc `.data`/`.bss` owners from the library objects (phase 6), not
  from the monotone assignment
- [ ] `D_800B1700` (seg2's start, used by `boot/entry` and the seg2 loader) as a linker symbol

## 6. C skeleton
- [ ] `gen_c.py` for C++ TUs (`.cpp` of `INCLUDE_ASM`); libraries from source/archive; `make progress`
