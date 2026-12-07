# src/seg2/tu_CA700 — Unk_800B9900, a script-driven round object

## Summary
- Purpose: the class `Unk_800B9900` (`include/types/unk_800B9900.h`, 0x14C bytes) derives from
  `ScriptedObject` (scripted_object); no behaviour of its own (its overrides call ScriptedObject's). Made by game_object_manager (`new`, 0x14C).
- Data owned: `.rodata` the vtable `_vt.12Unk_800B9900` (`INCLUDE_RODATA` until its atlas name is given).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800B9900` | destructor | vtable | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800B9900` |
| `__12Unk_800B9900` | constructor | game_object_manager | NON_MATCHING tier 1: matches; needs the vtable's atlas name | `__12Unk_800B9900` |
| `release__12Unk_800B9900` | vfunc24 (release): ScriptedObject's | vtable | matching | |
| `advance__12Unk_800B9900l` | vfunc26 (update): ScriptedObject's | vtable | matching | |
| vfunc57 (last function) | reset: ScriptedObject's | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B9900 -> _._12Unk_800B9900`, `_vt.12Unk_800B9900 -> _vt.12Unk_800B9900` (auto); then the constructor and
  destructor build (drop their `NON_MATCHING` guards).
