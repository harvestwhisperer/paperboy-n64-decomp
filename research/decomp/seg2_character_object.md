# src/seg2/character_object — CharacterObject, a plain ScriptedObject

## Summary
- Purpose: a subclass of scripted_object's `ScriptedObject` (made by game_object_manager's `makeCharacterObject__17GameObjectManagerP12ObjectRecord`) whose
  three virtuals only call the base (the same shape as vehicle_object's).
- Data owned: `.rodata` `_vt.15CharacterObject`, its vtable (compiled).
- Types: `CharacterObject` (`include/types/character_object.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._15CharacterObject` | destructor | vtable | matching (`.set` alias) | `_._15CharacterObject` |
| `__15CharacterObject` | constructor | game_object_manager | matching (asm label) | `__15CharacterObject` |
| `release__15CharacterObject` | vfunc24: base | vtable | matching | |
| `advance__15CharacterObjectl` | vfunc26: base | vtable | matching | |
| `reset__15CharacterObject` | vfunc57: base | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.15CharacterObject -> _vt.15CharacterObject`, `_._15CharacterObject -> _._15CharacterObject`,
  `__15CharacterObject -> __15CharacterObject`.
