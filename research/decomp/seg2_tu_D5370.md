# src/seg2/tu_D5370 — Unk_8010D22C, the behaviour factory

## Summary
- Purpose: one instance (`D_80129020` while it lives). `func_8010CF90(kind, obj)` makes the
  behaviour of a kind (a switch on 0x27..0x44 through `jtbl_800BB500`: 0x28 tu_D85A0,
  0x29 tu_D0A00, 0x2A tu_D6FC0, 0x2B tu_D67B0, 0x2C tu_D07B0, 0x2E tu_D71A0, 0x30 tu_D7A70,
  0x31 tu_D5C90, 0x32/0x33 tu_D0BF0, 0x34 tu_D9020, 0x35 tu_D69F0, 0x36 tu_D6330,
  0x37 tu_D6590, 0x38 tu_D5D00, 0x39 tu_D5660, 0x3A tu_D1840, 0x3B tu_D6680, 0x3C tu_D5D70,
  0x44 tu_D6F50) and calls its vfunc1(kind, obj); `func_8010D23C` deletes one (through the
  base's non-virtual destructor, after `func_80108398`).
- Data owned: `.rodata` the jump table (compiled; `case 0x27` with the default gives its first
  entry), `.data` `D_80129020` (defined here; `pad/` pieces after both).
- Types: `Unk_8010D22C` (`include/types/unk_8010D22C.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8010CF90` | makes a behaviour of a kind | tu_C2F00? | matching | |
| `func_8010D1F4` | clears `D_80129020` | | matching | |
| `_._12Unk_8010D22C` | destructor (clears `D_80129020`) | | matching (`.set` alias) | `_._12Unk_8010D22C` |
| `__12Unk_8010D22C` | constructor (sets `D_80129020`) | | matching (asm label) | `__12Unk_8010D22C` |
| `func_8010D23C` | deletes a behaviour | | matching | |
| `func_8010D274` | nothing | | matching | |

## Reported to the coordinator
- Renames (auto): `_._12Unk_8010D22C -> _._12Unk_8010D22C`, `__12Unk_8010D22C -> __12Unk_8010D22C`.
