# src/seg2/chase_camera — ChaseCamera, the paperboy's bike

## Summary
- Purpose: `ChaseCamera : CameraDriver` (0x464 bytes, one instance `gChaseCamera`, set by the
  constructor `__11ChaseCamera` and cleared by the destructor): the bike the rider's input
  handler drives. Slot 60 (`updateCamera__11ChaseCamerall`) is its physics step (with `updateView__11ChaseCameral`,
  `updateTargets__11ChaseCameral`); slots 63..78 set four steering inputs (0x420..0x42C) to 0/±1; `gear`
  (0x2B4) selects a row of the handling table `gChaseCameraZoomPresets` (`applyZoomPreset__11ChaseCameral`: speeds, angles in
  degrees converted to radians, and the camera's view angle), `setZoomStep__11ChaseCameral`/`cycleZoom__11ChaseCamera`
  map an 8-step selector (0x2B8; `cycleZoom__11ChaseCamera` cycles it, skipped in game modes 18 and 27,
  and reports it through `setCameraZoom__12GameSettingsUcSc`) onto gears 0,1,2,3,4,3,2,1; a damped spring at
  0x2C4..0x2D4 (`stepSpring__11ChaseCameral`); `pushOutOf__11ChaseCameraP10GameObject` pushes it out of another object's radius;
  `Ground_DropPoint` (free function) drops a point onto the ground with `rayCastLocal__14WorldCollisionP5Vec3fT1P11GolTriangleT1`;
  `Math_TriangleAngle` (free) is the law-of-cosines angle through main's acos table `gAcosTable`.
- Strings: none. Data owned: `.rodata` literals, the constants (0,0,1) `sChaseCameraUp` and
  (0,0,-1) `D_800B4F84`, the vtable `_vt.11ChaseCamera` (asm stub; the class header is `#pragma
  interface`, so the compiler does not emit it while bodies are parked), two jump tables, then
  linker junk (`D_800B5288` stub). `.data` `gChaseCameraZoomPresets` (7 rows of 9 floats), `gChaseCameraSnap`
  (set by `requestSnap__11ChaseCamera`), `D_80127640`..`D_80127658`, `gChaseCamera`.
- Types: `ChaseCamera`, `ChaseCamera_Params` (`include/types/chase_camera.h`); the members
  at 0x2DC/0x348/0x3B4 are world_collision's `GroundProbe` (stand-in header `unk_800EFEBC.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `applyZoomPreset__11ChaseCameral` | apply a gear's handling row | NON_MATCHING tier 1 |
| `__11ChaseCamera` | constructor | NON_MATCHING tier 2 |
| `trackTarget__11ChaseCamera` | follow `unk1E0`: target point twice its up vector ahead, the player's ground point (`unk47C.ground`) kept within `unk29C` in height | matching (pass 8) |
| `updateView__11ChaseCameral`, `updateTargets__11ChaseCameral`, `updateCamera__11ChaseCamerall` | view direction and camera point; the driver's goal direction/position; the frame step (see the source comments) | NON_MATCHING tier 3 drafts (pass 8; `updateCamera` has `attachToPlayer`, `updateSlope`, `stepSpring` inlined in the ROM) |
| `calcHeading__11ChaseCamera` | heading and side vectors from the target | matching |
| `pushOutOf__11ChaseCameraP10GameObject` | push out of another object | matching |
| `glideMinusOff__11ChaseCamera`..`strafePlus__11ChaseCamera` | `vfunc78`..`vfunc63`: steering inputs | matching |
| `moveTo__11ChaseCameraP5Vec3fl` | `vfunc32`: set position, update the camera | matching |
| `render__11ChaseCamera` | `vfunc27`: draw the world object while active and `unk1D4` clear | matching (pass 8) |
| `stepSpring__11ChaseCameral` | damped spring step | matching |
| `updateSlope__11ChaseCamera` | `unk2B0` from the slope, clamped | matching |
| `attachToPlayer__11ChaseCamera` | the player's nearest group-3 object: carried if flag 0x100 (Player 0x234), else separated (`testAndSeparate` called on `&gCollisionManager->table`) | matching (pass 8) |
| `func_800D32F0` | `desc->unk64` is 6 or 20 | matching (pass 8) |
| `Math_TriangleAngle` | law-of-cosines angle (free) | NON_MATCHING tier 1 |
| `requestSnap__11ChaseCamera` | `gChaseCameraSnap = 1` | matching |
| `Ground_DropPoint` | drop onto the ground (free) | matching |
| `setTurnInput__11ChaseCameralffl` | `vfunc61`: turn inputs | matching |
| `calcFollowOffset__11ChaseCamera`, `follow__11ChaseCameraP14ScriptedObject` | offset to the followed object / follow it | matching |
| `setCamera__11ChaseCameraP13GolCameraBase` | `vfunc62`: set the camera, move to it | matching |
| `_._11ChaseCamera` | destructor | matching (alias) |
| `setZoomStep__11ChaseCameral`, `cycleZoom__11ChaseCamera` | selector to gear | matching |
| `func_800D3714`..`ChaseCamera_GetInstance` | accessors; `ChaseCamera_GetInstance` returns `gChaseCamera` (free) | matching |

## Open questions
- The asm functions need: `Player` (the player) as an `ScriptedObject` with fields 0x234 and
  0x494; `GameObject::unk5C`/`unk70`'s classes; `gCollisionManager`'s class (goto_motion) and
  `testAndSeparate__14WorldCollisionP10GameObjectT1` (collision_grid).
- Pass 4 left the three physics functions as asm (not drafted).

## Reported to the coordinator
- Renames: `_._11ChaseCamera -> _._11ChaseCamera`, `_vt.11ChaseCamera -> _vt.11ChaseCamera` (auto),
  optionally `__11ChaseCamera -> __11ChaseCamera`.

## Pass 8
- `unk22C` is a `Vec3f` (the centre of `unk458`, with its radius `unk238`), typed so.
- `D_80127640` (camera clear of `unk458`), `D_80127644` (last view direction), `D_80127654`,
  `D_80127658` (`.data`) declared in `chase_camera.h`.
- `Player::unk234` holds a `GameObject*` (what the player carries): proposed type.
- `testAndSeparate__14WorldCollisionP10GameObjectT1` is called with the grid as `this` here and the
  manager in collision_grid: it is likely not a WorldCollision method (see collision_grid).
