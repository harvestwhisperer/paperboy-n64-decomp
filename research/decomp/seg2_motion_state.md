# src/seg2/motion_state — MotionState, the behaviour base

## Summary
- Purpose: the base class of the behaviours motion_state_factory's factory makes and deletes (aiming_motion ..
  homing_motion): a kind (`kind`, 0x27 here; each subclass's constructor sets its own), the object it
  drives (`obj`, an `ScriptedObject`), then the vtable. vfunc1 sets both; vfunc2 takes a parameter
  (a target, a leader...), vfunc3 starts, vfunc4 updates; all do nothing here. The destructor is
  not virtual: the factory (`destroy__18MotionStateFactoryP11MotionState`) deletes through this class.
- Data owned: `.rodata` `_vt.11MotionState` (vtable, compiled; the junk after it is `pad/seg2_800BB238`).
- Types: `MotionState` (`include/types/motion_state.h`).
- Versions: identical.
- Built `-O3`, whole: every function is in the tail, in reverse source order.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._11MotionState` | destructor | subclasses, motion_state_factory | matching (`.set` alias) | `_._11MotionState` |
| `__11MotionState` | constructor | subclasses | matching (asm label) | `__11MotionState` |
| `update__11MotionStatel` | vfunc4 (update): nothing | vtables | matching | |
| `begin__11MotionState` | vfunc3 (start): nothing | vtables | matching | |
| `setParam__11MotionStateG15MotionState_Arg` | vfunc2(arg): nothing | vtables | matching | |
| `stop__11MotionState` | nothing | motion_state_factory (before deleting) | matching | |
| `init__11MotionStatelP14ScriptedObject` | vfunc1: sets kind and object | vtables | matching | |
| `getKind__11MotionState` | kind | | matching | |
| `reset__11MotionState` | vfunc6: nothing | vtables | matching | |
| `reverse__11MotionState` | vfunc5: nothing | vtables | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.11MotionState -> _vt.11MotionState`, `_._11MotionState -> _._11MotionState`,
  `__11MotionState -> __11MotionState`.
