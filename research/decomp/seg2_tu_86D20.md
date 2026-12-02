# src/seg2/tu_86D20 — the game session (Unk_800B1938, part 2)

## Summary
- Purpose: `Unk_800B1938` (paperboy-n64 `GameData`), derived from main's `Unk_80000680`: the
  session Unk_800BFF2C makes per state. `vfunc16` (func_800BE9EC) creates ~25 subsystems
  (fields 0x10..0x70: directory stack, sound front end, `Unk_800B46D8` 0x2378, debug text, the
  `.OCB` object definitions `CHARDEFS.OCB`/`UIDEFS.OCB`/..., `LEVELS\GROUND.PGB`, the level
  table `LEVELS\EASY|MEDIUM|HARD.UDB` by difficulty, demos `demos\`, tracks
  `GAMEDATA\TRACKS\`); `vfunc17` (func_800BF568) destroys them. Instance `D_80125894`.
- Strings: the vtable comes first in `.rodata`, then "NULL" (inside the vtable stub), "GAMEDATA",
  "LEVELS\", "EMPTY", "IGUIDEFS", "LEVELMAP", "PAPER", "CINEMA", "MEMCARD", "UIDEFS", ".OCB",
  "CHARDEFS.OCB", "UI", the `.UDB` names, "demos\", "TRACK", "GAMEDATA\TRACKS\", "TRACKS",
  1023.0f, jtbl_800B1AC0.
- Types: `include/types/unk_800B1938.h` (fields named where the code shows them).

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_800BE940` | controller 0 holds 0x3000000F or 0x3000000C | NON_MATCHING tier 2: last test becomes sltu | |
| `func_800BE9EC` | `vfunc16`: create the subsystems | asm (~25 foreign classes) | |
| `func_800BF568` | `vfunc17`: destroy them | asm (same) | |
| `func_800BFA74`..`func_800BFA8C` | four empty methods | matching | |
| `_._12Unk_800B1938` | destructor | NON_MATCHING tier 1: matches, waits for its name | `_._12Unk_800B1938` |
| `__12Unk_800B1938` | constructor | NON_MATCHING tier 1: matches, waits for the vtable's name | `__12Unk_800B1938` |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B1938 -> _vt.12Unk_800B1938`, `__12Unk_800B1938 -> __12Unk_800B1938`,
  `_._12Unk_800B1938 -> _._12Unk_800B1938`.
- `Unk_80000680::vfunc16(const char*, s32)` (the session is called with ("paperboy.udb", 1)).
- `func_800081A0` (tu_8DA0, M1) is passed `D_80125894` (an `Unk_800B1938*`); tu_88330 casts it.
