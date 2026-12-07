# src/seg3/material_anim — `.mab` material animations (MaterialAnim)

## Summary
- Purpose: a world's `.mab` resource (binary, or text through the leaf parser `GolMaterialAnimTextParser`):
  an array of keys (`MaterialKey`: a material looked up by name in the render device, and the
  frame it starts on) and an array of tracks (`MaterialAnimTrack`, material_anim_track; each `{ 0x27 first count
  0x29 length 0x2A fps }`, defaults 0, 1, 1, 30). `update__12MaterialAniml` advances the playing tracks
  (the world, world's `update__5Worldl`); the movie's model events use the tracks through the
  movie set (movie_set).
- Strings: `""`, ".mab".
- Data owned: `.rodata` `""`, ".mab", `D_8012D020` (local vtable copy of `GolMaterialAnimTextParser`),
  `_vt.12MaterialAnim` (the vtable); `.data` `gMaterialAnimHeapId` (heap id, setter `MaterialAnim_SetHeapId`).
- Types: `MaterialAnim` (`include/types/material_anim.h`, extended), `GolMaterialAnimTextParser`
  (`include/types/gol_text_parser.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `load__12MaterialAnimP15GolRenderDevicePCcl` | `vfunc2`: load | NON_MATCHING tier 1: matches; the parser's local copies need their names | |
| `readKeys__12MaterialAnimP15GolRenderDeviceP13GolFileParser` | read the keys | NON_MATCHING tier 2 | |
| `readTracks__12MaterialAnimP13GolFileParser` | read the tracks | NON_MATCHING tier 3 | |
| `MaterialAnim_SetHeapId` | heap id setter | matching | |
| `update__12MaterialAniml` | advance the playing tracks | matching | |
| `release__12MaterialAnim` | `vfunc3`: free | matching | |
| `_._12MaterialAnim` | destructor | NON_MATCHING tier 1: matches, needs its name | `_._12MaterialAnim` |
| `__12MaterialAnim` | constructor | matching (`asm` label) | `__12MaterialAnim` |
| `func_80147DC4` | the text parser's implicit destructor (local copy) | asm (compiler-made) | `_._12Unk_8012D020` (static) |
| `getKeyCount__12MaterialAnim`…`isLoaded__12MaterialAnim` | accessors | matching | |

## Reported to the coordinator
- Renames: `_vt.12MaterialAnim -> _vt.12MaterialAnim`, `_._12MaterialAnim -> _._12MaterialAnim`,
  `__12MaterialAnim -> __12MaterialAnim`, `D_8012D020 -> _vt.12Unk_8012D020` (static),
  `func_80147DC4 -> _._12Unk_8012D020` (static; `func_80147398` in world is the same copy
  for another leaf parser).
- The three functions that share the `""` at the head of `.rodata` stay on the asm side together.
