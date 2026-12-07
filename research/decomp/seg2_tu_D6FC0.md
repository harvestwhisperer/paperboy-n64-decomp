# src/seg2/tu_D6FC0 — Unk_800BB840, the stop behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x2A) that stops its object every update; on start it also
  stands it upright, keeping its heading, when bit 16 of its flags is set (read as the high
  halfword of `Unk_800B8BC8::flags`: the ROM's `lhu 0x94; andi 1`).
- Data owned: `.rodata` the function-static `{0, 0, 1}` (`D_800BB830`), `_vt.12Unk_800BB840` (vtable,
  compiled; junk after it is a `pad/` piece).
- Types: `Unk_800BB840` (`include/types/unk_800BB840.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8010EBE0` | vfunc3: stops, stands upright | vtable | matching | |
| `_._12Unk_800BB840` | destructor | | matching (`.set` alias) | `_._12Unk_800BB840` |
| `__12Unk_800BB840` | constructor (kind 0x2A) | tu_D5370 | matching (asm label) | `__12Unk_800BB840` |
| `func_8010ED6C` | vfunc4: stops | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB840 -> _vt.12Unk_800BB840`, `_._12Unk_800BB840 -> _._12Unk_800BB840`,
  `__12Unk_800BB840 -> __12Unk_800BB840`.
- Borrowed `Unk_800B8BC8` (R1): `flags` at 0x94 shares a union with `u16 flagsHi`.
