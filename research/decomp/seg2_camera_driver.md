# src/seg2/camera_driver — CameraDriver, a round object that drives a camera

## Summary
- Purpose: `CameraDriver : ScriptedObject` (scripted_object's round object, itself on game_object's
  `GameObject`), 0x1E0 bytes: a camera (`camera`, a `GolCameraBase`, set through slot 62), a
  smoothed position `unk150` and forward vector `unk15C` (`followTarget__12CameraDriverl` blends them toward
  the entity's position and the offsets `unk174`/`unk180` with the factor exp(-dt/1000 *
  unk1D8), summed as a series), the up vector `unk168`, steering state `unk18C..unk1D4` and
  the step `unk1BC` that `increaseSpeed__12CameraDriver`/`decreaseSpeed__12CameraDriver` raise and lower. Slots 63..78 are empty
  here; camera_input's input handler calls them (rider controls), and the subclasses
  `ChaseCamera` (chase_camera, the paperboy's bike, `gChaseCamera`) and `FreeCamera` (free_camera,
  `gFreeCamera`) override them.
- `setViewAngle__12CameraDriverf` sets the view angle `unk1DC` and gives the camera a 4:3 near-plane window
  (`GolCameraBase::vfunc5`) from `GameSubContext::unkBC`; `getFarPoint__12CameraDriverP5Vec3f` places a point
  ahead of the entity at the camera's far distance; `getViewMatrix__12CameraDriverP5Mat3f` builds the 3x3 orientation
  (up x forward, -up, forward).
- Strings: none. Data owned: `.rodata` the literals (100, 0.001, 1.0 double, 1/64 ...), the
  vtable `_vt.12CameraDriver` (`_vt.12CameraDriver`, 78 slots), then linker junk
  (`pad/seg2_800B4DD8`).
- Types: `CameraDriver` (`include/types/camera_driver.h`, `#pragma interface`). The base classes
  `GameObject`/`ScriptedObject` are defined here too (`include/types/game_object.h`,
  `scripted_object.h`) for want of their owners' headers: slots and the fields the vehicles read.
- Versions: identical.
- Emission: the ROM has `followTarget__12CameraDriverl`'s literals, then the vtable, then everything else's
  literals: `followTarget__12CameraDriverl` (and `setBlendRate__12CameraDriverf`) are ordinary, every later body is an `inline`
  definition emitted after the vtable (written in reverse ROM order, with `#pragma
  implementation`; checked: all of them match that way). While three bodies are parked the file
  has every body ordinary in ROM order and the vtable as an asm stub (`#pragma interface`,
  no implementation).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `followTarget__12CameraDriverl` | blend position/forward toward targets by exp(-k dt) | chase_camera, free_camera | NON_MATCHING tier 2 | |
| `setBlendRate__12CameraDriverf` | set `unk1D8` (blend rate) | | matching | |
| `getFarPoint__12CameraDriverP5Vec3f` | point ahead at the camera's far distance | | NON_MATCHING tier 1 | |
| `setViewAngle__12CameraDriverf` | set the view angle, the camera window | chase_camera, free_camera | NON_MATCHING tier 1 | |
| `project__12CameraDriverP5Vec3fT1` | `camera->vfunc9` (project a point) | camera_rig | matching | |
| `Math_Product3` | a * b * c (free function) | | matching | |
| `setGoalDir__12CameraDriverP5Vec3f`..`getGoalPos__12CameraDriverP5Vec3f` | set/get `unk180`, `unk174` | chase_camera | matching | |
| `getViewMatrix__12CameraDriverP5Mat3f` | orientation matrix | camera_rig | matching | |
| `getUp__12CameraDriverP5Vec3f`, `getForward__12CameraDriverP5Vec3f` | get up / forward | camera_rig | matching | |
| `decreaseSpeed__12CameraDriver`, `increaseSpeed__12CameraDriver` | lower / raise the step `unk1BC` | camera_input | matching | |
| `resetSteering__12CameraDriver` | reset steering state | here, camera_rig | matching | |
| `setCamera__12CameraDriverP13GolCameraBase` | `vfunc62`: set the camera | vtable | matching | |
| `release__12CameraDriver` | `vfunc24`: the base's | vtable | matching | |
| `setTurnInput__12CameraDriverlffl`, `updateCamera__12CameraDriverll` | `vfunc61`, `vfunc60`: empty | vtable | matching | |
| `reset__12CameraDriver` | `vfunc57`: reset at the rig camera's position | vtable | matching | |
| `_._12CameraDriver` | destructor | vtable, chase_camera, free_camera | matching (alias) | `_._12CameraDriver` |
| `__12CameraDriver` | constructor | chase_camera, free_camera | matching (alias) | `__12CameraDriver` |
| `getBlendRate__12CameraDriver`..`setSmoothedPos__12CameraDriverP5Vec3f` | get `unk1D8`, set forward, set position | | matching | |
| `glideMinusOff__12CameraDriver`..`strafePlus__12CameraDriver` | `vfunc78`..`vfunc63`: empty | vtable | matching | |
| `func_800D0AF0`, `func_800D0AF8` | empty (unreferenced) | | matching | |
| `func_800D0B00`..`func_800D0B50` | set `unk1B8`/`unk1B0` to 0 / ±0.01 | | matching | |
| `getCamera__12CameraDriver` | get the camera | | matching | |

## Reported to the coordinator
- Renames: `_._12CameraDriver -> _._12CameraDriver`, `__12CameraDriver -> __12CameraDriver`,
  `_vt.12CameraDriver -> _vt.12CameraDriver` (auto); then drop the aliases at the end of the file.
  The base's destructor `_._14ScriptedObject` is `_._14ScriptedObject` (aliased here too).
- Classes owned by others, defined here: `GameObject` (game_object), `ScriptedObject` (scripted_object);
  `CameraRig` (camera_rig, mine). See the report for the slot signatures used.
