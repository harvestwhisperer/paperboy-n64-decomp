# src/seg2/tu_DDF60 — Unk_800BC3F0, the world-object factory

## Summary
- Purpose: `D_801294E0`, a `GolNameTable` that makes the world objects (`Unk_800BC640`,
  `Unk_800BC4E0`, `Unk_800BC330`, `Unk_800BC418`, `Unk_800BC480`) and loads each from its
  description (vfunc6 with its binary flag), and deletes them.
- Data: `D_801294E0` (`.data`, defined here: `NULL`), the instance; 0x8C zero bytes follow it
  (`pad/seg2_801294E4`: no references, owner unknown).
- Types: `Unk_800BC3F0` (`include/types/unk_800BC3F0.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80115B80` | deletes an object | matching |
| `_._12Unk_800BC3F0`, `__12Unk_800BC3F0` | destructor, constructor | matching (aliases) |
| `func_80115C20`..`func_80115E00` | make one kind each | matching |
| `func_80115E78`, `func_80115E84` | clear / take device, factory, binary flag | matching |
| `func_80115EC0` | the instance | matching |

## Reported to the coordinator
- Renames: `_vt.12Unk_800BC3F0 -> _vt.12Unk_800BC3F0`, `_._12Unk_800BC3F0 -> _._12Unk_800BC3F0`,
  `__12Unk_800BC3F0 -> __12Unk_800BC3F0`. `D_801294E0`'s owner is probably tu_DDF60.
