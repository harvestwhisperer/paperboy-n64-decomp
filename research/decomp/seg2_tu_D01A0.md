# src/seg2/tu_D01A0 — Unk_800BAA70, a plain Unk_800B9300

## Summary
- Purpose: a subclass of tu_C2F00's `Unk_800B9300` (made by tu_BA380's `func_800F3998`) whose
  three virtuals only call the base. tu_D03F0 is the same class shape.
- Data owned: `.rodata` `_vt.12Unk_800BAA70`, its vtable (compiled).
- Types: `Unk_800BAA70` (`include/types/unk_800BAA70.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800BAA70` | destructor | vtable | matching (`.set` alias) | `_._12Unk_800BAA70` |
| `__12Unk_800BAA70` | constructor | tu_BA380 | matching (asm label) | `__12Unk_800BAA70` |
| `func_80107E18` | vfunc24: base | vtable | matching | |
| `func_80107E34` | vfunc26: base | vtable | matching | |
| `func_80107E50` | vfunc57: base | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BAA70 -> _vt.12Unk_800BAA70`, `_._12Unk_800BAA70 -> _._12Unk_800BAA70`,
  `__12Unk_800BAA70 -> __12Unk_800BAA70`.
