# src/seg3/material_anim — `.mab` material animations (MaterialAnim)

## Summary
- Purpose: a world's `.mab` resource (binary, or text through the leaf parser `GolMaterialAnimTextParser`):
  an array of keys (`MaterialKey`: a material looked up by name in the render device, and the
  frame it starts on) and an array of tracks (`MaterialAnimTrack`, material_anim_track; each `{ 0x27 first count
  0x29 length 0x2A fps }`, defaults 0, 1, 1, 30). `update__12MaterialAniml` advances the playing tracks
  (the world, world's `update__5Worldl`); the movie's model events use the tracks through the
  movie set (movie_set).
- Strings: `""`, ".mab".
- Data owned: `.rodata` `""`, ".mab", `_vt.25GolMaterialAnimTextParser` (local vtable copy of `GolMaterialAnimTextParser`),
  `_vt.12MaterialAnim` (the vtable); `.data` `gMaterialAnimHeapId` (heap id, setter `MaterialAnim_SetHeapId`).
- Types: `MaterialAnim` (`include/types/material_anim.h`, extended), `GolMaterialAnimTextParser`
  (`include/types/gol_text_parser.h`).
- Versions: identical.
- Build: `-O3` (the Makefile's `O3_SRCS`), the source in its natural order: the small functions come out
  after the larger ones, in reverse order of definition. Matches whole in both versions.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `load__12MaterialAnimP15GolRenderDevicePCcl` | `vfunc2`: load | matching | |
| `readKeys__12MaterialAnimP15GolRenderDeviceP13GolFileParser` | read the keys | matching | |
| `readTracks__12MaterialAnimP13GolFileParser` | read the tracks | matching | |
| `MaterialAnim_SetHeapId` | heap id setter | matching | |
| `update__12MaterialAniml` | advance the playing tracks | matching | |
| `release__12MaterialAnim` | `vfunc3`: free | matching | |
| `_._12MaterialAnim` | destructor | matching | `_._12MaterialAnim` |
| `__12MaterialAnim` | constructor | matching | `__12MaterialAnim` |
| `_._25GolMaterialAnimTextParser` | the text parser's implicit destructor (local copy) | matching (compiler-made) | `_._12Unk_8012D020` (static) |
| `getKeyCount__12MaterialAnim`…`isLoaded__12MaterialAnim` | accessors | matching | |

## Reported to the coordinator
- Renames (the compiler's local copies, in the object under these names already):
  `_vt.25GolMaterialAnimTextParser -> _vt.25GolMaterialAnimTextParser`, `_._25GolMaterialAnimTextParser -> _._25GolMaterialAnimTextParser` (static).
