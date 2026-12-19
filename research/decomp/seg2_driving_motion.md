# src/seg2/driving_motion — DrivingMotion, the behaviour that drives the player

## Summary
- Purpose: an `MotionState` (kind 0x3A) made for the player (`gPlayer`): it keeps
  pointers to six of the player's ground probes (player + 0x260 + 0x6C * i), a timer (0x294
  frames, restarted by `respawn__13DrivingMotion` unless the player is busy, `isMonster__6Player`), start and
  two more positions. Its update (`update__13DrivingMotionl`, 0x3270 bytes) does the driving. `Driving_SnapToGround` puts a point on the ground within 10
  units (the effect system's ray, `rayCastLocal__14WorldCollisionP5Vec3fT1P11GolTriangleT1`); `Driving_PickGround` probes two grounds (the
  player's alternative ground `0x234`) and picks one; collision_grid calls `Driving_SnapToGround`.
- Data owned: `.rodata` the literals, `_vt.13DrivingMotion` after `update`'s, then the constructor's and
  `Driving_SnapToGround`'s; `.data` `sDrivingClampedLen` and two 1.0s nothing refers to
  (`D_80129014`, `D_80129018`).
- Built `-O3`, matches whole: `begin`, `reset`, `update` in place, the rest is the tail. `respawn` is written before `update` (inlined there);
  `Driving_PickGround` and `init` after it (`update` calls `Driving_PickGround`, 5 arguments, limit 104 instructions).
- Types: `DrivingMotion` (`include/types/driving_motion.h`); free functions in `driving_motion.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `begin__13DrivingMotion` | vfunc3: marks the player driven (0x1B8), takes the tuning from keys 0x33 (/8, else 2), 0x32 (14), 0x3D (1/16), 0x3E (20), 0x40 (= 0x32's), 0x3F (twice it), clears the probes' contact; 0x44 = 0.5 + settings byte 0x1E / 100 | vtable | matching (pass 8) | |
| `reset__13DrivingMotion` | vfunc6: back to the safe position (5 up), level, facing as before (turned round when upside down), stopped, second ground cleared, stunned 5 s; the camera blends back (3.0) | vtable, `respawn__13DrivingMotion` | matching | |
| `update__13DrivingMotionl` | vfunc4: drives the player (0x3270 bytes): steering and pitch (levelling toward 30 degrees nose up), speed toward the ground's top speed or braking, sideways slide damped by grip, gravity (key 0x34; a third with the moon cheat), the easy-route clamp (12/13 units, `sDrivingClampedLen`), wall rays ahead and behind, the two wheels' grounds (surface factors 0x4/0x8/0xC/0x24/0x28 and its name at 0x18), head-on walls and upside-down crashes, landing events (0x86..0x8A), the trick award with "FXfont"/"FXbundle", the lean into turns, the safe respawn point | vtable | matching | |
| `init__13DrivingMotionlP14ScriptedObject` | vfunc1: base, then the start positions | vtable | matching | |
| `Driving_PickGround` | the world's ground under a point and, with the player's second ground (`Player::unk234`, now typed `CollideObject*`), that one's; picks the second when found and higher | `update__13DrivingMotionl` | matching | |
| `_._13DrivingMotion` | destructor | | matching | `_._13DrivingMotion` |
| `__13DrivingMotion` | constructor (kind 0x3A) | motion_state_factory | matching | `__13DrivingMotion` |
| `respawn__13DrivingMotion` | restarts the timer | | matching | |
| `Driving_SnapToGround` | puts a point on the ground | collision_grid, this TU | matching | |
| `hasPendingSafePos__13DrivingMotion`, `getPendingSafePos__13DrivingMotionP5Vec3f`, `getSafePos__13DrivingMotionP5Vec3f` | getters (0x94, 0x88, 0x7C) | | matching | |

## Pass 8
- `reset` calls `startJump__12TrickCounter` (the ROM's `jal`): here through player.h's free-function alias `TrickCounter_startJump`, since the in-class body would be inlined. The original's driving_motion did not see that body inline.
- `begin`'s literals are compiled (scope literal).

- A probe's `surface` is the `GroundType` (ground_table) of the material hit, linked by name in `collision_world_object`. `update` reads `unk4` (speed factor), `unk8` (steering), `unkC` (grip), `unk24` (slide threshold) and `unk28` (slide damping). `rayCast__14WorldCollisionP5Vec3fT1P11GolTriangleT1T1Pl`'s last parameter receives the hit `GroundType*` (cast here).
- Fields named here (DrivingMotion is this TU's): 0x1C `lean` (f32), 0x98 `surfaceName`.

## `update__13DrivingMotionl`
- Two unused `Vec3f`s stand in the rail block (`unused1`, `unused2`): the frame has two more 12-byte slots before the route
  clamp than the code uses. They could as well belong to the block that damps the slide; nothing tells which.
- The route clamp is a macro (`CLAMP_TO_ROUTE`): its five vectors take slots one by one (the second use's last one is new),
  which an inline function's locals, one block, would not.
- The brake stops the bike when the speed changes sign (`speed * old < 0`); the draft multiplied the new speed by itself,
  so it never stopped and went back and forth around 0.

## Reported to the coordinator
- Fields of the player (R3): six `GroundProbe` probes at 0x260 + 0x6C * i, a word at 0x234
  (`Driving_PickGround`). The constructor uses a file-local `playerProbe` accessor until then.
- Borrowed `WorldCollision` (G): `rayCastLocal__14WorldCollisionP5Vec3fT1P11GolTriangleT1` (ray), `setWorld__14WorldCollisionP13CollideObject`.
