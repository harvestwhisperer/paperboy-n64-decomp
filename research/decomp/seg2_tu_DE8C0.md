# src/seg2/tu_DE8C0 — Unk_800BC4E0

## Summary
- Purpose: an `Unk_800BC418` whose vfunc12 answers 1; its other overrides call the base.
- Data owned: `.rodata` the vtable (compiled); junk after it (`pad/seg2_800BC548`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_801164E0`, `func_801164FC` | vfunc2, vfunc6: the base's | matching |
| `_._12Unk_800BC4E0`, `__12Unk_800BC4E0` | destructor, constructor | matching |
| `func_80116570` | vfunc12: 1 | matching |

## Reported to the coordinator
- Renames: `_vt.12Unk_800BC4E0 -> _vt.12Unk_800BC4E0`, `_._12Unk_800BC4E0 -> _._12Unk_800BC4E0`,
  `__12Unk_800BC4E0 -> __12Unk_800BC4E0`.
