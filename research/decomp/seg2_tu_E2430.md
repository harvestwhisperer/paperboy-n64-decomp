# src/seg2/tu_E2430 — Unk_800BC880, the palette-cycling effect (Master.EDB type 0x60000)

## Summary
- Purpose: every `period` (1000 / record rate) time units while `enabled`, moves palette
  entries first+1..last of one of the owner's textures down one place and the first to the end
  (`func_8011A050`: `GolPaletteBase::vfunc1`/`vfunc2` through a 256-colour buffer). The
  texture comes from the owner's texture table (`Unk_800023D0::vfunc11`, its first word).
- Data owned: `.rodata` vtable `_vt.12Unk_800BC880`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011A050` | cycle the palette once | slot 3 | matching |  |
| `func_8011A184`..`func_8011A1F4` | slots 12, 11, 10, 9, 4 | vtable | matching |  |
| `func_8011A214` | slot 3: timer | vtable | matching |  |
| `func_8011A2C0`, `func_8011A2DC` | slot 2; slot 6 (reads the record) | vtable | matching |  |
| destructor, constructor |  | factory | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_800BC880`, `__12Unk_800BC880` |
| `func_8011A3E4`, `func_8011A3EC` | slots 8/7: disable/enable | vtable | matching |  |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
