# src/seg2/tu_D6F50 — Unk_800BB7F0, a behaviour with two probes

## Summary
- Purpose: an `Unk_800BB200` with two ground probes (tu_B78F0's `Unk_800EFEBC` at 0xC and 0x78)
  whose update does nothing; its constructor keeps the base's kind (0x27). What uses the probes
  is not in this TU (open).
- Data owned: `.rodata` `_vt.12Unk_800BB7F0` (vtable, compiled; junk after it is a `pad/` piece).
- Types: `Unk_800BB7F0` (`include/types/unk_800BB7F0.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800BB7F0` | destructor | | matching (`.set` alias) | `_._12Unk_800BB7F0` |
| `__12Unk_800BB7F0` | constructor | tu_D5370 | matching (asm label) | `__12Unk_800BB7F0` |
| `func_8010EBD8` | vfunc4: nothing | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB7F0 -> _vt.12Unk_800BB7F0`, `_._12Unk_800BB7F0 -> _._12Unk_800BB7F0`,
  `__12Unk_800BB7F0 -> __12Unk_800BB7F0`.
