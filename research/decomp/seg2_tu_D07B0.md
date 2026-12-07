# src/seg2/tu_D07B0 — Unk_800BB250, the face-the-target behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x2C) that turns its object toward `target` (a
  `GolWorldEntity`, set by vfunc2) each update, clamping the vertical part of the direction to
  ±0.5 (horizontal part rescaled to 0.75); vfunc3 stops the object where it faces.
- Data owned: `.rodata` four float literals, `_vt.12Unk_800BB250` (vtable, compiled; junk after it is a
  `pad/` piece).
- Types: `Unk_800BB250` (`include/types/unk_800BB250.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801083D0` | vfunc4: faces the target | vtable | matching (static inline `vec3_sub`, `vec2_scale`, `flatten`) | |
| `_._12Unk_800BB250` | destructor | | matching (`.set` alias) | `_._12Unk_800BB250` |
| `__12Unk_800BB250` | constructor | tu_D5370 | matching (asm label) | `__12Unk_800BB250` |
| `func_801085B4` | vfunc3: velocity 0 along its direction | vtable | matching | |
| `func_80108614` | vfunc2: sets the target | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB250 -> _vt.12Unk_800BB250`, `_._12Unk_800BB250 -> _._12Unk_800BB250`,
  `__12Unk_800BB250 -> __12Unk_800BB250`.
