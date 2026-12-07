# src/seg2/strict_path_motion — StrictPathMotion, the follow-path behaviour

## Summary
- Purpose: an `MotionState` (kind 0x2E) that moves its object along a path (path's
  `Path`, the object's `paths[pathIndex]`) at key 0x32's speed, forward or back
  (`vfunc5` reverses); at the end a closed path wraps and an open one turns round, sending key
  0x3D; the object faces 5 units ahead (blended at 7.5 per second) and gets keys 0x3F + the flag
  of the points it passes (the forward loop reads the current segment's flag each time: game
  bug). `jumpToNode__16StrictPathMotionUl` jumps to a point; `setPath__16StrictPathMotionP4Path` sets the path.
- Data owned: `.rodata` the function-static `{0, 0, 1}` (`sStrictPathMotionUp`, a stub while vfunc4 is
  parked), vfunc4's literals, `_vt.16StrictPathMotion` (vtable, compiled).
- Types: `StrictPathMotion` (`include/types/strict_path_motion.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__16StrictPathMotionl` | vfunc4: moves along the path | vtable | NON_MATCHING tier 3 (0x698 vs 0x6DC) | |
| `jumpToNode__16StrictPathMotionUl` | jumps to a point | | matching | |
| `reverse__16StrictPathMotion` | vfunc5: reverses | vtable | matching | |
| `_._16StrictPathMotion` | destructor | | matching (`.set` alias) | `_._16StrictPathMotion` |
| `__16StrictPathMotion` | constructor (kind 0x2E) | motion_state_factory | matching (static inline `vec3_clear`) | `__16StrictPathMotion` |
| `reset__16StrictPathMotion` | vfunc6: back to the start | vtable | matching | |
| `begin__16StrictPathMotion` | vfunc3: takes the object's path and speed | vtable | matching | |
| `setPath__16StrictPathMotionP4Path` | sets the path | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.16StrictPathMotion -> _vt.16StrictPathMotion`, `_._16StrictPathMotion -> _._16StrictPathMotion`,
  `__16StrictPathMotion -> __16StrictPathMotion`.
- Borrowed headers: `GameObject::paths` (0x74) and `getPath__10GameObjectl`; `ScriptedObject::pathIndex`
  (0x10D); `GameObject_Sub::unk8C`.
