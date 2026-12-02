# src/seg2/tu_DE2B0 — Unk_800BC418, a two-part animated world object

## Summary
- Purpose: an `Unk_800BC580` with an animated track object per part name of its variant (a
  part named like an earlier one is skipped; the comparison never reaches part 0) and each
  part's object database (`<name>.ODB` through `D_801286E0`, tu_BA380) when the file exists.
  vfunc3 answers 1 when the animation has ended, 2 when the entity flag 0x2000000 is set.
- Strings: "ODB".
- Types: `Unk_800BC418`, `Unk_800F3CE8` (`include/types/unk_800BC418.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80115ED0` | vfunc6: loads the parts | matching |
| `func_801160F8` | vfunc11: shows part i, restarts its animation | matching |
| `func_80116168` | vfunc4: draws the animated model | matching |
| `func_801161AC` | vfunc3 | matching |
| `func_8011620C` | vfunc2: releases the parts | matching |
| `_._12Unk_800BC418`, `__12Unk_800BC418` | destructor, constructor | matching |
| `func_8011633C`, `func_80116344` | vfunc12: 0, vfunc10: 1 | matching |
| `func_8011634C` | the shown part's database data | matching |

## Reported to the coordinator
- Renames: `_vt.12Unk_800BC418 -> _vt.12Unk_800BC418`, `_._12Unk_800BC418 -> _._12Unk_800BC418`,
  `__12Unk_800BC418 -> __12Unk_800BC418`. New header `src/seg2/tu_BA380.h`; `D_801286E0` declared in
  `tu_CA860.h`.
