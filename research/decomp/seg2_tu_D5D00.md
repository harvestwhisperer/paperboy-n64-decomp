# src/seg2/tu_D5D00 — Unk_800BB5E0, the idle behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x38) whose update does nothing.
- Data owned: `.rodata` `D_800BB5E0` (vtable, compiled; junk after it is `pad/seg2_800BB618`).
- Types: `Unk_800BB5E0` (`include/types/unk_800BB5E0.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8010D920` | destructor | | matching (`.set` alias) | `_._12Unk_800BB5E0` |
| `func_8010D944` | constructor (kind 0x38) | tu_D5370 | matching (asm label) | `__12Unk_800BB5E0` |
| `func_8010D984` | vfunc4: nothing | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `D_800BB5E0 -> _vt.12Unk_800BB5E0`, `func_8010D920 -> _._12Unk_800BB5E0`,
  `func_8010D944 -> __12Unk_800BB5E0`.
