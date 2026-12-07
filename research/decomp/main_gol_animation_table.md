# src/main/gol_animation_table — GolAnimationTable, a model's animation database (`.adb`)

## Summary
- Purpose: `GolAnimationTable`, a `GolNameTable` of named parts (`CmbModelPartData`, 0x34 bytes)
  plus part tracks (`CmbModelPartTrack`, 0x14 bytes) and the keyframe arrays they index (an
  embedded `CmbModelPartTrackData` at +0xC). `vfunc6` loads it from a binary `.adb`
  (`GolBinParser`) or a text file (`GolAnimationTextParser`, a leaf of `GolTextParser`): token 0x27 the
  keyframes (`CmbModelPartTrackData::read__21CmbModelPartTrackDataP13GolFileParser`), 0x2B the tracks (`vfunc4`), 0x2C the parts
  (`vfunc5`: each part is `0x2C <name>` then `CmbModelPartData::read`, and is entered in the name
  table by its first 8 characters). `mirrorY__17GolAnimationTable` mirrors the whole set in y. The rest are
  accessors (all emitted because the header is `#pragma interface` and this TU has the
  `#pragma implementation`).
- Strings: `""` (assert), `".adb"` (binary extension).
- Data owned: `.rodata` the literals `""`, `".adb"` (scope `literal`), the local copy of
  `_vt.22GolAnimationTextParser`, `_vt.17GolAnimationTable`, then junk (`pad/main_80000FD8`, "version ");
  `.data` `gAnimationTableHeap` (heap id for the arrays, -1; set by `AnimationTable_SetHeap` from `pak_note_name`),
  then padding (`pad/main_8006F604`).
- Types: `GolAnimationTable` (`include/types/gol_animation_table.h`, new, `#pragma interface`),
  `GolAnimationTextParser` (`include/types/gol_text_parser.h`, new leaf parser).
- Callers: constructed in `n64_scene` and seg2 `track_obj_manager`; `mirrorY__17GolAnimationTable` called from seg3
  `world`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__17GolAnimationTablePCcl` | `vfunc6(name, binary)`: load the file | vtable | matching | |
| `readTracks__17GolAnimationTableP13GolFileParser` | `vfunc4(file)`: read the track array | vtable | matching | |
| `readAnims__17GolAnimationTableP13GolFileParser` | `vfunc5(file)`: read the named parts | vtable | matching | |
| `mirrorY__17GolAnimationTable` | mirror: negate y of each part's vec2, vec1, pos and of the keyframes | seg3 | matching | |
| `AnimationTable_SetHeap` | set the heap id `gAnimationTableHeap` | `pak_note_name` | matching | |
| `clear__17GolAnimationTable` | `vfunc3`: free everything, reset the name table | vtable, dtor | matching | |
| `_._17GolAnimationTable`, `__17GolAnimationTable` | destructor, constructor | | matching | |
| `_._22GolAnimationTextParser` | local copy of the text parser's implicit destructor | local vtable | matching | |
| `getAnimPos__17GolAnimationTablelPf`…`isLoaded__17GolAnimationTable` | accessors: part pos / vec2 / speed / vec1 / field26 / field24 (twice, and minus 1), the track data, track count, track i, part index by name, part by name, part i, part count, loaded | (none in the ROM) | matching (inline) | |

## Open questions
- `CmbModelPartData::vec1`/`vec2` are copied as a `Vec3f` (plus a fourth float for vec2): the
  fields look like `Vec3f vec1; Vec3f vec2; f32 vec2w;` (reported; written with casts here).
  The mirror matched only with the vec2 store through an inline helper taking the part pointer
  and the fourth float by value (`setPartVec2`), probably an inline `CmbModelPartData` setter.

## Reported to the coordinator
- `CmbModelPartData` (`cmb_model_part_data`): `vec1` is a `Vec3f`, `vec2` a `Vec3f` plus a float (struct
  copies in `getBounds__17GolAnimationTablelP5Vec3fPf`/`getVelocity__17GolAnimationTablelP5Vec3f`/`mirrorY__17GolAnimationTable`).
