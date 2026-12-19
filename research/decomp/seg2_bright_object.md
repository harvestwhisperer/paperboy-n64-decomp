# src/seg2/bright_object — BrightObject, a script-driven round object

## Summary
- Purpose: the class `BrightObject` (`include/types/bright_object.h`, 0x14C bytes) derives from
  `ScriptedObject` (scripted_object); no behaviour of its own (its overrides call ScriptedObject's). Made by game_object_manager (`new`, 0x14C).
- Data owned: `.rodata` the vtable `_vt.12BrightObject` (`INCLUDE_RODATA` until its atlas name is given).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12BrightObject` | destructor | vtable | NON_MATCHING tier 1: matches; needs its atlas name | `_._12BrightObject` |
| `__12BrightObject` | constructor | game_object_manager | NON_MATCHING tier 1: matches; needs the vtable's atlas name | `__12BrightObject` |
| `release__12BrightObject` | vfunc24 (release): ScriptedObject's | vtable | matching | |
| `advance__12BrightObjectl` | vfunc26 (update): ScriptedObject's | vtable | matching | |
| vfunc57 (last function) | reset: ScriptedObject's | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12BrightObject -> _._12BrightObject`, `_vt.12BrightObject -> _vt.12BrightObject` (auto); then the constructor and
  destructor build (drop their `NON_MATCHING` guards).
