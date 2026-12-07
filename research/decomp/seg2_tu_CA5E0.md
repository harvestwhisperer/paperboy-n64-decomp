# src/seg2/tu_CA5E0 — Unk_800B9720, a script-driven round object

## Summary
- Purpose: the class `Unk_800B9720` (`include/types/unk_800B9720.h`, 0x14C bytes) derives from
  `Unk_800B9300` (tu_C2F00); func_80102200 (vfunc27) draws obj and the unk60 list when flag 1 is set; func_801022FC (vfunc57) sets flag 0x400 then resets. Made by tu_BA380 (`new`, 0x14C).
- Data owned: `.rodata` the vtable `_vt.12Unk_800B9720` (`INCLUDE_RODATA` until its atlas name is given).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800B9720` | destructor | vtable | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800B9720` |
| `func_80102290` | constructor | tu_BA380 | NON_MATCHING tier 1: matches; needs the vtable's atlas name | `__12Unk_800B9720` |
| `func_801022C4` | vfunc24 (release): Unk_800B9300's | vtable | matching | |
| `func_801022E0` | vfunc26 (update): Unk_800B9300's | vtable | matching | |
| vfunc57 (last function) | reset: Unk_800B9300's | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B9720 -> _._12Unk_800B9720`, `_vt.12Unk_800B9720 -> _vt.12Unk_800B9720` (auto); then the constructor and
  destructor build (drop their `NON_MATCHING` guards).
