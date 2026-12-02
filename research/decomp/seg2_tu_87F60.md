# src/seg2/tu_87F60 — the session's debug text (Unk_800BFDA4)

## Summary
- Purpose: lines of text drawn with font 0 of "game.fdb" (the platform's font table,
  `Unk_80003278::vfunc14`) through the render device of `D_801272D0`; one per call at x 20,
  16 pixels apart. Instance `D_801258B0`; the session's unk1C.
- Strings: "game.fdb" (literal of an inline helper defined first, so it heads the `.rodata`),
  the two 1.0f literals, then `pad/seg2_800B1AF4`.
- Types: `include/types/unk_800BFDA4.h`.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_800BFB80` | first line at y 20 | matching | |
| `func_800BFB8C` | draw a line, next line | matching | |
| `func_800BFC0C` | draw text at (x, y) | matching | |
| `func_800BFC8C` | delete the font table | matching | |
| `func_800BFCCC` | load "game.fdb" | matching | |
| `_._12Unk_800BFDA4` | destructor | NON_MATCHING tier 1: matches, waits for its name | `_._12Unk_800BFDA4` |
| `__12Unk_800BFDA4` | constructor | matching (asm label) | `__12Unk_800BFDA4` |

## Reported to the coordinator
- Renames: `__12Unk_800BFDA4 -> __12Unk_800BFDA4`, `_._12Unk_800BFDA4 -> _._12Unk_800BFDA4`.
- `Unk_80003278::vfunc14` returns `Unk_800029A8*` (it does `new` + `__12Unk_800029A8`),
  `vfunc27(Unk_800029A8*)` deletes it (also changed in the base `Unk_80000BF8`).
