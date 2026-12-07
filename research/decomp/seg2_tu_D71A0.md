# src/seg2/tu_D71A0 — Unk_800BB8A0, the follow-path behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x2E) that moves its object along a path (tu_D9920's
  `Unk_80113180`, the object's `paths[pathIndex]`) at key 0x32's speed, forward or back
  (`vfunc5` reverses); at the end a closed path wraps and an open one turns round, sending key
  0x3D; the object faces 5 units ahead (blended at 7.5 per second) and gets keys 0x3F + the flag
  of the points it passes (the forward loop reads the current segment's flag each time: game
  bug). `func_8010F49C` jumps to a point; `func_8010F680` sets the path.
- Data owned: `.rodata` the function-static `{0, 0, 1}` (`D_800BB880`, a stub while vfunc4 is
  parked), vfunc4's literals, `_vt.12Unk_800BB8A0` (vtable, compiled).
- Types: `Unk_800BB8A0` (`include/types/unk_800BB8A0.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8010EDC0` | vfunc4: moves along the path | vtable | NON_MATCHING tier 3 (0x698 vs 0x6DC) | |
| `func_8010F49C` | jumps to a point | | matching | |
| `func_8010F4FC` | vfunc5: reverses | vtable | matching | |
| `_._12Unk_800BB8A0` | destructor | | matching (`.set` alias) | `_._12Unk_800BB8A0` |
| `__12Unk_800BB8A0` | constructor (kind 0x2E) | tu_D5370 | matching (static inline `vec3_clear`) | `__12Unk_800BB8A0` |
| `func_8010F5A0` | vfunc6: back to the start | vtable | matching | |
| `func_8010F5B8` | vfunc3: takes the object's path and speed | vtable | matching | |
| `func_8010F680` | sets the path | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB8A0 -> _vt.12Unk_800BB8A0`, `_._12Unk_800BB8A0 -> _._12Unk_800BB8A0`,
  `__12Unk_800BB8A0 -> __12Unk_800BB8A0`.
- Borrowed headers: `Unk_800B8BC8::paths` (0x74) and `func_800F9568`; `Unk_800B9300::pathIndex`
  (0x10D); `Unk_800B8BC8_Sub::unk8C`.
