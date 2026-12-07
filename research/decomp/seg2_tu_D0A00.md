# src/seg2/tu_D0A00 — Unk_800BB290, the follow-the-leader behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x29) whose object copies its leader (`obj->leader`, 0x8C of
  `Unk_800B8BC8`) each update: position, orientation, state byte 0xD4 (through
  `func_800FEFFC` when it changes), 0x144 and its animation speed.
- Data owned: `.rodata` `_vt.12Unk_800BB290` (vtable, compiled; vfunc2 is declared first so it is the
  key function while vfunc4 is parked).
- Types: `Unk_800BB290` (`include/types/unk_800BB290.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80108620` | vfunc4: copies the leader | vtable | NON_MATCHING tier 1: the last copy's pointer chains load in the other order | |
| `_._12Unk_800BB290` | destructor | | matching (`.set` alias) | `_._12Unk_800BB290` |
| `__12Unk_800BB290` | constructor | tu_D5370 | matching (asm label) | `__12Unk_800BB290` |
| `func_801087A0` | vfunc3: velocity 0 along its direction | vtable | matching | |
| `func_80108800` | vfunc2: stores its argument (unused) | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB290 -> _vt.12Unk_800BB290`, `_._12Unk_800BB290 -> _._12Unk_800BB290`,
  `__12Unk_800BB290 -> __12Unk_800BB290`.
