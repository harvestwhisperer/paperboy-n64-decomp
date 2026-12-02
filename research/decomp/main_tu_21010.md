# src/main/tu_21010 — CmbModelPartTrackData, keyframe tracks of model parts

## Summary
- Purpose: `CmbModelPartTrackData` (Lego Racers name, tentative): three heap arrays shared by a
  model's part tracks — offsets (`Vec3f`), rotations (quaternions as four `s8` scaled by 127)
  and key times (`u16`) — loaded from a `.adb` binary file (`GolBinParser`) or a text file
  (`Unk_80001910`, paperboy-n64's Lorikeet), and sampled at a time: linear interpolation of
  offsets, `func_8000F518` (paperboy-n64's `quat_nlerp`) of rotations, wrapping from the last
  key to the first. Ported from paperboy-n64 `src/cmb_model_part_track_data.cpp`.
- Strings: `".adb"` (binary track file extension), `""` (assert message).
- Data owned: `.rodata` the literals `""`, `".adb"`, `127.0f`, `1/127.0f` (scope `literal`),
  the local copy of `_vt.12Unk_80001910` (the text parser this TU constructs), then junk
  (`pad/main_800019C4`); `.data` `D_80070B00` (heap id for the arrays, initially -1; defined in
  the C), then padding (`pad/main_80070B04`).
- Types: `CmbModelPartTrackData`, `CmbModelPartTrack`, `Quat4b`
  (`include/types/cmb_model_part_track_data.h`, `#pragma interface`; this TU has the
  `#pragma implementation`, so the inline members are emitted here after the vtable);
  `Unk_800400C0` (paperboy-n64's OtherBird) and its leaf `Unk_80001910`
  (`include/types/unk_800400C0.h`, new).
- Versions: identical code; the junk after the `.rodata` differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80020410` | load from a file (binary or text) | | matching | |
| `func_80020548` | parse the `{ OFFSET [..] ROTATION [..] TIME [..] }` blocks | | matching | |
| `func_80020860` | sample a track's offset at a time | | matching | |
| `func_80020B00` | sample a track's rotation at a time | | matching | |
| `func_80020D24` | rotation i as four floats | | matching (inline) | |
| `func_80020DA4` | static: sets `D_80070B00` | | matching (inline) | |
| `func_80020DB0` | mirror: negates offset y and rotation y, w | | matching (inline) | |
| `func_80020E40` | frees the arrays | | matching (inline) | |
| `_._21CmbModelPartTrackData`, `__21CmbModelPartTrackData` | destructor, constructor | | matching (inline) | |
| `_._12Unk_80001910` | local copy of the text parser's implicit destructor | local vtable | matching | |

## Reported to the coordinator
- New header `include/types/unk_800400C0.h`: `Unk_800400C0` (paperboy-n64's OtherBird, methods
  in `tu_40CC0`, no owner) with a 0x650 pad and the `vfunc21` override labelled `func_800400C8`;
  leaf classes `Unk_80001910`, `Unk_80001A10`, `Unk_80001BF8` (W6's TUs). Other workers'
  TUs (magpie `tu_4A9C0`, `tu_E7550`) use the same base.
