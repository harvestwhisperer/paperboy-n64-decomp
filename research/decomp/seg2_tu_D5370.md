# src/seg2/tu_D5370 — MotionStateFactory, the behaviour factory

## Summary
- Purpose: one instance (`gMotionStateFactory` while it lives). `create__18MotionStateFactorylP14ScriptedObject(kind, obj)` makes the
  behaviour of a kind (a switch on 0x27..0x44 through `jtbl_800BB500`: 0x28 tu_D85A0,
  0x29 tu_D0A00, 0x2A tu_D6FC0, 0x2B tu_D67B0, 0x2C tu_D07B0, 0x2E tu_D71A0, 0x30 tu_D7A70,
  0x31 tu_D5C90, 0x32/0x33 tu_D0BF0, 0x34 tu_D9020, 0x35 tu_D69F0, 0x36 tu_D6330,
  0x37 tu_D6590, 0x38 tu_D5D00, 0x39 tu_D5660, 0x3A tu_D1840, 0x3B tu_D6680, 0x3C tu_D5D70,
  0x44 tu_D6F50) and calls its vfunc1(kind, obj); `destroy__18MotionStateFactoryP11MotionState` deletes one (through the
  base's non-virtual destructor, after `stop__11MotionState`).
- Data owned: `.rodata` the jump table (compiled; `case 0x27` with the default gives its first
  entry), `.data` `gMotionStateFactory` (defined here; `pad/` pieces after both).
- Types: `MotionStateFactory` (`include/types/motion_state_factory.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `create__18MotionStateFactorylP14ScriptedObject` | makes a behaviour of a kind | tu_C2F00? | matching | |
| `shutdown__18MotionStateFactory` | clears `gMotionStateFactory` | | matching | |
| `_._18MotionStateFactory` | destructor (clears `gMotionStateFactory`) | | matching (`.set` alias) | `_._18MotionStateFactory` |
| `__18MotionStateFactory` | constructor (sets `gMotionStateFactory`) | | matching (asm label) | `__18MotionStateFactory` |
| `destroy__18MotionStateFactoryP11MotionState` | deletes a behaviour | | matching | |
| `init__18MotionStateFactory` | nothing | | matching | |

## Reported to the coordinator
- Renames (auto): `_._18MotionStateFactory -> _._18MotionStateFactory`, `__18MotionStateFactory -> __18MotionStateFactory`.
