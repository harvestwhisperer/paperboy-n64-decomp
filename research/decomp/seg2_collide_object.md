# src/seg2/collide_object — CollideObject, an ScriptedObject carrying a world object

## Summary
- Purpose: a subclass of scripted_object's `ScriptedObject` (made by game_object_manager's `makeCollideObject__17GameObjectManagerP12ObjectRecord`, which
  sets `carried` with `setCollider__13CollideObjectP11WorldObject`): the carried world object moves and turns with it
  (vfunc31/32 forward to its entity) and goes back to the factory (`gWorldObjectFactory`) on release
  (vfunc24), renamed "COLLIDE" meanwhile when `unk70->unk90` is set.
- Strings: "COLLIDE" (`D_800BB010`, a literal now).
- Data owned: `.rodata` "COLLIDE", `_vt.13CollideObject` (vtable, compiled); the junk after the vtable is
  the new piece `pad/seg2_800BB1F8` (`tools/obj_fit.py`).
- Types: `CollideObject` (`include/types/collide_object.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `turnTo__13CollideObjectP5Vec3fT1` | vfunc31: turns the carried object too | vtable | matching | |
| `moveTo__13CollideObjectP5Vec3fl` | vfunc32: moves the carried object too | vtable | matching | |
| `setCollider__13CollideObjectP11WorldObject` | sets `carried` | game_object_manager | matching | |
| `_._13CollideObject` | destructor | vtable | matching (`.set` alias) | `_._13CollideObject` |
| `__13CollideObject` | constructor | game_object_manager | matching (asm label) | `__13CollideObject` |
| `release__13CollideObject` | vfunc24: hands `carried` back | vtable | matching | |
| `advance__13CollideObjectl` | vfunc26: base, then the world object's update | vtable | matching | |
| `reset__13CollideObject` | vfunc57: base, flags 0x100 | vtable | matching | |
| `getCollider__13CollideObject` | `carried` | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.13CollideObject -> _vt.13CollideObject`, `_._13CollideObject -> _._13CollideObject`,
  `__13CollideObject -> __13CollideObject`.
