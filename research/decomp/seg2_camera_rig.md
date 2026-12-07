# src/seg2/camera_rig — CameraRig, the round's camera rig

## Summary
- Purpose: `CameraRig` (0x40 bytes, no vtable; constructor `__9CameraRig` stores `this` in
  `gCameraRig`, destructor clears it; built by `game_session`). `setup__9CameraRig` sets it up: the
  platform factory (`GameContext::unk48->unk6C`, `N64Platform`) makes two `N64Camera`s, both
  registered with the track-object manager's render device (`gTrackObjManager->device`, slot 9):
  `unkC` a fixed camera (eye (0,0,32), fov 60, clip 5..900, window ±2 x ±1.5) and `unk8` the
  game view (eye `unk18` (30,30,30), clip distances and view angle from `GameSubContext`
  0xB8..0xC0, a 4:3 window). Then up to two round objects (`CameraDriver`, `unk10`) drive the
  cameras; `unk3C` selects one, whose orientation/projection getters the rest forward to;
  `update__9CameraRigl(dt)` runs each one's slot 60 (with "selected" as the second argument);
  `releaseCameras__9CameraRig` gives the cameras back to the factory.
- The camera setters (`node->vfunc18` + dirty flag, etc.) are inlined copies of
  `GolCameraBase`'s (`gol_camera_base` emits them): file-local `static inline` helpers here.
- Strings: none. Data owned: `.rodata` `setup__9CameraRig`'s literals (the last, `D_800B55B4`, a
  stub with the linker junk after it); `.data` `gCameraRig` (the instance; the 16-byte piece
  also holds `gCameraInputButtonMap`, a button map that only `input_router`'s data points to: its owner is
  open).
- Types: `CameraRig` (`include/types/camera_rig.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `setup__9CameraRig` | set up the two cameras | `game_session` | NON_MATCHING tier 1 | |
| `project__9CameraRigP5Vec3fT1`..`getForward__9CameraRigP5Vec3f` | selected object's project / orientation / up / forward | | matching | |
| `setDriver__9CameraRiglP12CameraDriver` | set object `i`; select it if none selected | `game_session` | matching | |
| `selectDriver__9CameraRigl` | select object `i` and reset it | `game_session` | matching | |
| `releaseCameras__9CameraRig` | release the cameras | | matching | |
| `update__9CameraRigl` | update the objects (slot 60) | | matching | |
| `_._9CameraRig` | destructor | | matching (alias) | `_._9CameraRig` |
| `__9CameraRig` | constructor (asm label) | `game_session` | matching | `__9CameraRig` |

## Open questions
- The viewport `setup__9CameraRig` builds from the device surface's size is never passed on (a
  dead local the original kept).

## Reported to the coordinator
- Renames: `_._9CameraRig -> _._9CameraRig` (auto), optionally `__9CameraRig ->
  __9CameraRig`.
