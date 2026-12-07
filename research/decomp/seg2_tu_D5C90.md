# src/seg2/tu_D5C90 — Unk_8010D8D4, the flee behaviour

## Summary
- Purpose: tu_D0BF0's steering behaviour with kind 0x31 (steers away from the target). No
  virtuals of its own: its constructor and destructor store `Unk_800BB328`'s vtable.
- Types: `Unk_8010D8D4` (`include/types/unk_8010D8D4.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_8010D8D4` | destructor | | matching (`.set` alias) | `_._12Unk_8010D8D4` |
| `__12Unk_8010D8D4` | constructor (kind 0x31) | tu_D5370 | matching (asm label) | `__12Unk_8010D8D4` |

## Reported to the coordinator
- Renames (auto): `_._12Unk_8010D8D4 -> _._12Unk_8010D8D4`, `__12Unk_8010D8D4 -> __12Unk_8010D8D4`.
