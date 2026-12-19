# src/seg2/free_camera — FreeCamera, a free-flying camera driver

## Summary
- Purpose: `FreeCamera : CameraDriver` (0x1E0 bytes, one instance `gFreeCamera`; constructor
  and destructor set/clear it). Slot 60 (`updateCamera__10FreeCamerall(dt, selected)`): smooths the two turn
  inputs from slot 61 (`unk1C4/1C8`, averaged with the previous `unk1CC/1D0`), turns the forward
  vector about up (0,0,1) and about the side vector (`vec3_rotate_axis_angle`), clamps the four target
  rates (`unk19C`, `unk1A8`, `unk1A0`, `unk1A4`) to ±`unk1BC`, moves the current rates
  (`unk18C`, `unk198`, `unk190`, `unk194`) and two more (`unk1AC`, `unk1B4`) toward them, then
  moves the position: forward x `unk18C`, flat forward x `unk198`, side x `unk194`, minus
  `unk190` vertically, clamped to ±1023 per axis; when selected, it sets the camera's direction
  (with a ±2.2 x ±1.7 window) and position. Slots 63..78 set a target rate to 0 or ±`unk1BC`
  (the rider input handler's codes 22..37).
- Strings: none. Data owned: `.rodata` the up vector (0,0,1) of slot 60 and its literals, the
  vtable `_vt.10FreeCamera` (`_vt.10FreeCamera`, compiled; an alias keeps the atlas name);
  `.data` `gFreeCamera` (compiled; 12 bytes of padding after it).
- Types: `FreeCamera` (`include/types/free_camera.h`); `CameraDriver`'s 0x18C..0x198 are
  floats (rates).
- Versions: identical.
- Emission: built `-O3` (`O3_SRCS`): `updateCamera__10FreeCamerall` in place, the rest after it in reverse source order.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `updateCamera__10FreeCamerall` | `vfunc60`: fly | vtable, `camera_rig` | matching | |
| `setTurnInput__10FreeCameralffl` | `vfunc61`: new turn inputs (keeps the previous) | vtable, `camera_input` | matching | |
| `_._10FreeCamera` | destructor | vtable | matching (alias) | `_._10FreeCamera` |
| `__10FreeCamera` | constructor (asm label) | `game_session` | matching | `__10FreeCamera` |
| `glideMinusOff__10FreeCamera`..`strafePlus__10FreeCamera` | `vfunc78`..`vfunc63`: set a target rate | vtable | matching | |
| `FreeCamera_GetInstance` | returns `gFreeCamera` (free function) | | matching | |

## Reported to the coordinator
- Renames: `_._10FreeCamera -> _._10FreeCamera`, `_vt.10FreeCamera -> _vt.10FreeCamera` (auto),
  optionally `__10FreeCamera -> __10FreeCamera`.
