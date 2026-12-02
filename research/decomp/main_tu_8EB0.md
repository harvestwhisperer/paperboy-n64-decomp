# src/main/tu_8EB0 — GameSubContext, the game's progress state (paperboy-n64's name)

## Summary
- Purpose: the game state held in `GameContext` (one instance, `D_8006AB10`): current/next
  state (`unk0`/`unk4`, `func_80008C58` advances), 0x1C route/level entries (`unk98`,
  `Unk_800CAFA0`, 0x144 bytes each, bit flags at 0x13C, a rating at 0x140), which levels are
  open (`unk24[]`, recomputed by `func_80008938` from the level table `D_80127330`), the score
  total (`func_8000872C`), lives/health (`unkFE`/`unkFF`, shown with `IHLT` via
  `func_800DBE1C`), the title-sequence name (`unk1B0`: `TITLES`, `GAMEEND` after the last
  level), and the helper objects it creates (`unk9C`..`unkAC`). `func_800085B8` reads up to 12
  bytes from `\GameData\nothing.txt` into `unk140` (slashes become dashes).
- Strings: `TITLES`, `NULL`, `PLAYER`, `\GameData\nothing.txt`, `GAMEEND` (literals);
  `GAMEDATA` and `IHLT` stay `INCLUDE_RODATA` (named from C as `D_80000750`, `D_8000075C`:
  `GAMEDATA` is emitted before `IHLT` though its user `func_800090BC` comes last).
- Data owned: `.rodata` the strings, the compiler's local copy of `_vt.12Unk_80000AE0`
  (`D_80000770`, static), junk after (`pad/main_800007F8`).
- Types: `GameSubContext`, `GameSubContext_Sub` (three words cleared by an inline `clear()`;
  0x18C and 0x1A4), the objects it creates (`Unk_800CAFA0`, `Unk_800CE964`, `Unk_800E84B4`,
  `Unk_800E69AC`, `Unk_800CB930`, `Unk_800DA834`, `Unk_800E3F40`) and the globals it reads
  (`Unk_801274A0`, `Unk_80127330`(+`_Entry`), `Unk_80128620`, `Unk_80128FD8`(+`_Base`),
  `Unk_800CB950`) in `include/types/game.h` (new, from paperboy-n64's `8EB0.cpp`).
- Versions: identical.

## Functions (ROM order)
All 30 match: `__14GameSubContext` (was a draft in paperboy-n64; matches with the
`GameSubContext_Sub::clear()` inline), `func_8000843C`…`func_800090BC`, `_._14GameSubContext`,
and `func_800091EC` (local copy of `Unk_80000AE0`'s destructor). `func_80008BCC` passes
`GAMEEND` through a local pointer: with the literal as argument the compiler expands `strcpy`
inline (the constructor's `strcpy`s are expanded in the ROM, this one is a call).

## Open questions
- `"GAMEDATA"` precedes `"IHLT"`/`"GAMEEND"` in `.rodata`: an inline body using it was parsed
  before `func_8000884C`; kept as asm data meanwhile.
- The `extern "C"` helpers on the seg2 objects (`func_800E8438(Unk_800E84B4*)`, ...) are
  likely their methods.
