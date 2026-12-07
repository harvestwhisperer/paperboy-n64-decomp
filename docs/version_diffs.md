# Version differences

`us` → `pal`, from `tools/version_map.py pal` (functions, `research/version_map/us_pal.tsv`) and
`tools/data_map.py` (data labels, `research/version_map/data_us_pal.tsv`). One line per function
that differs. What each change does is filled in as the functions are decompiled.

## Summary

| | Count |
|---|---|
| functions identical (relocations masked) | 6063 |
| only immediates differ (`imm`) | 30, of which 10 only by an address splat left unsymbolized |
| changed instructions | 10 |
| only in `us` / only in `pal` | 0 / 7 |
| data labels paired (`.rodata`/`.data`/`.bss`) | 2955 / 400 / 163 of 2962 / 400 / 163 |

Address deltas grow in steps: main +0x0 → +0x8 → +0x10 → +0x28 → +0x30 → +0x40 → +0x90 → +0xB0;
seg2 +0x100 … +0x204 (vram after main's `.bss` moves +0xB0); seg3 +0x210 throughout.

## Immediate changes

| Functions (`us` placeholders) | Change |
|---|---|
| `func_800C06A0`, `func_800C1120`, `func_800C1670`, `func_800C19A0`, `func_800C2340` | `operator new(0x130)` → `0x134`: a class grows by 4 bytes |
| `func_800DA890`, `func_800DD6BC`, `func_800DE3FC`, `func_800DE498`, `func_800DE4F4`, `func_800DFB9C`, `func_800DFBBC`, `func_80103B14` | field 0x12C → 0x130 (the same class: `pal` adds a member at 0x12C, see `__12Unk_800B6950` below) |
| `func_800C19A0` | switch bound `sltiu 7` → `8`: one more case (`case 8`, with the default: `tu_89D80`) |
| `func_800C1EC0` | `beqz` → `bnez`: `pal` shows the licence screen ("LIC0") when `D_80127954->func_800E6510()` is 0, `us` when it is not (`tu_8A2A0`) |
| `func_800DEA00`, `func_800DEA98`, `func_800DEB30`, `func_800DEBC4`, `func_800DEC5C`, `func_800DECF0` | constant 110 → 112: the result code that ends the UI's action tables (`UI_ACTIONS_END`, `unk_800B6950.h`); `pal` has two more codes |
| `func_800E68C4` | the header game code `'NYPE'` → `'NYPP'`, an argument of a virtual call (Controller Pak access?) |

The other `imm` pairs differ only in `%lo` offsets of globals splat did not symbolize (they move
with `.data`/`.bss`).

## Changed functions

| seg | `us` | `pal` | insns `us`/`pal` | similarity |
|---|---|---|---|---|
| main | `func_80007DE0` | 0x80007DE0 | 57 / 59 | 0.98 |
| main | `func_80029900` | 0x80029910 | 123 / 119 | 0.98 |
| main | `func_80036108` | 0x80036108 | 20 / 30 | 0.80 |
| seg2 | `func_800BDC7C` | 0x800BDD7C | 699 / 700 | 1.00 |
| seg2 | `func_800BFF50` | 0x800C0050 | 167 / 179 | 0.96 |
| seg2 | `func_800C1EC0` | 0x800C1FF0 | 174 / 174 | 0.99 |
| seg2 | `func_800DC5C0` | 0x800DC6F0 | 225 / 255 | 0.94 |
| seg2 | `func_800DD8D8` | 0x800DDA80 | 243 / 252 | 0.97 |
| seg2 | `__12Unk_800B6950` | 0x800DFC38 | 28 / 29 | 0.98 |
| seg2 | `func_800E4184` | 0x800E4364 | 267 / 276 | 0.98 |

What they do:
- `func_80036108` (`tu_318E0`, the render context's pre-NMI thread): on the scheduler's pre-NMI
  message `pal` also blanks the screen (`osViBlack(TRUE)`), resets the vertical scale
  (`osViSetYScale(1.0f)`) and waits for `osAfterPreNMI()`.

## Only in one version

| Version | Function | insns | Note |
|---|---|---|---|
| `pal` | `osViSetYScale` | 17 | libultra (`lib/libultra/src/io/visetyscale`) |
| `pal` | `osAfterPreNMI` | 7 | libultra (`lib/libultra/src/os/afterprenmi`) |
| `pal` | `func_pal_80048A54`, `func_pal_80048A5C` | 2, 2 | small accessors |
| `pal` | `func_pal_800C1794` | 2 | `return 1` |
| `pal` | `func_pal_800DFCAC`, `func_pal_800DFCB8` | 3, 2 | getter and setter of the member `pal` adds at 0x12C (the constructor `__12Unk_800B6950` zeroes it: its one extra instruction) |

Data labels only in `pal`: ten `.rodata` (floats, `": Duplicate name encountered"`, `"NULL"`,
`'DUMY'`, ...), three `.data` (`D_pal_8012786C`, `D_pal_80128850`, `D_pal_80128900`). Seven `us`
`.rodata` labels stay unpaired: five are splat's cuts that no code refers to (they get no atlas
row); `D_800B67C0` and `D_800B67F0` are used only by changed code, and their `pal` candidates
(0x800B6890, 0x800B68DC) disagree with the neighbours' deltas.

## Class layout differences

| Class | Change |
|---|---|
| `Unk_80004630` (`tu_42D90`) | `pal`'s vtable has no slot 5 (`us`: `func_80039D68`, an empty method); linker junk follows it (`pad/main_80004658`, `pal` only) |
| `Unk_800B6950` (`tu_A2C70`, the UI hub screen) | 0x130 → 0x134 bytes (the member at 0x12C); the game states `new` it (`include/types/unk_800B6950.h`) |
| `Unk_800B1B40` and its six subclasses (`tu_885D0`...`tu_8A720`) | `pal`'s vtable stubs end with one more `{0, f}` entry; it is linker junk (the base's points into `func_800C065C`), and `func_pal_800C1794` (`tu_89500`, `return 1`), which only such an entry names, is probably stale code too |
