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
- [x] Vtables in the `.rodata` regions (`{0, fn}` pairs): label them (phase 4/5)
- [x] seg2/seg3 roles and names; seg3 `.data` junk vs real data
- [x] `D_72C30` (physical address of `D_80072C30`): an atlas row computed from its symbol?
- [ ] `config/n64_fixed_syms.ld`: regenerate from spimdisasm if symbols are missing

## 2. Compiler identification
- [x] ROM evidence counted (`docs/compiler.md`): `jr $ra` slots mostly filled (2.8.1/egcs sign)
- [x] SN "2.8.1 SN32 BUILD 4.0.0010" `cc1pln64` `-O2 -G0` + asn64 (emulated, and the real ASN64
  2.78): 8/8 probes (main, seg2, seg3; free functions and C++ methods), `pal` too. SN 2.7.2 Build
  0001 1/8, KMC 1/8
- [x] C/C++ pipeline in the Makefile; `tools/compare_func.py` (C++: `mangled:rom` pairs) reads it
- [x] Two splat boundary misses found by the probes: `free__8HeapPooll` (an `alabel`),
  `maxFreeSize__8HeapPool` (merged into its predecessor); atlas rows added

Open from phase 2:
- [x] `-O2` vs `-O3`: the game is `-O3` (pass 19)
- [ ] Builtins (`sqrtf`/`fabsf` as calls or inline? 50 `sqrt.s` in game code)
- [x] C++: exceptions/RTTI (none seen), vtable/destructor conventions (paperboy-n64's notes)
- [x] First C++ TU (phase 6): INCLUDE_ASM/INCLUDE_RODATA stubs through `cc1pln64` end to end (all
  game TUs); real C++ code is phase 7 (open from phase 6)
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
- [x] Build libmus/n_audio from source and link libultra from the archive (phase 6); the
  check/apply/objs/pieces of `tools/ultralib.py` replaced by `tools/lib_syms.py`/`lib_member.py`
- [x] libultra statics and data/bss objects; libultra/libmus/n_audio `.rodata`/`.data`/`.bss` pieces
  (phase 6, from the objects)
- [ ] The 0x60 zero bytes inside libultra (`pad/main_80062E00`): a zero-filled object?
- [ ] `n_alSynSetFXtype`, `_n_timeToSamples`: the n_audio revision the game has
- [ ] `nnsched` (Nintendo's kantan-demo scheduler, C++) and the game's `__builtin_new`/`delete`:
  game code with SDK-sample names (phase 8)
- [ ] Lego Racers: measure the shared engine code (coddog / function cross-match)
- [ ] splat `gfx_ucode: f3dex` → `f3dex2` once display lists are disassembled

## 4. Cross-version mapping
- [x] `tools/version_map.py`: one atlas row per function with both addresses (5985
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
- [x] Branches to a function name were not seen either: a placeholder row at a branch target (an
  early return, a missed jump table's case such as `D_800B5738`'s) kept splat splitting there. Such
  pieces are joined now (120 more rows pruned; a start named from source, like libultra's
  `send_mesg`/`handle_CpU`, which `exceptasm.s` branches to, stays)
- [ ] Unreferenced well-formed small functions inside pad runs, identical in both versions (e.g. `jr
  $ra; sw $a1, 0x190($a0)` after `func_800D71AC`): real methods or stale copies? Cut as junk for now
- [ ] ~15 `imm` pairs differ only in `%lo` offsets splat left unsymbolized (hi/lo pairs it did not
  resolve): symbolize them once TUs are cut
- [ ] `D_800B67C0`/`D_800B67F0` (`us`) vs 0x800B6890/0x800B68DC (`pal`): pair by hand once the
  changed function using them is read
- [x] Labels inside big `.data` blocks (vtables, tables) beyond the ones code refers to (phase 5)
- [ ] What the `pal` changes do (`docs/version_diffs.md`): the class that grows by 4 bytes, the
  extra switch case, 110 → 112

## 5. TU boundaries
- [x] Every junk pad in game `.text` cut as a `pad/` piece; the runs between them are 258 game TUs
  (`src/<seg>/tu_<us rom>`), (`tools/tu_split.py`, `research/tu/*.spec`); both versions agree on
  every cut
- [x] `.rodata`/`.data`/`.bss` per TU (`tools/tu_owner.py`, `tools/sect_split.py`): 314/151/35
  pieces per version; `.rodata` is file-local but for vtables and shared tables; libgcc `.rodata`
  before libultra's
- [x] Linker-built constructor/destructor lists found (end of main and seg2 `.rodata`, 0x10 slots):
  data-only TUs `link/*` (answers the phase 1 question)
- [x] Junk in `.rodata`/`.data` pads marks object ends too (`tools/sect_junk.py`): 181 boundaries (182 with `D_800B5288`),
  all between two TUs' pieces after the cuts below
- [x] Review pass, 6 workers (`research/tu/review/batch_*.md`, evidence sheets from
  `tools/tu_evidence.py`): 50 cuts without a pad (`research/tu/review_cuts.spec`; 13 placed by
  junk alone, the rest `open+` with class/data/call-graph evidence) → 308 game TUs
- [x] The 12 `candidate` TUs resolved (`research/tu/review/candidates.md`): 12 more cuts (junk
  placed by class/data evidence, two `open+` with class evidence, one by heap-id `.data` slots)
  → 320 game TUs (main 122, seg2 163, seg3 35), all `split`; 5 cuts only semantics support are
  not made and stay in the TUs' notes (`tu_7FE0`, `tu_8F360`, `tu_B38C0`, `tu_E4630`, `tu_BE2F0`)
- [x] Splat labels that ran into the junk after them split (`sect_junk.py --apply`, 13 rows); a
  vtable's owner is the TU of the methods only it holds (`D_8012C920` → `tu_108580`, `_vt.12Unk_800B57B8`
  → `tu_9E2B0`); a TU change right after junk is preferred; `tu_scan.py` counts a vtable as used
  by its own methods. No vtable's own methods span two TUs but `_vt.12Unk_800B1938` (`tu_85BC0` and
  `tu_86D20`, a pad apart)

Open from phase 5:
- [x] `D_80127950`…`D_80127974` now `tu_9FDA0`'s, `D_80127AC0` `tu_A2470`'s (vtable/table rule)
- [x] `.data` owners still questioned: `D_800740B0` (`tu_3B720`?), the unreferenced 0x1000-byte
  cosine table inside `D_8006B5E0` (0x8006B5F0, now `tu_DD50`'s; `tu_E2C0`'s first `.data`?)
- [x] `D_80148214`: raw pointers into `tu_102110`'s `.rodata` strings, which have no labels
  (shiftability); `D_80129690` is the string ": unable to find jointed model", shown as words
- [x] Name evidence from the review (purpose blocks of `research/tu/review/batch_*.md`): chunk-file
  loaders (`.adb`, `.gdb`, `.sdb`, `.emb`, `.ceb`, `.cdb`, `.wdb`, `.mab`, `.bvb`, `.idb`, `.mdb`),
  the scheduler from SDK `sched.c` (`tu_7660`), the controller/Pak thread (`tu_477C0`), heap
  (`tu_4B2F0`), operator new/delete (`tu_4BF70`), the player class (`tu_CA860`): phase 8
- [x] libultra/libmus/n_audio `.data`/`.bss` owners from the library objects (phase 6), not
  from the monotone assignment; libc keeps the assigned ones until it is C
- [x] `D_800B1700` (seg2's start, used by `boot/entry` and the seg2 loader) as a linker symbol:
  the linker script's own `seg2_VRAM`, like `seg3_VRAM`
- [x] References that held only by position: the boot stack's end (`gBootStack + 0x2000`), the end of
  seg2's constructor list (`seg2_DTORS_START`, was the address of `GameSession::runFrame`), the
  microcode ends (atlas kind `end`: labels in their objects)

## 6. C skeleton
- [x] Game TUs are `cpp` subsegments: `src/<seg>/tu_<rom>.cpp` of `INCLUDE_ASM`/`INCLUDE_RODATA`
  stubs written by `tools/gen_c.py` (`--check` in `make lint`), `.rodata` from the
  C++ object (`.rodata` subsegments), `.data`/`.bss` still splat asm. Loose `.rodata` stubs go
  where every version's `.rodata` stays in address order (splat migrates some labels in one
  version only). `tools/tu_split.py` keeps the block's type; `version_map.py` reads only `.text`
  of the function files
- [x] Jump-table junk: `jtbl_800B5268` sized, its junk tail `D_800B5288` (`docs/rom_layout.md`)
- [x] libgcc from `libgcc2.c` (five `c` TUs, wrappers with `-DL_<member>` as defines), exact; the
  game's `__builtin_new`/`__builtin_delete` named from the members' relocations
- [x] libc: a `c` TU of stubs
- [x] libmus from the 3.14 source (`-DSUPPORT_NAUDIO`), every section from its objects:
  `tools/lib_syms.py` places a library object's sections and symbols from the ROM's relocations,
  checks the config pieces (the `player_fx` `.data` start was 0x60 late), and names the atlas
  (64 rows, status `lib`); the linker's padding after each section is a `pad/` piece
  (`rodatabin`/`databin`/`bss`, 7 TUs); `tu_owner.py` keeps `lib/` and `pad/` owners
- [x] `const_syms.ld` is linked; a `const` row may alias a label (`sinf`, `rspbootTextEnd`)
- [x] n_audio from the reference source plus three changes (`tools/setup/setup_libmus.py`:
  two functions reordered, two made `__inline__`), all 29 objects exact in every section;
  `lib_syms check` also compares `.text` and the `.rodata`/`.data` bytes, places unaddressed
  sections in link order and reports junk after an object's `.text` (one pad, `pad/main_8000BD48`)
- [x] `tu_D260` cut at `func_8000C6C0` (`research/tu/phase6_cuts.spec`): its 12 stub methods
  have their own vtable `_vt.12Unk_800009F0` (after `n_synthesizer`'s `.rodata`, which the asm piece had
  swallowed) and junk after it; `tu_owner.py`: a table whose slots are all one TU's (a base
  class's own vtable) goes with that TU, and library labels are pinned in the assignment
- [x] `data_map.py` refuses an ELF whose ROM doesn't match (its symbol addresses would be wrong)
  and leaves labels inside library objects built from source and pads to `lib_syms.py`
- [x] libultra linked from the 2.0J archive (`ultralib` segments, `tools/lib_member.py`), all
  130/132 members exact in every section (`lib_syms check`); five data-only members placed
  (`libm_vals`, `vitbl`, three `vimode*`); commons in `lib/libultra/commons/<object>` `.bss`
  pieces (the SN linker's placement: after the first declaring object's statics); the SN
  linker's common-plus-alignment `R_MIPS_32` emulated (`lib/libultra/README.md`); `sinf` no
  longer a const alias
- [x] `make progress` (`tools/progress.py`): measures a verified build only;
  classes matched (C/C++), draft, asm, hand (boot stub), ultralib (archive); pads and RSP not counted

Snapshot at the end of phase 6 (`tools/progress.py`, both versions): 10.3% of code bytes done
(`us` 426/5986 functions, `pal` 428/5993): every library but libc (libultra from the archive 6.4%,
libmus/n_audio/libgcc from source 3.8%) and the boot stub; game code 0% (321 TUs, all asm); libc asm.

Open from phase 6:
- [x] First real C++ TU (phase 7): `tu_D260`, its vtable compiled into `.rodata` (modern-asn64
  maps `.rdata`), the junk after it a `pad/` piece (`tools/obj_fit.py`)
- [x] The modern-asn64 switches (`--keep-commons`, `--bss-align4`) and a C++ `.data`/`.bss` from
  the object end to end (the first TU that defines its data in C)
- [x] `gen_c.py --check` recognizes `Class::method(` definitions, placeholder methods with asm
  labels, and mangled atlas names (ctor, dtor, method, vtable)
- [ ] libc `.data`/`.bss` owners come from the assignment until libc is C
- [x] Still open from phase 5: `D_800740B0`, the cosine table in `D_8006B5E0`, `D_80148214`,
  `D_80129690`, `D_800B1700` as a linker symbol; from phase 3: the 0x60 zero bytes
  `pad/main_80062E00`

## 7. Decompilation passes
- [x] C++ conventions: unknown classes `Unk_<vtable vram>`; unnamed methods keep `func_<vram>`
  through asm labels; ctor/dtor/vtable mangled with the class name (`atlas/README.md`)
- [x] First C++ TU matching in every version: `tu_D260` (12 empty virtuals and their vtable)
- [x] `tools/obj_fit.py`: a compiled section that ends before its piece gets a `pad/` row
- [x] paperboy-n64's class map (`research/pn64/`): 114 classes, Lego Racers/behaviour names kept
  (`tentative`), nicknames → `Unk_<vtable>`; 478 names imported (vtables, ctors, dtors, named
  methods, `__pure_virtual`); tools accept `.`/`$` in symbol names (`_._6GolApp`)
- [x] paperboy-n64's headers ported to `include/types/` (`research/pn64/port_headers.py`): 59
  headers, 918 methods with asm labels from the ROM's vtables; vtables, ctors and dtors renamed
  where the ROM shows paperboy-n64's anchors were wrong (four ctor-stored vtables, `GolImgFile`'s
  vtable, four destructors); `lib/libc/src/libc.h` (the SDK's GCC headers in `extern "C"`) and
  `UNK` (`types/unknown.h`) included by `common.h`; `gen_c --check` maps a method's identifier to
  its label through the headers
- [x] `tu_D2C0` (`GolApp`, 29 functions, its vtable, and the local copies of an embedded file
  class's vtable and destructor) ported from paperboy-n64, matching in every version; C++ is
  preprocessed with line markers (`#pragma interface` scope); `obj_fit --apply` fills every
  version
- [x] Worker setup: `tools/setup/worktree.sh` (a worktree links the ROMs, SN kits and ultralib
  from the main checkout), `make check-nm` (compiles `NON_MATCHING` drafts),
  `docs/nonmatching.md` and `research/nonmatching/tiers.csv`, TU notes template
  (`research/decomp/README.md`); `atlas.py lint` fails on stale generated symbol files
- [x] Pass 1: paperboy-n64's matched C++ ported (7 workers, `research/decomp/pass1.md`): 76 game TUs and libc,
  1,350 functions matching (libc included), 14 `NON_MATCHING` drafts (tiers 1–3), with notes per TU
  (`research/decomp/`). Game code: 1,398 / 5,536 functions matched (25.3%), 18.4% of code bytes;
  61 game TUs fully matched. Merged with 42 renames (`__assert`, math helpers, GolStringTable /
  GolFileParser / controller methods, all `tentative`); compiler findings in `docs/compiler.md`;
  `compare_func` defaults to sn281; `sect_split` takes every section of a TU with no stubs left
  from its object (its C defines its data)

  | Worker | TUs | Matched | Drafts | Still asm |
  |---|---|---|---|---|
  | W1 streams, files | 12 | 145 | 2 | 0 |
  | W2 input, heap, libc | 8 | 186 | 2 | 17 |
  | W3 render, surfaces | 10 | 234 | 2 | 0 |
  | W4 images, textures, fonts | 10 | 188 | 4 | 16 |
  | W5 camera, entities | 10 | 197 | 0 | 22 |
  | W6 models, geometry | 9 | 194 | 0 | 0 |
  | W7 app, game, audio | 18 | 206 | 4 | 99 |

  Open from pass 1:
  - [x] TU cuts: `tu_7FE0`'s static init/fini (`func_80007898`, `func_800078B8`) sit mid-TU and
    `"game.jam"` is 16-aligned, so cuts before `func_80007660` and `func_80007A60` (then
    `func_800078DC`, `__assert`, `func_800079F4` are inline bodies of the middle TU);
    `tu_D730`'s `func_8000CB30`/`func_8000CB60` (global ctor/dtor of `D_80079460`) probably end
    `tu_D2C0`
  - [ ] `pad/main_80070B94`: 0x200C zero bytes cut by hand after `tu_29ED0`'s `.data`, probably
    an unreferenced 0x2000-byte object of `tu_29ED0`, `tu_2A4A0` or `tu_2A500`
  - [ ] `D_8006F628` (`tu_18120` `.data`) points at the charset string in `tu_17910`'s `.rodata`:
    check the owners
  - [x] Reported class changes: `SceneRenderer` is `GolRenderDevice` (`GolWorldEntity::vfunc8`,
    `GolBillboard`); `GolRenderDevice::vfunc35/41/43` take the entity; `GolWorldEntity::vfunc6`
    takes a `FrustumData*`; `Unk_80003278` embeds an `Unk_800025D0` at +8 (and
    `Unk_80000B78::inner`/`subA8` are probably one member); `Unk_80003BF8::vfunc1(s32)` and
    `vfunc8(Unk_80004100*)` (then `func_8003D240`, `func_8003D99C`); `GolApp::unk70` is an
    `Unk_800025D0`/`GolCommonDrawState`; `GolStream::setCurrentDir`'s inline body belongs in
    `gol_stream.h` (now in `tu_9E10` and `tu_7FE0`); `Unk_80002918` carries
    `Unk_8002BD80`'s constructor label; `Unk_80016840` is probably `GolDisplaySurface`
  - [x] `HeapPool::alloc`/`bind` (`tu_4B7D0`): paperboy-n64's C matches now that `__assert` has a
    row (then `D_80005410` literal + `RODATA_JUNK`, `obj_fit --apply`)
  - [x] `GolNameTable::init` (`init__12GolNameTableUl`'s draft) and other inline placeholder methods need
    real names before they can be emitted (an asm-labelled inline is never emitted)
  - [x] Names proposed, not applied: `func_80046E40` (controller thread entry), `func_800473B8`
    (sets the per-read callback), `func_8004A00C` (a static qsort comparator)
  - [x] Leftover paperboy-n64 nicknames: `otter.h`/`marsupial.h` → `unk_800051A0.h`/
    `unk_80003978.h`, `DingoFrustumResult`/`BunyipTrack` → `GolWorldEntity_FrustumResult`/
    `GolTexture_Track`, eleven animal include guards, `otter` parameters → `pakFile`
  - [x] Lego Racers N64 decomp checked (all three branches): it has none of the `Gol*`/`Gdb*`/
    `Cmb*` names (`research/pn64/README.md`)
  - [ ] Check those names against the Lego Racers PC executable paperboy-n64 used (not on this
    machine)
  - [x] `osWritebackDCache`/`osInvalDCache` implicitly declared in `tu_2C6A0`/`tu_49630`: include
    libultra's header in `extern "C"` (`include/ultra_gu.h` pattern)
  - [ ] Tools: `gen_c --check` doesn't know implicit destructors; lint `EXTERN_FUNC` misfires on
    `extern "C" void f() {` when the next statement ends in `);`; workers need their own
    scratchpad subdirectory
- [x] m2c context for C++: `tools/m2c_ctx.py` compiles every `include/types/` header with `-g`
  and turns cc1pln64's SDB records into C structs with the compiler's own offsets (bases
  flattened, `vtbl` typed per class with the ROM's slot names, nested and anonymous types
  resolved), plus libultra/libc, the `extern "C"` declarations of `src/**/*.h` and 1,369 method
  prototypes with `this`, each checked by m2c's parser; `tools/m2c.py FUNC` runs m2c with it and
  the TU's rodata
- [x] Pass 2: the main segment's remaining asm (6 workers, `research/decomp/pass2.md`), new C++
  from m2c drafts with the generated context. Main's asm went from 854 functions to 178; game
  code is 2,078 / 5,539 functions matched (37.5%, was 25.3%), 27.7% of code bytes (was 18.4%),
  91 `NON_MATCHING` drafts; 89 game TUs fully matched (was 61). Merged with 70 renames (the new
  classes' vtables, constructors and destructors; `TiledSurface`'s; the SDK scheduler,
  `nnsched.c`, `named`), after which 19 drafts that only waited for their names are C++. Pass 1's
  open class items are closed (`SceneRenderer` is `GolRenderDevice`, `GolApp::unk70`,
  `Unk_80016840` is `GolDisplaySurface`, `Unk_80003278` embeds its draw state, `Unk_80003BF8`'s
  slots, `HeapPool::alloc`/`bind`, `GolStream::setCurrentDir` in its header, the cache calls,
  `D_8006F628`'s owner). Tools: `tools/merge_resolve.py` (worker merges and their audit);
  modern-asn64 aligns `.lcomm`/`.comm` objects of 16 bytes or more to 16, as ASN64 does

  | Worker | Subsystem | Matched | Drafts | Still asm |
  |---|---|---|---|---|
  | W1 | system, math, heap, game data, Controller Pak | 86 (+6 after renames) | 10 | 37: `tu_4C630` (15, analysed), sound front end waiting on W5/W6 classes, static init/fini |
  | W2 | databases, strings, fonts | 81 | 12 | 13: `tu_2DC10` (not started; waits on `TiledSurface`), `tu_18120`'s static init/fini |
  | W3 | images, model animation, materials, model files | 128 (+4) | 19 | 12: 7 display-list builders in `tu_2F750`, 3 in `tu_3C030`, static init/fini |
  | W4 | the N64 render context, clipping | 120 | 11 | 1 (a local destructor copy; `tu_318E0` closes with `func_80034F64`) |
  | W5 | camera, transforms, scene objects, sound effects | 129 (+7) | 25 | 24: `tu_39890`'s factory slots |
  | W6 | audio: songs, banks, voices, listener | 131 (+7) | 13 | 0 |

  Open from pass 2:
  - [x] TU cuts with evidence: `tu_7FE0` before `func_80007660` and `func_80007A60` (static
    init/fini mid-TU, `"game.jam"` 16-aligned); `tu_4BF70` at 0x4BF90 (its first function is
    `D_800768F0`'s static constructor); `tu_D730`'s static ctor/dtor are a TU of their own
    (0xD79C); `tu_18120` before `func_80018F90`; `tu_1AA60` at 0x1B9A0 (static init/fini
    `func_8001AD40`/`AD6C` mid-TU); `tu_1F7F0` probably at 0x205DC (its vtable sits between two
    functions' literals)
  - [x] Types to unify: `Unk_80025E7C_Item` is `WorldNode`; `Unk_80025E7C_Skeleton` is
    `Unk_80003140` (and W3's `Unk_8001EBF0`); `SceneTarget` is `GolModelEntity`; split
    `Unk_80024F30` into a node base and per-list classes (the seg2 class with vtable
    `_vt.12Unk_800BCE78`; `Unk_800BD420` may be it); `Unk_8004D350_Voice`/`_Listener` are views of
    `tu_4C630`'s voice class and `Unk_8003C700`; `Unk_800051A0_Sub` is `Unk_800050C0`;
    `Unk_8000C780` survives only as a forward declaration
  - [x] Reported class changes: `GolTransform` local/world matrices at 0x10/0x50 (lets
    `func_80037840`/`func_80037CCC` match); `GolCameraBase` `CameraWindow` and `Viewport`
    edges; `InputDevice::Callback` takes `InputDevice*`; `Unk_80004028` slots 1/5/6/9 (then
    three `tu_4C370` functions); `Unk_80128620` flags at 0x24C/0x250; `Unk_801274A0` +1 is the
    music volume; `CmbModelPartData::vec1`/`vec2` (a Vec3f and a sphere); `GolModelBase::vfunc9`'s
    arguments; `GolMaterial::linked` is its texture and `FennecEntry` a `GolMaterial`;
    `GolSurface`/`GolStream`/`HeapPool` inline accessors (now file-local copies); `tu_2A500`
    should pass `&D_80072BA0`; which argument of `func_8004DBAC` is the name (W5's method vs
    W6's call)
  - [x] Data owners: `D_8006F5F8` is an address (the boot stack's end), not an object;
    `D_80076D40` sits in `tu_4C630`'s piece but is `tu_4D0D0`'s
  - [x] Parked for emission order: `Unk_80003140`'s constructor/destructor (`tu_38440`);
    `tu_318E0`'s `vfunc1` and constructor (wait for `func_80034F64`); `tu_49D50`-style key
    functions; `tu_1F7F0`'s vtable behind `#pragma interface`
  - [x] Game bugs seen: `func_80031B58` gives the pre-NMI thread its stack base as the top;
    `func_800383C0` may use an uninitialised TMEM address (start `docs/game_bugs.md`)
  - [ ] Tools: `gen_c`'s label regex misses parameters with parentheses (`f32 (*m)[4]`);
    `compare_func -D NON_MATCHING` fails when a draft emits a symbol that is also a stub, and
    `check-nm` doesn't assemble; `tools/m2c.py` with several functions sometimes prints nothing; a
    TU-object-vs-ROM comparer by atlas address; m2c context: seg2 globals untyped, `UNK` slots
  - [ ] Worker briefs: edits to another worker's file are refused by the permission check, so a
    brief should list the cross-TU edits a worker may make, or the coordinator makes them
- [x] Pass 3: main's last asm, pass 2's open items, the first third of seg2 (7 workers,
  `research/decomp/pass3.md`). Game code is 2,848 / 5,539 functions matched (51.4%, was 37.5%),
  36.0% of code bytes (was 27.7%), 139 `NON_MATCHING` drafts; 145 game TUs fully matched (was
  89). Asm left: main 107 stubs (most inside drafts), seg2 1,880, seg3 710. Cuts: `tu_7FE0` →
  `tu_7FE0`/`tu_8260`/`tu_8660`, `tu_4BF70` → `+tu_4BF90`, `tu_18120` → `+tu_19B90`, `tu_1AA60` →
  `+tu_1B9A0`; `tu_D730` and `tu_1F7F0` are not cuts (0xD79C and 0x205DC are not 16-aligned
  object starts; notes). Merged with 145 renames (the new classes' vtables, constructors,
  destructors), after which 55 drafts that only waited for their names are C++. Pass 2's type
  unifications and most of its class changes are closed (`Unk_80003140`, `Unk_800BD420`,
  `GolModelEntity`, `GolTransform`, `GolCameraBase`, `CmbModelPartData`, `GolMaterial`, the
  device's resource lists, `Unk_8004C158`, `Unk_800050C0`); `docs/game_bugs.md` started.
  Tools: the C++ rule and `check-nm` fail on a call to an undeclared function (cc1pln64 compiles
  it as an implicit `int f(...)` with a warning, and the code changes); `check-nm` assembles;
  `compare_func -D NON_MATCHING` drops stubs the draft defines; the m2c context degrades
  unknown types in extern declarations (0 rejected)

  | Worker | Subsystem | Matched | Drafts | Still asm |
  |---|---|---|---|---|
  | M1 | main: system, heap, data, Controller Pak, fonts, audio; 3 cuts | 43 (+5 after renames) | 2 | 12: four static ctor/dtor pairs (order), `func_8002D010`, `func_8003DCA4`, `tu_48AD0`'s pal junk |
  | M2 | main: images, models, render, scene; 1 cut, type unifications | 29 | 12 | 2 (`tu_1AA60`'s static init/fini) |
  | S1 | seg2 engine entities, `.bdb`/`.idb`/`.mdb`/`.sdb` | 125 | 15 | 2 (local destructor stubs) |
  | S2 | seg2 containers, name tables, script readers | 118 (+2) | 1 | 19: `tu_8BA90`, `tu_8E850`, `tu_8AF90` not started; `func_800C5610`, `tu_8F7D0` |
  | S3 | seg2 track objects, world objects | 154 (+1) | 10 | 7 (`tu_90C10`, globals and classes without headers) |
  | S4 | seg2 game states, level table | 103 (+19) | 7 | 29: `tu_94AA0` (20), `tu_88A80` (5, seg3 movie classes) |
  | S5 | seg2 `tu_E1460` effects, `Master.EDB` | 145 (+28) | 11 | 22: `tu_E0240` (17), five float-heavy |

  Open from pass 3:
  - [x] Cut `tu_E5AB0` at 0xE7450 (`GolBoundedEntity`, now `tu_E7450`; pass 4); `tu_E4630` (two record classes) has no section
    evidence
  - [x] Static constructor/destructor pairs: cc1pln64 `-O2` emits `_GLOBAL_.D` before
    `_GLOBAL_.I`, the ROM has the constructor first (four pairs in main); only `-O3`/
    `-finline-functions` flips it, and that reverses the whole TU
  - [x] Types to unify: ~~`Unk_801274A0` is `Unk_800CE964`~~ (pass 4); `Unk_800CAA20` (S5's view) is
    probably `Unk_800C87D8`; `Unk_800300CC` is `Unk_800BCC90` and `Unk_8011DC28_Node` its
    `_Leaf`; rename the types `Unk_80024F30` → `Unk_800BCE78` and `Unk_800316E4` → `Unk_800BCB00`;
    `Unk_80002AC8` derives from `Unk_800BCE78`; ~~the player derives from `Unk_800B4700`~~ (pass 4:
    `Unk_800BA688 : Unk_800B9300 : Unk_800B8BC8 : Unk_800B4700`); `func_800CAAAC`'s colour
    has a constructor (S4; S1's `Unk_801215CC`?), declared `ColorRGBA` for now
  - [x] Class changes: `Particle` age/lifetime/material/next at 0x34–0x40; `GolMaterial::unk14`
    an 8-byte name copied as a struct; `GolMaterial::func_80020FA4`'s context is the device;
    `GolApp::unk78` is a `GolRenderDevice*`; `GolModelEntity::overrideAnim[0]` a
    `GolModelMaterialTable*`; `Unk_8011AFC4` `char name[8]` at 0x14; `GameSubContext` 0x12C a
    flag (pass 4); `Unk_800023D0::vfunc11`'s return; ~~`Unk_800CDEF0`'s fields, `D_80127950`
    (`Unk_800DA834*`), `D_801274D0` (`Unk_800CFBA0*`, not `Unk_800B49A4`)~~ (pass 4);
    `func_800081A0` (`Unk_800B1938*`)
  - [x] Data owners: ~~`D_80129580`, `D_80129590`, `D_801294E0`, `D_800B1930`~~ (pass 4);
    `D_8006F5F8` (boot stack end) as `D_8006D5F8 + 0x2000` in `boot/entry.s`
  - [x] Vtable homes: `_vt.12Unk_800031C0` moves to `tu_38BD0` (its key function), then
    `tu_39890`'s `vfunc1` and `.data`; `tu_318E0`'s pal 1.0f literal between its vtables
  - [x] Cleanups: ~~`tu_48AD0`'s `func_pal_80048A54`/`A5C` are pal linker junk~~ (pass 8: in `pad/main_80048A24`);
    the umbrella headers `tu_7FE0.h`/`tu_4BF70.h`/`tu_18120.h` (their includers move to the cut
    TUs' headers); S3's inline setters `func_800C867C`…`func_800C87AC` (mangled names in notes)
  - [ ] Tools: `tu_owner.py --apply` re-owns unrelated rows; `obj_fit --apply` adds no pad after a
    literal that ends mid-word (needs `RODATA_JUNK` first); `gen_c --check` should count an
    implicit destructor as defined with its class's vtable; modern-asn64 flushes `li.s` floats
    per function (ASN64 may pool them later)
- [x] Pass 4: the rest of seg2 (10 workers, `research/decomp/pass4.md`). Game code is 4,169 / 5,539
  functions matched (75.3%, was 51.4%), 49.0% of code bytes (was 36.0%), 348 `NON_MATCHING`
  drafts; 178 game TUs fully matched (was 145). Asm left: main 10, seg2 302, seg3 710. One cut:
  `tu_E5AB0` → `+tu_E7450` (`GolBoundedEntity`). Merged with 243 renames (vtables, constructors,
  destructors, inline members), after which 86 drafts that only waited for their names are C++
  (tu_B00E0's cheats whole). seg2's class tree is known: the game-object base `Unk_800B8BC8`
  (tu_BFF50, on `Unk_800B4700`), the script-driven round object `Unk_800B9300` (tu_C2F00) and its
  subclasses (the player `Unk_800BA688`, tu_CA860; the behaviour and effect classes tu_CFE20..
  tu_D9810), the UI element base `Unk_800B7570` (tu_AFA30) and the screen manager
  `Unk_800B6950`, the object manager `Unk_800B8730`, object descriptions `Unk_800C79C0`/
  `Unk_800F537C`, the route `Unk_800F79A8`, the round clock `Unk_800CFBA0`, input handlers
  `Unk_800B55D8` and camera drivers `Unk_800B4B20`. Corrections to the plan's map: tu_9E530 is the
  player's controls, tu_D9920 the path class. Merges were done one branch at a time by a merge
  agent (`research/decomp/merge_brief.md` pattern: the owner's header wins, the other side's code
  takes its names, casts where types still differ)

  | Worker | Subsystem | Matched | Drafts | Still asm |
  |---|---|---|---|---|
  | L | pass 3 leftovers, services, cut, seg2 open items | 237 of 308 in its TUs | 35 | 36 not started (`tu_8BA90` 14, `tu_88A80` 5 on seg3 classes, ...) |
  | P | physics, camera, input | 154 | 22 | 7 (three physics steps of 500–800 lines) |
  | U1 | the UI hub, Controller Pak menus | 123 | 28 | 44 (HUD drawing, screen manager, 15 factories) |
  | U2 | menus, headlines, cheats, UI commands | 92 | 8 | 79 (`tu_9F5C0`/`tu_9F7C0` 42, `tu_9FDA0` handlers 31) |
  | U3 | menu items, Controller Pak menu, tutorial, route map | 113 | 19 | 32 (`tu_A80B0`) |
  | G | game objects, collision grid, ground queries | 116 | 20 | 31 (`tu_BA380` factories) |
  | R1 | game-object base, object lists | 132 | 10 | 51 (47 in-class accessors, 4 in-class ctors/dtors) |
  | R2 | round object, descriptions, route | 174 | 51 | 1 (the 0x3568-byte script interpreter) |
  | R3 | the player, its controls | 176 | 7 | 6 (update, throw, events, physics step) |
  | E | behaviour/effect classes, path, text drawer | 163 | 27 | 15 |

  Open from pass 4:
  - [x] Class names against the rule (`atlas.py class-rename`, 6f879b7): the player
    `Unk_80128FD8` → `Unk_800BA688` (vtable), `Unk_800EB46C` → `Unk_800EB3C8`, `Unk_800EAEE4` →
    `Unk_800EAE7C`, `Unk_800F7678` → `Unk_800F79A8` (constructors; no vtables)
  - [x] Types to unify (pass 5: every class pass 4's notes named has one definition; the merges'
    casts are gone except real downcasts)
  - [x] `#pragma interface`/`implementation` layouts: tu_BFF50 switches to the ROM's layout once
    `func_800F9BF8`/`func_800F9EEC` match (frees 51 accessors; `vfuncNN__12Unk_800B8BC8` aliases
    go); tu_B4920 needs `Unk_800EF238_Entry` out of the interface header; `Unk_800B72C0`,
    `Unk_800B78B0`, `Unk_800B7DD8`, `Unk_800B1938`, `Unk_800BC810` vtables land in the wrong place
    when compiled; tu_8FDA0's inline setters `func_800C867C`..`func_800C87AC` (pass 3)
  - [x] TU sections: tu_CA860's `.rodata` starts at 0x800B9CC0 (a `D_800B9CC0` row), tu_B2220's at
    0x800B8040 (its step texts); `D_80127680` (in tu_9C470's piece, used only by tu_9D0B0's data);
    the owner of `pad/seg2_801294E4` (0x8C zero bytes); tu_86D20's `.rodata` starts 8-aligned
  - [x] Asm left in seg2 (302) by blocker: `tu_A80B0` (`GameSubContext` 0x188 a float, 0x18C/0x1A4
    `Vec3f`s; `Unk_800CAFA0` 0xBC; the render device behind `GolApp::unk78`); `tu_9F5C0`/`tu_9F7C0`
    (subclasses of `Unk_800B7570`, now merged); `tu_A2C70`'s and `tu_BA380`'s factories (seg3
    classes); the big state machines (`func_800FBA94`, `func_80109894`, tu_CA860's four, tu_98F50's
    three); L's ten unstarted TUs
  - [x] Tools: `atlas.py rename` rewrote a method's C++ name to its mangled name, and
    `reconcile` took ~10 minutes (both fixed in 6f879b7)
  - [ ] Tools: `merge_resolve.py header` re-adds free
    declarations of functions that became methods (`tools/drop_free_decls.py` removes them after);
    `obj_fit --apply` skips junk tails of 0x10 bytes or more; `compare_func` compares at linked
    addresses, so one grown function shifts every later comparison (a per-function compare
    against the ROM bytes); m2c: labels in delay slots, `this` dropped on methods, calls through
    vtables at non-zero vptr offsets
- [x] Pass 5: type cleanup after pass 4 (2 workers, `research/decomp/pass5.md`). Folded:
  `Unk_800CEAC0` into `Unk_800F1B78`, `Unk_800F252C` into `Unk_800B9300` (`func_800F252C` is an
  `Unk_800B8730` method), `Unk_800F3CE8` into `Unk_800C6CA0`, the `_Owner`/`_Parent` stand-ins into
  `Unk_800B8BC8`, `Unk_800B7570_Props` and the per-kind `_Desc` blocks into the record's properties
  block `Unk_800F1B78_Props` (Props2, Props4, Props5; its methods `func_800E7958`..`func_800E7A18`),
  `Unk_80004458_Base` into `InputDevice::Callback`. Typed: `D_80128710`, `D_801286E0`, the name
  table's values, `Unk_800CFC7C::arg`, `Unk_800B9300::target`, `Unk_800EFF10::world`
  (`Unk_800BB018*`), `Unk_800BC418::data`; `func_80100FF0`/`func_800EC374` return `s8`/`u8`. The
  `FIELD()` reads in tu_AFA30/tu_CA860 became fields. Nothing parked, no match lost. Kept on
  purpose: downcasts of list members to `Unk_800B9300*` (the factory also makes plain
  `Unk_800B8BC8`s), `(Unk_800BC8F8*)` on effect lookups, `(Unk_800BC418*)obj`, `(u8)` on
  `Unk_80113180::count` (the ROM reads the low byte of a word other code reads whole)
  Open from pass 5:
  - [x] The player's `unk234` (passed to `func_800EFCCC`) is an `Unk_800BB018*`, still `s32`;
    `GameSubContext::unk5DC` is a pointer typed `u32` (tu_CA860 reads +0x24 through `FIELD()`)
  - [x] Which properties-block kind "TIME" has (tu_A2C70 reads its 0x54 as Props3, a guess);
    Props3's 0x54 is an `f32`, 0x58 a `u8` (seg3 tu_102110)
  - [x] `func_800F8064` still differs after its call's third argument was fixed (frame 0x50
    larger, the flag test, registers)
- [x] Pass 6: seg3 (6 workers, `research/decomp/pass6.md`; merges in `pass6_merge_notes.md`).
  Game code is 4,822 / 5,539 functions (87.1%, was 75.3%), 58.5% of the code bytes matched (was
  49.0%), 395 drafts; 192 game TUs fully matched (was 178). seg3: 643 of 710 functions match, 45
  drafts, 22 asm. seg3 is two halves: a scene system (`Unk_801299F0`, tu_F5C80, loads `.ceb`
  scenes of tu_F5430 elements, `.emb` particle sets, `.srf` string tables, fonts, images and
  effects) with the movies the cinema (tu_88A80) plays (`.cdb` movie sets `Unk_8012CB00`, movies
  `Unk_801422F8`, events `Unk_8012C960` and the listener interface `Unk_8013F998` the scene
  implements), the `.wdb` world `Unk_8012CF40` and `.mab` material animation `Unk_8012D0D0`; and
  ten UI screens on seg2's UI classes, built by `tu_A2C70`'s factories (all nine written)

  | Worker | Subsystem | Matched | Drafts | Still asm |
  |---|---|---|---|---|
  | A | the scene loader (`tu_F5C80`) | 60 of 60 | 0 | 0 |
  | B | scene elements (`tu_F5430`, `tu_F9800`..`tu_FDB30`) | 154 of 164 | 4 | 6 (implicit destructors, a local copy) |
  | C | UI screens: sliders, name entry, sound menu, level signs (+5 factories) | 132 of 146 | 14 | 0 |
  | D | UI screens: captions, level intro, title camera, results (+4 factories) | 106 of 129 | 9 | 14 (`tu_1049B0`'s text drawing) |
  | W1 | movie events, movies, movie sets, `.mab`, tracks, lights (+`tu_88A80` 1) | 128 of 144 | 14 | 2 (local copies) |
  | W2 | the `.wdb` world (`tu_10B520`) | 63 of 67 | 4 | 0 |

  Open from pass 6:
  - [x] Vtables: most seg3 classes keep theirs as `INCLUDE_RODATA` stubs under `#pragma
    interface`; compiled, `Unk_8012C960`'s and `Unk_8012D0D0`'s destructors (the key functions)
    emit the vtable out of the ROM's `.rodata` order, so they stay parked. Implicit destructors
    (tu_FA220, FA860, FAC90, FB9B0, FBD10; tu_108210, 108580, 108B60 drafts) wait on the same.
    The leaf parsers' local copies (`D_80129E20`/`func_801357B0`, `D_8012CA50`/`func_80142DC0`,
    `D_8012D020`/`func_80147DC4`) keep static placeholder rows; tu_10A650's and tu_10FA40's
    loaders are parked until those copies can be compiled in place
  - [x] `tu_88A80`'s four functions on the cinema's scene (`Unk_801299F0` is on master now)
  - [x] Fields the workers read through casts: `GolApp::unk78` is a `GolRenderDevice*`;
    `GolModelEntity::overrideAnim` and `GolBoundedEntity` +0x68 are `GolModelMaterialTable*`;
    `Unk_800263C0` (the render device's light) is `Unk_801476D4`; `Unk_800F1B78_Props6::entries`
    is `char[0x8C][0x20]` (count `unk54`, u32); `Props3::unk54` is `s32` (TIME) or `f32` (row
    spacing); `GameSubContext` `unk188` f32, 0x198 a 12-byte value, `unkF4` signed, 0x15C u8,
    byte 0xE7 the current level; `func_80008F50` returns `s8`; `Unk_800E3F40` 0x648 holds 8
    bytes, `shownCount` a byte at 0x63F; `Unk_800B47B0` 0x1C/0x28/0x34 eye/target/up `Vec3f`s
  - [x] Signatures: `GolRenderDevice::vfunc34` takes a 6th `s32` (tu_FC110 parks on it);
    `Unk_801299F0::func_801308A8`/`8C8`/`888` return entity types; `Unk_8012480C::func_80123340`/
    `func_80124614` argument types
  - [x] Data: `D_80148214` (tu_103130) is 28 goal-text pointers stored as raw words (wrong in a
    shifted build until the TU defines it); `D_80129690` is seg3's load address used by
    tu_885D0/tu_8660 (a segsym); heap ids stay asm `.data` while their TUs have stubs
  - [x] `Unk_801422F8` (the movie) shares `unk_8012CB00.h` with the movie set
- [x] Pass 8: the asm that was left (4 workers, `research/decomp/pass8.md`; merges in
  `pass8_merge_notes.md`). Every game function has C/C++: 5,010 / 5,539 matched (90.4%, was
  87.1%), 529 `NON_MATCHING` drafts, no asm; 65.3% of code bytes done; 199 game TUs fully
  matched. GameObject is in its original `#pragma implementation` layout. The main TUs with a
  static pair were built `-O3`: the Makefile's `O3_SRCS` (n64_app matches whole)
  - [x] `-O3` for `game_main` (pass 13), `gol_font_base` (pass 11) and `tiled_surface` (pass 12)
  - [x] Layouts the workers proved but read through casts (`pass8_merge_notes.md`):
    `GameSubContext` 0x15C/0x188/0x18C..0x1A4, `RouteMap` 0x0/0x64/0x648, `LevelDb`, the effect
    records' floats (done: pass 16), `GolRenderDevice::drawScreenTriangle`'s fifth argument
- [x] Pass 9: the HUD and the screen manager (`research/decomp/pass9.md`): 5,035 / 5,539 matched
  (90.9%), 504 drafts. `tools/nm_rank.py` ranks the drafts by measured distance and lists wrong
  references; `ui_manager` → `+round_hud`
- [x] Pass 10: the round's results screen (`research/decomp/pass10.md`): 5,053 / 5,539 matched
  (91.2%), 486 drafts. `ui_round_results` matches whole, its `.data` compiled
- [x] Pass 11: `gol_font_base` (`research/decomp/pass11.md`): 5,067 / 5,539 matched (91.5%), 472
  drafts. One TU with `gol_font_base_inline`, built `-O3`; matches whole
- [x] Pass 12: `tiled_surface` (`research/decomp/pass12.md`): 5,071 / 5,539 matched (91.6%), 468
  drafts. One TU with `tiled_surface_methods`, built `-O3`; matches whole
- [x] Pass 13: `game_main` and the parked drafts (5 workers with the coordinator, `research/decomp/pass13.md`):
  5,231 / 5,539 matched (94.4%), 308 drafts, 226 of 327 game TUs fully matched. The game was probably built `-O3`
  throughout: most of the 25 TUs this pass completed (201 -> 226) came out whole with that flag
  - [x] From pass 13: `RouteMap` 0x648 `Vec2f`, `pad0`/`pad64` `s32`; `GameSubContext` 0x15C `u8` (done: pass 16), 0x188 `f32`,
    0x18C/0x198/0x1A4 `Vec3f`; `countLevelFlags` returns `s8`; route_map's free functions as `RouteMap` methods
- [x] Pass 14: the TUs in `-O3` order (4 workers, `research/decomp/pass14.md`): 5,369 / 5,539 matched (96.9%), 170
  drafts, 250 of 331 game TUs fully matched. The script interpreter, the player, the world, houses and route, the
  input router and `N64Model` match whole; all 23 TUs of the pass are built `-O3`
- [x] Pass 15: collision, animation, effects, rounds and cheats (4 workers, `research/decomp/pass15.md`): 5,453 / 5,539
  matched (98.4%), 86 drafts, 273 of 332 game TUs fully matched. The contact handler, the BSP traversals, the animated
  entity, the audio driver, the particle system and the level reader but one function match
  - [x] From pass 15: the type and name notes under "Open" in `pass15.md`
- [x] Pass 16: motions, game objects, the near TUs (4 workers, `research/decomp/pass16.md`): 5,497 / 5,539 matched
  (99.2%), 42 drafts, 305 of 332 game TUs fully matched. Every motion class with the 3,228-instruction `DrivingMotion::update`,
  `GameObject`, `WorldObject`, the session's frame, the effect database reader and the tiled surfaces match whole
  - [x] From pass 16: the notes under "Open" in `pass16.md`
- [x] Pass 17: the last 42 drafts (4 workers, `research/decomp/pass17.md`): 5,536 / 5,539 matched (99.9%), 3 drafts, 329 of 332 game
  TUs fully matched
  - [x] The three drafts left: pass 20
- [x] Pass 18: the data still from asm (`research/decomp/pass18.md`): every game `.data` piece, vtable and literal comes from the C++ (the last three
  with `showCodes`, pass 20); `cinema_image` cut from `cinema_screen_element`
  - [x] `-O3` for the rest: 286 of 333 game TUs; 142 matched by reordering their functions alone
  - [x] The 20 TUs that need more than that: pass 19
- [x] Pass 19: the whole game at `-O3` (`research/decomp/pass19.md`): the 20 files left, `nnsched` and `boot`; four cuts without a pad (`sfx_bank`,
  `frustum`, `object_behavior`, `boot_ctors`), 337 game TUs
- [x] Pass 20: the last three drafts (`research/decomp/pass20.md`): every game function matches, 337 of 337 game TUs, no drafts

The notes of passes 1 to 16 ticked without a pass of their own were settled by full matching (passes 17 to 20) or by pass 21.

## 8. Identification
- [x] Pass 7: naming (9 workers, `research/decomp/pass7.md`; proposals in
  `research/naming/pass7_*.tsv`, decisions in `pass7_overrides.tsv`, merge in
  `research/decomp/pass7_merge_notes.md`). Best educated guesses, `tentative` unless a string or
  the SDK names it. Applied: 735 free functions and data, 3868 method/slot rows (with the
  compiler's mangled names, `tools/atlas/method_rename.py`), 323 classes
  (`atlas.py class-rename --map`), 321 of 327 game TUs (`atlas.py tu-rename --map`).
  Left: 487 `func_` (local copies, unknown flag accessors, empty stubs), 14 `Unk_` classes,
  6 TUs, 86 `.data`/`.bss` labels; `.rodata` labels of asm-only functions become literals.
  - [x] The type unifications, field names and wrong notes of pass 7: pass 21
- [x] Pass 21: readability (6 research workers, `research/decomp/pass21.md`; proposals and notes in `research/naming/pass21_*`):
  unnamed fields 964 → 180, `func_` rows 457 → 242, `Unk_` classes 15 → 4; 13 duplicate types folded, 63 free functions made
  methods, misleading names corrected (chase camera, texture scroll, player states, object flags)
  - [ ] What it left open: "Open" in `pass21.md`; the unnamed rest with its reasons: "Left unnamed" in the workers' notes

## 11. Assets
- [x] The LJAM archive (`game.jam`) extracted by `make split` and rebuilt by the build from
  `assets/jam/` and `config/jam/layout.tsv` (byte-identical; `tools/assets/ljam.py`)
- [x] Token format codec with a lossless text form (`tools/assets/gol_bin.py`; all 3,444 token
  files round-trip)
- [x] Assets pass 1 (`research/assets/pass1.md`; merge notes `pass1_merge_notes.md`): every
  format documented from its reader (`docs/resources.md`), keyword tables for the 27 token
  formats (`tools/assets/keywords/`), 15 converter kinds (`make assets`, `docs/assets.md`):
  PNG, glTF, JSON, readable scripts and timelines, AIFC/WAV, MIDI, SoundFont; every file converts
- [x] Code names from the formats: 222 field renames (`research/assets/pass1_fields*.tsv`, applied
  by the compiler-driven `tools/field_rename.py`), 28 method/function renames, `include/ids/`
  sounds, songs and UI constants, keyword constants `include/ids/tokens/<ext>.h` generated from
  the keyword tables (`make lint` checks them); every format reader and the script interpreter
  compare named keywords (over 1,000 literals named)
- [ ] Left from the code naming: sound ids 0xE8..0x106, the `.emb`/`.mab` readers
  (no files), FACE/AWAY in the interpreter (comments may be inverted)
- [x] Images rebuild from PNG byte-identically (`tools/assets/rebuild.py`, `make assets-check`):
  the BMP LZSS encoder recovered from the archive (`research/assets/lzss.md`)
- [x] Token databases rebuild from their converted forms (`research/assets/pass2.md`;
  `make assets-check`): every token file from its text (3,444), materials (527), levels (260),
  scripts from the readable `.OBB.txt` (251), sound tables (268), cinema CDB/CEB (18), demo and
  effects (2), headlines (3). The original compilers' rules: `gol_bin.compile_tokens` (plain
  tokens, repeats, the material exporter's structs)
- [x] The rest rebuilds (`research/assets/pass3.md`): the original token compiler recovered for every
  format (all 3,444 files from plain values), WDB (16), model sets from their JSON (2,026 files) and
  from an edited .glb, volumes (72), sample banks from AIFC/WAV (44, with a VADPCM encoder),
  effect banks (21)
- [x] The gaps of pass 3 (`research/assets/pass4.md`): songs from MIDI and from an exact text (57),
  track models from a .glb with their BSP (17), collision meshes from a .glb or JSON with a new tree
  (32), and every .glb through real Blender (`tools/assets/blender_check.py`: 668 files unchanged by
  an import and export, scripted edits checked)
- [ ] Left from it: an edited track, collision mesh and song tried in the game; the exporter's vertex
  batching; new animations from a .glb; GENMIDI's envelopes in the SoundFont
- [ ] From the rebuild work: 30 `ROTATE I180` statements send 0xB4, which `readArg` reads signed
  (-76): check when `ScriptedObject::interpret` matches (HEADLINE 131..134 the same); UDB 0x34
  has no name (never read); SRB rebuild takes the keyword from `id`
- [ ] Open questions per family (`research/assets/*.md`)

## 12. Shiftable build (branch `dev`, `docs/shiftable.md`)

- [x] `make SHIFTABLE=1`: the layout follows the content (`tools/shift_ld.py`), both versions
- [x] `make shift-check`: every address moves in the `pad` and `scatter` layouts, 0 problems in both
  versions (`tools/shift_check.py`)
- [x] `make boot-test`: the moved ROMs play like the matching one up to the first level and back
- [ ] The open list of `docs/shiftable.md`: the 4 MiB heap end, size changes inside objects, ares or
  hardware, a grown archive

## 13. Changes to the game (branch `dev-qol`, `docs/qol.md`)

- [x] Expansion Pak: the heap ends at `osMemSize`
- [ ] A message at boot when a mod needs the Pak and there is none
