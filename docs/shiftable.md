# Shiftable build

`make SHIFTABLE=1 [VERSION=pal]` links the same objects as the matching build with a layout that
follows their content, into `build/<ver>/shift/`. Code, data and the archive may change size. Plain
`make` still builds and checks the matching ROM.

Branches: `master` has only the matching build; `dev` is based on it and adds this one. Anything
that also holds for the matching ROM (a better symbol, a source fix) goes to `master` first, then
`dev` merges `master`.

## What differs from the matching link

`tools/shift_ld.py` rewrites splat's linker script, so a re-split needs no second layout file:

| Matching link | Shiftable link |
|---|---|
| `pad/` objects: the linker's junk | left out; object sections start on 0x10, as all of them do in the ROM |
| main, seg2 and seg3 at fixed addresses | each follows the `.bss` of the one before; only `entry` is fixed |
| constructor/destructor lists from the ROM, their ends as numbers (`const_syms.ld`) | built from the objects' `_GLOBAL_.I.*`/`_GLOBAL_.D.*` in link order, so a new static object is run (in main and seg2; an error in seg3, where nothing runs them); `config/shift_syms.tsv` names their ends |
| `romfill`, retail checksums | `tools/romfix.py`: padded to 4 MiB steps (at least 12 MiB), checksums recomputed |

Some pads were longer than the alignment needs, so the code ends 0x130 bytes lower than retail in
`us` and 0x140 in `pal`.

Linker asserts: main must fit in the 1 MiB that IPL3 loads, the segments in 4 MiB, the ROM in 64 MiB.
A C reference to a `const` without a row in `config/shift_syms.tsv` is an undefined symbol.

## Tests

- `make shift-check` builds the matching ROM, the shiftable one and two moved ones: `pad` (0x10
  bytes at the start of every section class) and `scatter` (also 0 or 0x10 bytes before every object
  section; `SHIFT_SEED=n` for another arrangement). `tools/shift_check.py` then compares every word
  of the code segments with the matching ROM: pointers, jumps and `%hi`/`%lo` pairs must give the
  place their target moved to, and nothing without a relocation may hold an address.
- `make boot-test` plays `tools/emu/boot.input` on those ROMs in mupen64plus (no window) and
  compares the screenshots with the matching ROM's: boot, menus, the first level, its exit and a
  second start. mupen64plus tolerates misaligned accesses and odd RSP input: the verdict on
  alignment needs ares or hardware.

## RAM: the real limit

The heap is all RAM between the end of seg3 and 4 MiB (`mainproc`), 0x2B7C90 bytes in `us`, and the
game uses nearly all of it. Measured in `us` with `--pad`: with the code 0x8ED0 bytes (36 KB) larger than
retail the boot test passes; at 0xBED0 (48 KB) the game stops drawing after "Exit Level"; at
0x17ED0 (96 KB) it stops after the logos. Other levels may need more, so treat 36 KB as an upper bound.
With the heap's end at 8 MiB (the Expansion Pak; `0x400000` in `mainproc` patched to `0x800000`) the
48 KB and 96 KB cases pass. `make shift-check` prints each layout's heap size next to retail's.

## Open

- [ ] Heap end from `osMemSize` in shiftable builds, so that mods can use the Expansion Pak
- [ ] Size changes *inside* objects: an array or struct declared smaller than its use, types
  narrower than their accesses, DMA and cache-line buffers that are aligned only by luck. Moving
  whole objects keeps all of these as they were, so no test here finds them
- [ ] Boot the moved ROMs in ares or on hardware
- [ ] An archive that changes size: build and boot with a grown file in `assets/jam/`
- [ ] The level data of the other levels in the boot test
