# src/main/tu_11B40 — Unk_80000FA0, a model's animation database (`.adb`)

## Summary
- Purpose: `Unk_80000FA0`, a `GolNameTable` of named parts (`CmbModelPartData`, 0x34 bytes)
  plus part tracks (`CmbModelPartTrack`, 0x14 bytes) and the keyframe arrays they index (an
  embedded `CmbModelPartTrackData` at +0xC). `vfunc6` loads it from a binary `.adb`
  (`GolBinParser`) or a text file (`Unk_80000EF0`, a leaf of `Unk_800400C0`): token 0x27 the
  keyframes (`CmbModelPartTrackData::func_80020548`), 0x2B the tracks (`vfunc4`), 0x2C the parts
  (`vfunc5`: each part is `0x2C <name>` then `CmbModelPartData::read`, and is entered in the name
  table by its first 8 characters). `func_800113CC` mirrors the whole set in y. The rest are
  accessors (all emitted because the header is `#pragma interface` and this TU has the
  `#pragma implementation`).
- Strings: `""` (assert), `".adb"` (binary extension).
- Data owned: `.rodata` the literals `""`, `".adb"` (scope `literal`), the local copy of
  `_vt.12Unk_80000EF0`, `_vt.12Unk_80000FA0`, then junk (`pad/main_80000FD8`, "version ");
  `.data` `D_8006F600` (heap id for the arrays, -1; set by `func_80011500` from `tu_7FE0`),
  then padding (`pad/main_8006F604`).
- Types: `Unk_80000FA0` (`include/types/unk_80000FA0.h`, new, `#pragma interface`),
  `Unk_80000EF0` (`include/types/unk_800400C0.h`, new leaf parser).
- Callers: constructed in `tu_3C030` and seg2 `tu_90C10`; `func_800113CC` called from seg3
  `tu_10B520`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80010F40` | `vfunc6(name, binary)`: load the file | vtable | matching | |
| `func_80011118` | `vfunc4(file)`: read the track array | vtable | matching | |
| `func_8001124C` | `vfunc5(file)`: read the named parts | vtable | matching | |
| `func_800113CC` | mirror: negate y of each part's vec2, vec1, pos and of the keyframes | seg3 | matching | |
| `func_80011500` | set the heap id `D_8006F600` | `tu_7FE0` | matching | |
| `func_8001150C` | `vfunc3`: free everything, reset the name table | vtable, dtor | matching | |
| `_._12Unk_80000FA0`, `__12Unk_80000FA0` | destructor, constructor | | matching | |
| `_._12Unk_80000EF0` | local copy of the text parser's implicit destructor | local vtable | matching | |
| `func_80011630`…`func_80011870` | accessors: part pos / vec2 / speed / vec1 / field26 / field24 (twice, and minus 1), the track data, track count, track i, part index by name, part by name, part i, part count, loaded | (none in the ROM) | matching (inline) | |

## Open questions
- `CmbModelPartData::vec1`/`vec2` are copied as a `Vec3f` (plus a fourth float for vec2): the
  fields look like `Vec3f vec1; Vec3f vec2; f32 vec2w;` (reported; written with casts here).
  The mirror matched only with the vec2 store through an inline helper taking the part pointer
  and the fourth float by value (`setPartVec2`), probably an inline `CmbModelPartData` setter.

## Reported to the coordinator
- `CmbModelPartData` (`tu_11890`): `vec1` is a `Vec3f`, `vec2` a `Vec3f` plus a float (struct
  copies in `func_80011668`/`func_800116D0`/`func_800113CC`).
