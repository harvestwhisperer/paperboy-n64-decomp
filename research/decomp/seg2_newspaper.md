# src/seg2/newspaper — Newspaper, an ScriptedObject with a start point

## Summary
- Purpose: a subclass of scripted_object's `ScriptedObject` (made by game_object_manager's `makeNewspaper__17GameObjectManagerP12ObjectRecord`) with a
  start point at 0x14C; `getThrowDistance__9Newspaper` (called by scripted_object's `interpret__14ScriptedObjectPUc`) is its distance
  from there, using the position the effect system's table (`gCollisionManager`) holds for it.
- Data owned: `.rodata` `_vt.9Newspaper`, its vtable (compiled).
- Types: `Newspaper` (`include/types/newspaper.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `getThrowDistance__9Newspaper` | distance from the start point | scripted_object | matching (static inline `vec3_dist`) | |
| `_._9Newspaper` | destructor | vtable | matching (`.set` alias) | `_._9Newspaper` |
| `__9Newspaper` | constructor | game_object_manager | matching (asm label) | `__9Newspaper` |
| `release__9Newspaper` | vfunc24: base | vtable | matching | |
| `advance__9Newspaperl` | vfunc26: base | vtable | matching | |
| `reset__9Newspaper` | vfunc57: base, clears the start point | vtable | matching | |
| `getThrowPos__9NewspaperP5Vec3f` | start point | | matching | |
| `setThrowPos__9NewspaperP5Vec3f` | sets the start point | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.9Newspaper -> _vt.9Newspaper`, `_._9Newspaper -> _._9Newspaper`,
  `__9Newspaper -> __9Newspaper`.
