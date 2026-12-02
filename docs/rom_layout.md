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
`D_8006F5F8` (a stack inside main's `.data`), zeroes main's `.bss` (`main_BSS_START` –
`main_BSS_END`), runs a second clear loop over an empty range, and calls `func_8000FE84`
[0x8000FE94]. The 1 MB IPL3 copy also brings in the start of seg2's ROM, which the `.bss` clear
then overwrites; seg2 and seg3 are loaded by code:

- **seg2**: `func_80007A60` (main) clears 0x800B1700–0x80129690 and loads `seg2_ROM_START` –
  `seg3_ROM_START` to 0x800B1700 through `func_80055CB0` (seg2 follows main's `.bss`), then
  calls into it.
- **seg3**: `func_800C01F0` (seg2) clears 0x80129690–0x80148370 and loads `seg3_ROM_START` –
  `jam_ROM_START` to 0x80129690 through `func_80055CB0`; `func_800C0444` starts the same load
  through `func_8004B100` (an asynchronous read?) and records it in `D_801258DC`/`D_801258D8`.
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

## Linker-defined symbols

Code builds four ROM offsets with `%hi/%lo`; they are splat's segment symbols (atlas kind
`segsym`, defined by the generated linker script): `seg2_ROM_START`, `seg3_ROM_START`
(= seg2's end), `jam_ROM_START` (= seg3's end), `romfill_ROM_START` (= the archive's end).
`D_72C30` (0x00072C30) is the physical address of `D_80072C30`, a matrix in main's `.data`
(RSP DMA): a `K0_TO_PHYS` the linker computed; still an `undefined_syms_auto` entry.

## Open

See `docs/roadmap.md`.
