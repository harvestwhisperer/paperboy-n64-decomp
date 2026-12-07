# src/seg2/chase_motion — ChaseMotion, the steering behaviour

## Summary
- Purpose: an `MotionState` (kind 0x32) that steers its object toward its target
  (`ScriptedObject::target`; away from it for kind 0x31, flee_motion's subclass) at a turn rate from
  key 0x33, around the nearest other object in the way (the effect system's
  `findTouching__13CollisionGridP5Vec3ffP10GameObject`; not for kind 0x33, `ChaseDumbMotion` here), and keeps it on the ground its
  probe (world_collision's `GroundProbe` at 0x10) finds, `height` (key 0x28) above it: on the ground it
  moves at the speed of key 0x32 (rate key 0x3D), in the air it falls (-16 per second²).
  Reaching the target sends key 0x3D (`handleEvent__14ScriptedObjectl`).
- Data owned: `.rodata` the float literals of vfunc4, `_vt.11ChaseMotion` (vtable, compiled through
  `#pragma implementation`, so it is emitted while vfunc4, the key function, is asm).
- Types: `ChaseMotion`, `ChaseDumbMotion` (`include/types/chase_motion.h`, `#pragma interface`);
  borrowed `GroundProbe` (worker G).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__11ChaseMotionl` | vfunc4: steers | vtable | NON_MATCHING tier 3 (0xAB8 vs 0xAF4) | |
| `_._15ChaseDumbMotion` | `ChaseDumbMotion` destructor | | matching (inline tail, `.set` alias) | `_._15ChaseDumbMotion` |
| `__15ChaseDumbMotion` | `ChaseDumbMotion` constructor (kind 0x33; inlines the base's) | motion_state_factory | matching (inline tail) | `__15ChaseDumbMotion` |
| `_._11ChaseMotion` | destructor | flee_motion | matching (inline tail) | `_._11ChaseMotion` |
| `__11ChaseMotion` | constructor | motion_state_factory, flee_motion | matching (inline tail) | `__11ChaseMotion` |
| `begin__11ChaseMotion` | vfunc3: clears the probe, reads the height | vtable | matching (inline tail) | |
| `setParam__11ChaseMotionG15MotionState_Arg` | vfunc2: stores its argument | vtable | matching (inline tail) | |

The six bodies after the vtable are out-of-class `inline` definitions emitted by `#pragma
implementation` in reverse order; the subclass's constructor inlines the base's because it is
defined after it.

## Reported to the coordinator
- Renames (auto): `_vt.11ChaseMotion -> _vt.11ChaseMotion`, `_._15ChaseDumbMotion -> _._15ChaseDumbMotion`,
  `__15ChaseDumbMotion -> __15ChaseDumbMotion`, `_._11ChaseMotion -> _._11ChaseMotion`,
  `__11ChaseMotion -> __11ChaseMotion`.
