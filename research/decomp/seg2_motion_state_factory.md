# src/seg2/motion_state_factory — MotionStateFactory, the behaviour factory

## Summary
- Purpose: one instance (`gMotionStateFactory` while it lives). `create__18MotionStateFactorylP14ScriptedObject(kind, obj)` makes the
  behaviour of a kind (a switch on 0x27..0x44 through `jtbl_800BB500`: 0x28 animation_motion,
  0x29 attached_motion, 0x2A stationary_motion, 0x2B rotating_motion, 0x2C aiming_motion, 0x2E strict_path_motion, 0x30 wander_motion,
  0x31 flee_motion, 0x32/0x33 chase_motion, 0x34 homing_motion, 0x35 slide_motion, 0x36 goto_motion,
  0x37 return_home_motion, 0x38 flying_motion, 0x39 falling_motion, 0x3A driving_motion, 0x3B rising_motion, 0x3C forward_motion,
  0x44 smashing_motion) and calls its vfunc1(kind, obj); `destroy__18MotionStateFactoryP11MotionState` deletes one (through the
  base's non-virtual destructor, after `stop__11MotionState`).
- Data owned: `.rodata` the jump table (compiled; `case 0x27` with the default gives its first
  entry), `.data` `gMotionStateFactory` (defined here; `pad/` pieces after both).
- Types: `MotionStateFactory` (`include/types/motion_state_factory.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `create__18MotionStateFactorylP14ScriptedObject` | makes a behaviour of a kind | scripted_object? | matching | |
| `shutdown__18MotionStateFactory` | clears `gMotionStateFactory` | | matching | |
| `_._18MotionStateFactory` | destructor (clears `gMotionStateFactory`) | | matching (`.set` alias) | `_._18MotionStateFactory` |
| `__18MotionStateFactory` | constructor (sets `gMotionStateFactory`) | | matching (asm label) | `__18MotionStateFactory` |
| `destroy__18MotionStateFactoryP11MotionState` | deletes a behaviour | | matching | |
| `init__18MotionStateFactory` | nothing | | matching | |

## Reported to the coordinator
- Renames (auto): `_._18MotionStateFactory -> _._18MotionStateFactory`, `__18MotionStateFactory -> __18MotionStateFactory`.
