# src/seg2/tu_D6590 — Unk_800BB6C0, the go-home behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x37) that on start puts its object back at its home
  position and orientation (`Unk_800B8BC8` 0xA4/0xB0/0xBC), at rest; its update does nothing.
- Data owned: `.rodata` `_vt.12Unk_800BB6C0` (vtable, compiled; junk after it is a `pad/` piece).
- Types: `Unk_800BB6C0` (`include/types/unk_800BB6C0.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800BB6C0` | destructor | | matching (`.set` alias) | `_._12Unk_800BB6C0` |
| `__12Unk_800BB6C0` | constructor (kind 0x37) | tu_D5370 | matching (asm label) | `__12Unk_800BB6C0` |
| `func_8010E214` | vfunc4: nothing | vtable | matching | |
| `func_8010E21C` | vfunc3: back home, at rest | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB6C0 -> _vt.12Unk_800BB6C0`, `_._12Unk_800BB6C0 -> _._12Unk_800BB6C0`,
  `__12Unk_800BB6C0 -> __12Unk_800BB6C0`.
- Borrowed `Unk_800B8BC8` (R1): fields 0xA4 `homePos`, 0xB0 `homeDir`, 0xBC `homeUp` (Vec3f).
