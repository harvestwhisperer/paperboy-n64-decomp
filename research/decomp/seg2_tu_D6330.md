# src/seg2/tu_D6330 — Unk_800BB688, the run-away behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x36) that moves its object straight away from `from` (a
  `GolWorldEntity`, set by vfunc2) at `speed` (set by `func_8010E1A0`), facing away from it; a
  ground probe (0x14) follows the object (its result is not used here).
- Data owned: `.rodata` the literal 0.001, `_vt.12Unk_800BB688` (vtable, compiled). The `.data` word
  `D_80129040` the atlas gave this TU is tu_D9810's (moved there: the effect system's pointer,
  defined in tu_D9810.cpp).
- Types: `Unk_800BB688` (`include/types/unk_800BB688.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8010DF50` | vfunc4: runs away | vtable | matching (static inline `vec3_sub`, `vec3_add`) | |
| `_._12Unk_800BB688` | destructor | | matching (`.set` alias) | `_._12Unk_800BB688` |
| `__12Unk_800BB688` | constructor (kind 0x36) | tu_D5370 | matching (asm label) | `__12Unk_800BB688` |
| `func_8010E17C` | vfunc3: clears the probe | vtable | matching | |
| `func_8010E198` | vfunc2: sets `from` | vtable | matching | |
| `func_8010E1A0` | sets `speed` | tu_D5370? | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB688 -> _vt.12Unk_800BB688`, `_._12Unk_800BB688 -> _._12Unk_800BB688`,
  `__12Unk_800BB688 -> __12Unk_800BB688`.
- `D_80129040`: `tu` column moved from tu_D6330 to tu_D9810 (its writer; defined there now).
