# src/seg3/movie_camera_event — the movie's camera event (MovieCameraEvent)

## Summary
- Purpose: a `.cdb` camera event (token 0x29): while it runs, the world camera named
  `cameraName` (found in the set's worlds on first start, ": Unable to find named camera") is
  on top of the movie's camera stack; optionally plays animation `anim` (token 0x2D) of the
  model the camera follows; `vfunc2` rebuilds the camera (`GolCameraBase::snapToTarget__13GolCameraBase`).
- Strings: ": Unable to find named camera", `""` (assert).
- Data owned: `.rodata` the two literals, then `_vt.16MovieCameraEvent` (the vtable).
- Types: `MovieCameraEvent` (`include/types/movie_camera_event.h`, `#pragma interface` while the vtable
  stays asm). The ROM's destructor is the implicit one; the header declares one while
  `_._16MovieCameraEvent` keeps its placeholder.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `read__16MovieCameraEventP11GolMovieSetP13GolFileParser` | reads the event | `readCameras__5MovieP13GolFileParser` | matching | |
| `update__16MovieCameraEventl` | `vfunc2`: updates the camera | vtable | matching | |
| `stop__16MovieCameraEventP5MovieP13MovieListener` | `vfunc6`: stop (pops the camera) | vtable | matching | |
| `begin__16MovieCameraEventP5MovieP13MovieListener` | `vfunc5`: start (finds and pushes the camera) | vtable | matching | |
| `__16MovieCameraEvent` | constructor | `readCameras__5MovieP13GolFileParser` | matching (vtable through `.set _vt.16MovieCameraEvent, _vt.16MovieCameraEvent`) | `__16MovieCameraEvent` |
| `getCamera__16MovieCameraEvent` | the camera (accessor) | — | matching | |
| `_._16MovieCameraEvent` | implicit destructor | vtable | NON_MATCHING tier 2 | `_._16MovieCameraEvent` |

## Reported to the coordinator
- Renames: `_vt.16MovieCameraEvent -> _vt.16MovieCameraEvent`, `__16MovieCameraEvent -> __16MovieCameraEvent`,
  `_._16MovieCameraEvent -> _._16MovieCameraEvent` (then drop the explicit destructor, the stub and the
  `.set`, and `#pragma interface` in the header).
- `GolCameraBase::sceneTarget` is cast to `GolAnimatedEntity*` for `setAnim__17GolAnimatedEntityl` (the animated
  model a camera follows).
