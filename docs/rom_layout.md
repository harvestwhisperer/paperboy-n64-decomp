# ROM layout

Addresses are `us` unless noted; `pal` in brackets where it differs. The splat configs
(`config/<ver>/splat.<ver>.yaml`) are the authority; this page explains them.

## Map

| ROM | vram | Segment | Contents |
|---|---|---|---|
| 0x000000–0x000040 | | `header` | ROM header |
| 0x000040–0x001000 | | `ipl3` | CIC-6102 IPL3 |
| 0x001000–0x001060 | 0x80000400 | `entry` | entry stub (`boot/entry.s`) |
| 0x001060–0x079AE0 [0x079B90] | 0x80000460 | `main` | `.rodata`, `.text`, `.data`; `.bss` 0x80078EE0 [0x80078F90] – 0x800B1700 [0x800B17B0] |
| 0x079AE0 [0x079B90] – 0x0F19C0 [0x0F1BD0] | 0x800B1700 [0x800B17B0] | `seg2` | `.rodata`, `.text`, `.data`; `.bss` 0xB0 bytes up to 0x80129690 [0x801298A0] |
| 0x0F19C0 [0x0F1BD0] – 0x1106A0 [0x1108B0] | 0x80129690 [0x801298A0] | `seg3` | `.rodata`, `.text`, `.data`; no `.bss` |
| 0x1106A0 [0x1108B0] – 0xBDE740 [0xBDE950] | | `jam` | LJAM file archive (`game.jam`; identical in both versions) |
| 0xBDE740 [0xBDE950] – 0xC00000 | | `romfill` | zeros to the 12 MB cartridge size |

## Boot

