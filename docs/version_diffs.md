# Version differences

`us` → `pal`, from `tools/version_map.py pal` (functions, `research/version_map/us_pal.tsv`) and
`tools/data_map.py` (data labels, `research/version_map/data_us_pal.tsv`). One line per function
that differs. What each change does is filled in as the functions are decompiled.

## Summary

| | Count |
|---|---|
| functions identical (relocations masked) | 6167 |
| only immediates differ (`imm`) | 33, of which about 15 only by an address splat left unsymbolized |
| changed instructions | 13 |
| only in `us` / only in `pal` | 5 / 6 |
| data labels paired (`.rodata`/`.data`/`.bss`) | 2954 / 400 / 163 of 2962 / 400 / 163 |

Address deltas grow in steps: main +0x0 → +0x8 → +0x10 → +0x28 → +0x30 → +0x40 → +0x90 → +0xB0;
seg2 +0x100 … +0x204 (vram after main's `.bss` moves +0xB0); seg3 +0x210 throughout.

## Immediate changes

| Functions (`us` placeholders) | Change |
|---|---|
| `func_800C06A0`, `func_800C1120`, `func_800C1670`, `func_800C19A0`, `func_800C2340` | `operator new(0x130)` → `0x134`: a class grows by 4 bytes |
| `func_800DA890`, `func_800DD6BC`, `func_800DE3FC`, `func_800DE498`, `func_800DE4F4`, `func_800DFB9C`, `func_800DFBBC`, `func_80103B14` | field 0x12C → 0x130 (the same class: a member added before it) |
| `func_800C19A0` | switch bound `sltiu 7` → `8`: one more case |
| `func_800DEA00`, `func_800DEA98`, `func_800DEB30`, `func_800DEBC4`, `func_800DEC5C`, `func_800DECF0` | constant 110 → 112 |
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
| seg2 | `func_800DFA6C` | 0x800DFC38 | 28 / 29 | 0.98 |
| seg2 | `func_800E4184` | 0x800E4364 | 267 / 276 | 0.98 |
| seg2 | `func_80119138` | 0x80119338 | 23 / 39 | 0.74 |
| seg3 | `func_80140628` | 0x8014083C | 14 / 14 | 0.86 |
| seg3 | `func_80147E28` | 0x8014803C | 46 / 46 | 0.98 |

## Only in one version

| Version | Function | insns | Note |
|---|---|---|---|
| `pal` | `osViSetYScale` | 17 | libultra (`lib/libultra/src/io/visetyscale`) |
| `pal` | `osAfterPreNMI` | 7 | libultra (`lib/libultra/src/os/afterprenmi`) |
| `pal` | `func_pal_80048A54`, `func_pal_80048A5C` | 2, 2 | small accessors |
| `pal` | `func_pal_800C1794` | 2 | `return 1` |
| `pal` | `func_pal_800DFCAC` | 3 | getter |
| `us` | `func_80119194` | 16 | |
| `us` | `func_8003EC14`, `func_800D00D4`, `func_800D9984`, `func_80107A34` | 2 each | probably junk in pads that the pad checks miss (a `j` far away, a stale epilogue) |

Data labels only in `pal`: eleven `.rodata` (floats, `": Duplicate name encountered"`, `"NULL"`,
`'DUMY'`, ...), three `.data` (`D_pal_8012786C`, `D_pal_80128850`, `D_pal_80128900`). Eight `us`
`.rodata` labels stay unpaired: six are splat's cuts that only junk pads refer to (e.g.
`D_800B5644`, which stale code in a pad loads as a float) and get no atlas row; `D_800B67C0` and
`D_800B67F0` are used only by changed code, and their `pal` candidates (0x800B6890, 0x800B68DC)
disagree with the neighbours' deltas.
