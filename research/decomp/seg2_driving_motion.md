# src/seg2/driving_motion — DrivingMotion, the behaviour that drives the player

## Summary
- Purpose: an `MotionState` (kind 0x3A) made for the player (`gPlayer`): it keeps
  pointers to six of the player's ground probes (player + 0x260 + 0x6C * i), a timer (0x294
  frames, restarted by `respawn__13DrivingMotion` unless the player is busy, `isFast__6Player`), start and
  two more positions. Its update (`update__13DrivingMotionl`, 0x3270 bytes: the largest function of the
  pass) and vfunc3/vfunc6 are still asm. `Driving_SnapToGround` puts a point on the ground within 10
  units (the effect system's ray, `rayCastLocal__14WorldCollisionP5Vec3fT1P11GolTriangleT1`); `Driving_PickGround` probes two grounds (the
  player's alternative ground `0x234`) and picks one; collision_grid calls `Driving_SnapToGround`.
- Data owned: `.rodata` the literals of the asm functions, `_vt.13DrivingMotion` (vtable: an
  `INCLUDE_RODATA` stub, the header's `#pragma interface` keeping the compiler from emitting
  it, because the ROM has it before the constructor's literals), 10.0 of `Driving_SnapToGround`;
  `.data` `sDrivingClampedLen` (stub).
- Types: `DrivingMotion` (`include/types/driving_motion.h`); free functions in `driving_motion.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `begin__13DrivingMotion` | vfunc3: marks the player driven (0x1B8), takes the tuning from keys 0x33 (/8, else 2), 0x32 (14), 0x3D (1/16), 0x3E (20), 0x40 (= 0x32's), 0x3F (twice it), clears the probes' contact; 0x44 = 0.5 + settings byte 0x1E / 100 | vtable | matching (pass 8) | |
| `reset__13DrivingMotion` | vfunc6: back to the safe position (5 up), level, facing as before (turned round when upside down), stopped, second ground cleared, stunned 5 s; the camera blends back (3.0) | vtable, `respawn__13DrivingMotion` | NON_MATCHING tier 2 (pass 8) | |
| `update__13DrivingMotionl` | vfunc4: drives the player (0x3270 bytes) | vtable | asm | |
| `init__13DrivingMotionlP14ScriptedObject` | vfunc1: base, then the start positions | vtable | matching | |
| `Driving_PickGround` | the world's ground under a point and, with the player's second ground (`Player::unk234`, now typed `CollideObject*`), that one's; picks the second when found and higher | `update__13DrivingMotionl` | NON_MATCHING tier 2 (pass 8) | |
| `_._13DrivingMotion` | destructor | | matching (`.set` alias) | `_._13DrivingMotion` |
| `__13DrivingMotion` | constructor (kind 0x3A) | motion_state_factory | NON_MATCHING tier 1 | `__13DrivingMotion` |
| `respawn__13DrivingMotion` | restarts the timer | | matching | |
| `Driving_SnapToGround` | puts a point on the ground | collision_grid, this TU | matching | |
| `hasPendingSafePos__13DrivingMotion`, `getPendingSafePos__13DrivingMotionP5Vec3f`, `getSafePos__13DrivingMotionP5Vec3f` | getters (0x94, 0x88, 0x7C) | | matching | |

## Pass 8
- `reset` calls `startJump__12TrickCounter` (the ROM's `jal`): here through player.h's free-function alias `TrickCounter_startJump`, since the in-class body would be inlined. The original's driving_motion did not see that body inline.
- `begin`'s literals are compiled (scope literal); the vtable stays a stub under `#pragma interface`.

## Reported to the coordinator
- Renames (auto): `_vt.13DrivingMotion -> _vt.13DrivingMotion`, `_._13DrivingMotion -> _._13DrivingMotion`,
  `__13DrivingMotion -> __13DrivingMotion`.
- Fields of the player (R3): six `GroundProbe` probes at 0x260 + 0x6C * i, a word at 0x234
  (`Driving_PickGround`). The constructor uses a file-local `playerProbe` accessor until then.
- Borrowed `WorldCollision` (G): `rayCastLocal__14WorldCollisionP5Vec3fT1P11GolTriangleT1` (ray), `setWorld__14WorldCollisionP13CollideObject`.
- Left as asm: `begin__13DrivingMotion`, `reset__13DrivingMotion`, `update__13DrivingMotionl`, `Driving_PickGround` (no draft).
