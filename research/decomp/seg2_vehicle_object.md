# src/seg2/vehicle_object — VehicleObject, a plain ScriptedObject

## Summary
- Purpose: a subclass of scripted_object's `ScriptedObject` (made by game_object_manager's `makeVehicleObject__17GameObjectManagerP12ObjectRecord`) whose
  three virtuals only call the base. character_object is the same class shape.
- Data owned: `.rodata` `_vt.13VehicleObject`, its vtable (compiled).
- Types: `VehicleObject` (`include/types/vehicle_object.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._13VehicleObject` | destructor | vtable | matching (`.set` alias) | `_._13VehicleObject` |
| `__13VehicleObject` | constructor | game_object_manager | matching (asm label) | `__13VehicleObject` |
| `release__13VehicleObject` | vfunc24: base | vtable | matching | |
| `advance__13VehicleObjectl` | vfunc26: base | vtable | matching | |
| `reset__13VehicleObject` | vfunc57: base | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.13VehicleObject -> _vt.13VehicleObject`, `_._13VehicleObject -> _._13VehicleObject`,
  `__13VehicleObject -> __13VehicleObject`.
