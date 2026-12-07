# src/seg2/tu_CA7B0 — Unk_800B9AE0, a script-driven round object

## Summary
- Purpose: the class `Unk_800B9AE0` (`include/types/unk_800B9AE0.h`, 0x14C bytes) derives from
  `Unk_800B9300` (tu_C2F00); no behaviour of its own (its overrides call Unk_800B9300's). Made by tu_BA380 (`new`, 0x14C).
- Data owned: `.rodata` the vtable `_vt.12Unk_800B9AE0` (`INCLUDE_RODATA` until its atlas name is given).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800B9AE0` | destructor | vtable | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800B9AE0` |
| `func_801023F4` | constructor | tu_BA380 | NON_MATCHING tier 1: matches; needs the vtable's atlas name | `__12Unk_800B9AE0` |
| `func_80102428` | vfunc24 (release): Unk_800B9300's | vtable | matching | |
| `func_80102444` | vfunc26 (update): Unk_800B9300's | vtable | matching | |
| vfunc57 (last function) | reset: Unk_800B9300's | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B9AE0 -> _._12Unk_800B9AE0`, `_vt.12Unk_800B9AE0 -> _vt.12Unk_800B9AE0` (auto); then the constructor and
  destructor build (drop their `NON_MATCHING` guards).
