# src/seg2/tu_881A0 — the state's scene object (Unk_800BFF2C)

## Summary
- Purpose: the 0xC-byte object func_800BFF50 makes per state (`D_801258C0` its instance):
  starts the game session (`Unk_800B1938`, `vfunc16("paperboy.udb", 1)` in directory
  "GameData"), runs its frame (`vfunc18`), ends it (`vfunc17`, delete).
- Strings: "GameData", "paperboy.udb" (literals; 3 zero bytes after them, `RODATA_JUNK`, then
  `pad/seg2_800B1B1C`).
- Types: `include/types/unk_800BFF2C.h` (fields `sub`, `session`, `child`).

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_800BFDC0` | end: session vfunc17, delete it | matching | |
| `func_800BFE30` | session vfunc18 | matching | |
| `func_800BFE5C` | start: new session, its vfunc16 | matching | |
| `_._12Unk_800BFF2C` | destructor | NON_MATCHING tier 1: matches, waits for its name | `_._12Unk_800BFF2C` |
| `__12Unk_800BFF2C` | constructor | matching (asm label) | `__12Unk_800BFF2C` |

## Reported to the coordinator
- Renames: `__12Unk_800BFF2C -> __12Unk_800BFF2C`, `_._12Unk_800BFF2C -> _._12Unk_800BFF2C` (tu_88330
  then deletes it with `delete`).
