# src/seg2/tu_D0250 — Unk_800BAC50, an Unk_800B9300 with a start point

## Summary
- Purpose: a subclass of tu_C2F00's `Unk_800B9300` (made by tu_BA380's `func_800F386C`) with a
  start point at 0x14C; `func_80107E70` (called by tu_C2F00's `func_800FBA94`) is its distance
  from there, using the position the effect system's table (`D_80129040`) holds for it.
- Data owned: `.rodata` `_vt.12Unk_800BAC50`, its vtable (compiled).
- Types: `Unk_800BAC50` (`include/types/unk_800BAC50.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80107E70` | distance from the start point | tu_C2F00 | matching (static inline `vec3_dist`) | |
| `_._12Unk_800BAC50` | destructor | vtable | matching (`.set` alias) | `_._12Unk_800BAC50` |
| `__12Unk_800BAC50` | constructor | tu_BA380 | matching (asm label) | `__12Unk_800BAC50` |
| `func_80107F64` | vfunc24: base | vtable | matching | |
| `func_80107F80` | vfunc26: base | vtable | matching | |
| `func_80107F9C` | vfunc57: base, clears the start point | vtable | matching | |
| `func_80107FCC` | start point | | matching | |
| `func_80107FEC` | sets the start point | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BAC50 -> _vt.12Unk_800BAC50`, `_._12Unk_800BAC50 -> _._12Unk_800BAC50`,
  `__12Unk_800BAC50 -> __12Unk_800BAC50`.
