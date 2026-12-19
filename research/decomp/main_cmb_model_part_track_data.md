# src/main/cmb_model_part_track_data — CmbModelPartTrackData, keyframe tracks of model parts

## Summary
- Purpose: `CmbModelPartTrackData` (Lego Racers name, tentative): three heap arrays shared by a
  model's part tracks — offsets (`Vec3f`), rotations (quaternions as four `s8` scaled by 127)
  and key times (`u16`) — loaded from a `.adb` binary file (`GolBinParser`) or a text file
  (`GolTrackTextParser`, paperboy-n64's Lorikeet), and sampled at a time: linear interpolation of
  offsets, `quat_nlerp` (paperboy-n64's `quat_nlerp`) of rotations, wrapping from the last
  key to the first. Ported from paperboy-n64 `src/cmb_model_part_track_data.cpp`.
- Strings: `".adb"` (binary track file extension), `""` (assert message).
- Data owned: `.rodata` the literals `""`, `".adb"`, `127.0f`, `1/127.0f` (scope `literal`),
  the local copy of `_vt.18GolTrackTextParser` (the text parser this TU constructs), then junk
  (`pad/main_800019C4`); `.data` `gTrackDataHeap` (heap id for the arrays, initially -1; defined in
  the C), then padding (`pad/main_80070B04`).
- Types: `CmbModelPartTrackData`, `CmbModelPartTrack`, `Quat4b`
  (`include/types/cmb_model_part_track_data.h`);
  `GolTextParser` (paperboy-n64's OtherBird) and its leaf `GolTrackTextParser`
  (`include/types/gol_text_parser.h`, new).
- Emission: `-O3`; `load` to `sampleRotation` in place, the rest the tail. `load` asks whether a file is loaded through an inline function: three
  instructions more, which keep it in place.
- Versions: identical code; the junk after the `.rodata` differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__21CmbModelPartTrackDataPCcl` | load from a file (binary or text) | | matching | |
| `read__21CmbModelPartTrackDataP13GolFileParser` | parse the `{ OFFSET [..] ROTATION [..] TIME [..] }` blocks | | matching | |
| `sampleOffset__21CmbModelPartTrackDataP5Vec3fP17CmbModelPartTrackfl` | sample a track's offset at a time | | matching | |
| `sampleRotation__21CmbModelPartTrackDataPfP17CmbModelPartTrackfl` | sample a track's rotation at a time | | matching | |
| `getRotation__21CmbModelPartTrackDatalPf` | rotation i as four floats | | matching | |
| `setHeap__21CmbModelPartTrackDatal` | static: sets `gTrackDataHeap` | | matching | |
| `mirrorY__21CmbModelPartTrackData` | mirror: negates offset y and rotation y, w | | matching | |
| `free__21CmbModelPartTrackData` | frees the arrays | | matching | |
| `_._21CmbModelPartTrackData`, `__21CmbModelPartTrackData` | destructor, constructor | | matching | |
| `_._18GolTrackTextParser` | local copy of the text parser's implicit destructor | local vtable | matching | |

## Reported to the coordinator
- New header `include/types/gol_text_parser.h`: `GolTextParser` (paperboy-n64's OtherBird, methods
  in `gol_text_parser`, no owner) with a 0x650 pad and the `vfunc21` override labelled `lookupKeyword__13GolTextParserPcl`;
  leaf classes `GolTrackTextParser`, `GolMaterialTextParser`, `GolModelTextParser` (W6's TUs). Other workers'
  TUs (magpie `gol_keyword_parser`, `gol_bounding_volume`) use the same base.