IPL3 copies ROM 0x1000–0x101000 to 0x80000400 and jumps to `entrypoint`. The stub sets `$sp` to
the end of `gBootStack` (0x2000 bytes in main's `.data`), zeroes main's `.bss` (`main_BSS_START` –
`main_BSS_END`), runs a second clear loop over an empty range, and calls `boot`
[0x8000FE94]. The 1 MB IPL3 copy also brings in the start of seg2's ROM, which the `.bss` clear
then overwrites; seg2 and seg3 are loaded by code:

- **seg2**: `mainLoop__11GameContext` (main) clears 0x800B1700–0x80129690 and loads `seg2_ROM_START` –
  `seg3_ROM_START` to 0x800B1700 through `func_80055CB0` (seg2 follows main's `.bss`), then
  calls into it.
- **seg3**: `loadSeg3__9GameState` (seg2) clears 0x80129690–0x80148370 and loads `seg3_ROM_START` –
  `jam_ROM_START` to 0x80129690 through `func_80055CB0`; `bindSeg3Heap__9GameState` starts the same load
  through `bind__8HeapPoolUlPUcUl` (an asynchronous read?) and records it in `gSeg3HeapId`/`gSeg3HeapBound`.
  seg3 is the only code loaded there, so its vram is unique and no symbol needs a segment tag.

`seg2`/`seg3` are placeholder segment names until their roles are known.

## Sections

Each code segment is linked rodata-first (SN's linker): all `.rodata`, then `.text`,
`.data`, `.bss` (`section_order` in the configs).

| Segment | `.rodata` | `.text` | `.data` |
|---|---|---|---|
| main | 0x1060–0x6BD0 | 0x6BD0–0x64F60 [0x65010] | 0x64F60 [0x65010] – 0x79AE0 [0x79B90] |
| seg2 | 0x79AE0–0x85BC0 [0x79B90–0x85CC0] | 0x85BC0–0xEDC60 [0x85CC0–0xEDE60] | 0xEDC60–0xF19C0 [0xEDE60–0xF1BD0] |
| seg3 | 0xF19C0–0xF5430 [0xF1BD0–0xF5640] | 0xF5430–0x1104D0 [0xF5640–0x1106E0] | 0x1104D0–0x1106A0 [0x1106E0–0x1108B0] |

The ends of the `.rodata` regions hold tables of `{0, function}` word pairs (G++ 2.x vtable
entries: `delta`/`index` halves, then the function), e.g. 0x85B40 in seg2; `0x8000FE7C`, used in
many slots, looks like a pure-virtual stub.

Main `.text` holds the libraries (`research/libs/README.md`): libc at its start, n_audio at
0xA0B0–0xD254 inside game code, then after the game code the RSP text (0x4F0A0), libmus
(0x51160), libultra 2.0J (0x558D0) and libgcc (0x63EA0) up to `.data`.

## Junk padding

The linker fills the gaps between objects with junk instead of zeros: stale source text
(`"\r\n`, `#incTITLES`, `double  ceil(`, `\base\`), copies of code, `0x08080808` runs (pal) and
`0xFFFFFFFF` words. A junk word that decodes as `j`/`jal` to an address outside every segment
breaks the link, so such pads are cut as `textbin` pieces `pad/<segment>_<us vram>` in every
version (four so far, all in main `.text`; atlas `tus.csv`). Each pad marks an object boundary:
they are TU evidence for phase 5. The `.data` of seg2 and seg3 also starts with junk (seg3's holds
what look like jump tables into seg3's `.rodata`: stale content, not real tables).

Shapes of junk in `.text` (`.text` objects are 0x10-aligned, so a pad is under 0x10 bytes), as
`tools/version_map.py` finds them (`research/version_map/pads_<ver>.tsv`):

- a tail after a function's last jump and delay slot;
- a head: splat glues the pad onto the next function. It is junk when it can't be work scheduled
  before the prologue: it reads a register other than `$a0`-`$a3`/`$sp` (`sw $zero, 0x48($s0)`,
  `add.s $fv0, ...`), writes a callee-saved one (`lw $ra, 0x14($sp)`), or decodes from a stale
  pointer (`0x80016FBC` = `lb $at, 0x6FBC($zero)`);
- a stale epilogue (`lw $ra; lw $s0; jr $ra`) whose "delay slot" is the next function's prologue
  `addiu $sp, $sp, -N` on the boundary;
- stray pieces: a `j` to another function's local label (`j .L8003CC24; swc1 $fv1, 0x10($s0)`),
  or a lone prologue word in front of a function that has its own;
- a head that code skips: the code takes the address `func_80140628 + 0x8` (splat's label starts
  at the junk);
- function-shaped junk: `pal` pads often hold a stale small getter/setter (`jr $ra; addiu $v0,
  $a0, 0x50`) where `us` has other junk. It is told apart by having no counterpart and no
  reference.

`.rodata` pads (before 8-byte-aligned jump tables and doubles, between objects) hold stale
words too, including code addresses: a vtable's last `{0, fn}` slot can be followed by a stale
`{0, 0x8011951C}` (a return address) in the pad. Pointers into `.text` are trusted only where a
function can start.

## Game-code TUs

Every junk pad in `.text` is an object boundary (inside an object, functions are contiguous), so
`tools/tu_split.py` first cut game code at every pad: 258 TUs. An object that ends exactly on a
0x10 boundary leaves no pad, so a review pass looked for the rest (`research/tu/review/`:
`batch_*.md`, then `candidates.md`): 62 more cuts, 320 game TUs; phase 6 found one more
(`research/tu/phase6_cuts.spec`: a base class's vtable and junk in `.rodata`): 321 game TUs
(main 123, seg2 163, seg3 35; category `game`, all `split`), the same in `us` and `pal`, named `src/<seg>/tu_<us .text rom>` (the
original file names are unknown; the segment folders are navigation only). Five possible cuts
that only semantics support are not made; the TUs' notes keep them.

A cut without a pad needs positive evidence (`tools/tu_scan.py`, `tools/tu_evidence.py`):

- **Junk in `.rodata`/`.data`** (`tools/sect_junk.py`, below): it places a boundary in the section
  pieces; when one function start alone fits it (`.rodata` used before the cut lies below the
  junk, after it above; a vtable counts as used by the methods only it holds), the junk places
  the `.text` cut too (verdict `junk`). 31 of the 62 cuts have junk evidence (basis `junk` in `research/tu/review_cuts.spec`).
- **Section order** (`open+`): both sides use their own `.rodata`/`.data`, disjoint and in order.
- **Semantics**, needed with `open+`: separate classes (vtables, ctor/dtor pairs), private
  `.data`/`.bss` clusters, call graph (a static-looking helper stays with its callers), subsystem.

Patterns the review found:

- A class's vtable ends its object's `.rodata`, followed by junk; the class's out-of-line copies of
  inline functions (tiny accessors, the inline virtual destructor) end its `.text`, often identical
  to copies in other TUs.
- A singleton's destructor/constructor pair is the last real code of its object.
- A module's heap-id word (set to -1, one-line setter) sits alone in a 0x10 `.data` slot; chunk-file
  loaders (`.adb`, `.gdb`, `.sdb`, `.mab`, ...) are one per object.

The static-constructor functions (below) are no help: SN does not put them at the end of their
object (half are followed by a misaligned function).

## Junk in `.rodata` and `.data`

The linker pads each object's `.rodata` and `.data` to 0x10 with junk like `.text` (stale code
pointers, source text such as `"ere open"`, `"ocated;\r"`, `"Spli"`), so junk ends an object.
`tools/sect_junk.py` finds the junk that differs between `us` and `pal` and is not a relocation, in
the last 0x10 block before a 0x10 boundary, where a label ends or (with no further difference after
it) inside a label that runs on into the next object (`research/tu/sect_junk.tsv`). `--apply` adds
an atlas row at each boundary inside a label (13, mostly vtables). All 182 boundaries (181 before the jump-table junk row) fall
between two TUs' pieces: the owner assignment and the cuts agree with every one. Alignment inside
one object never pads 12 bytes before a string or word, and vtables are 8-aligned (192 of 194), so
the 4 bytes of zeros before a vtable say nothing. Junk equal in both versions is not found. Real
version differences in data are excluded by hand (`gPakCheckActionTable`…`gPreGameActionTable`, 110 → 112;
`sViModeTable`, a small-integer table).

Junk after a jump table looks like more cases: stale code pointers relocate like real ones, so
`sect_junk.py` does not see them. `jtbl_800B5268` (`chase_camera`, 8 cases by its `sltiu`) ran on
into two such words; in `us` they point into another TU's function (`Edb_Read`), which only
links while the table is in the same object as that function. The atlas gives the table its size
(0x20) and the junk its own row (`D_800B5288`, raw words). Other tables end in zero words or, in
`us` `jtbl_800052B0`, a pointer to a function start (`writeLine__9GolStreamPvl`); both link as they are.

Commons (libultra's): the SN linker put each one right after the `.bss` statics of the first
linked object that declares it, and relocated a `.data` pointer to a common to its address plus
its alignment (`lib/libultra/README.md`).

Library objects built from source end where their bytes end; the linker's padding after them
(junk in `.rodata`/`.data`, different in each version) is a piece of its own, `pad/<seg>_<vram>`
(`rodatabin`/`databin`, or `bss` for the alignment), written by `tools/lib_syms.py apply`.

## Sections per TU

Each segment's `.rodata`, `.data` and `.bss` are in object order, like `.text`.
`tools/tu_owner.py` gives every label an owner TU (references, then a monotone assignment in .text
order that changes TU only at a 16-aligned address, `research/tu/owners.tsv`; a vtable goes with
the TU of the methods only it holds, since constructors elsewhere only refer to it, and a TU change
right after junk is preferred), and
`tools/sect_split.py` writes one piece per TU into every config.

- Pieces per version: `.rodata` 314, `.data` 151, `.bss` 35.
- `.rodata` is file-local: of 2755 referenced labels, 2736 are used by their owner alone. The 19
  used from another TU are vtables that a constructor elsewhere stores (`_vt.11N64Platform`, three in
  seg2, ...), tables shared by related classes in neighbouring TUs (`_vt.10N64Texture`, ...), libultra
  tables shared by two objects (`__osRcpImTable`-like `__osRcpImTable`, cosf/sinf), the linker lists,
  and the load addresses of seg2 (`seg2_VRAM`, = the end of main's `.bss`) and seg3
  (`D_80129690`).
- libgcc's `.rodata` (three copies of a 256-byte table, 0x80005680) precedes libultra's, though
  libgcc's `.text` follows libultra's.
- `.data`/`.bss` labels used by several TUs (globals; libultra's shared state) get the owner the
  monotone assignment picks. libultra's real owners come from the archive in phase 6.
- Object pieces of `.rodata`/`.data` are padded to 0x10 like `.text` (with zeros or junk).

## Constructor and destructor lists

The end of main's `.rodata` holds the linker-built static-constructor list (0x80005F40) and
destructor list (0x80005F90, up to `.text`): every object with static objects contributes one
function pointer in a 0x10-byte slot (the rest is junk padding). `Boot_RunConstructors`/`Boot_RunDestructors`
walk them with a stride of 0x10, skipping zero entries: 5 constructors, 4 destructors, each pair
in one TU and in TU order. seg2's list is 0x800BD7D0 (one entry, `LevelTable_InitFarClips`), run by
`Seg2_RunConstructors` after seg2 is loaded; seg3 has none. They are data-only TUs `link/main_ctors`,
`link/main_dtors`, `link/seg2_ctors`.

## Linker-defined symbols

Code builds four ROM offsets with `%hi/%lo`; they are splat's segment symbols (atlas kind
`segsym`, defined by the generated linker script; so are the load addresses `seg2_VRAM`, `seg3_VRAM` and
the heap's start `seg3_VRAM_END`): `seg2_ROM_START`, `seg3_ROM_START`
(= seg2's end), `jam_ROM_START` (= seg3's end), `romfill_ROM_START` (= the archive's end).
`D_72C30` (0x00072C30) is the physical address of `gOrthoMtx`, a matrix in main's `.data`
(RSP DMA): a `K0_TO_PHYS` the linker computed; still an `undefined_syms_auto` entry.

## Open

See `docs/roadmap.md`.
