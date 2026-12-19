# src/seg2/house_object — HouseObject, a script-driven round object

## Summary
- Purpose: the class `HouseObject` (`include/types/house_object.h`, 0x14C bytes) derives from
  `ScriptedObject` (scripted_object); render__11HouseObject (vfunc27) draws obj and the unk60 list when flag 1 is set; reset__11HouseObject (vfunc57) sets flag 0x400 then resets. Made by game_object_manager (`new`, 0x14C).
- Data owned: `.rodata` the vtable `_vt.11HouseObject` (compiled).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._11HouseObject` | destructor | vtable | NON_MATCHING tier 1: matches; needs its atlas name | `_._11HouseObject` |
| `__11HouseObject` | constructor | game_object_manager | NON_MATCHING tier 1: matches; needs the vtable's atlas name | `__11HouseObject` |
| `release__11HouseObject` | vfunc24 (release): ScriptedObject's | vtable | matching | |
| `advance__11HouseObjectl` | vfunc26 (update): ScriptedObject's | vtable | matching | |
| vfunc57 (last function) | reset: ScriptedObject's | vtable | matching | |

## Reported to the coordinator
- Renames: `_._11HouseObject -> _._11HouseObject`, `_vt.11HouseObject -> _vt.11HouseObject` (auto); then the constructor and
  destructor build (drop their `NON_MATCHING` guards).
