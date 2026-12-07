# src/seg2/tu_D03F0 — Unk_800BAE30, a plain Unk_800B9300

## Summary
- Purpose: a subclass of tu_C2F00's `Unk_800B9300` (made by tu_BA380's `func_800F3934`) whose
  three virtuals only call the base (the same shape as tu_D01A0's).
- Data owned: `.rodata` `_vt.12Unk_800BAE30`, its vtable (compiled).
- Types: `Unk_800BAE30` (`include/types/unk_800BAE30.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800BAE30` | destructor | vtable | matching (`.set` alias) | `_._12Unk_800BAE30` |
| `__12Unk_800BAE30` | constructor | tu_BA380 | matching (asm label) | `__12Unk_800BAE30` |
| `func_80108068` | vfunc24: base | vtable | matching | |
| `func_80108084` | vfunc26: base | vtable | matching | |
| `func_801080A0` | vfunc57: base | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BAE30 -> _vt.12Unk_800BAE30`, `_._12Unk_800BAE30 -> _._12Unk_800BAE30`,
  `__12Unk_800BAE30 -> __12Unk_800BAE30`.
