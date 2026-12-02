# src/seg2/tu_93B60 — Unk_800CB930, the working directory

## Summary
- Purpose: `Unk_800CB930`, a 0x100-byte path (its one instance is `D_801272F0`, set by the
  constructor and cleared by the destructor). Push (`func_800CB804`: append `\name`), pop
  (`func_800CB780`: cut at the last `\`), set, clear; every change goes to
  `GolStream::setCurrentDir` (inlined in push/pop, called through `func_800CB874` otherwise).
  Used around every database load in seg2 (tu_86D20, tu_88A80, tu_90C10, tu_98090, tu_A2470,
  tu_A2C70, tu_BA380, tu_BCFA0, tu_DBE20, tu_E1810) and by `GameSubContext::func_800090BC`.
- Strings: `"\\"` (the separator).
- Data owned: `.rodata` `D_800B47E0` (`"\\"`, scope `literal`; the rest of its word is junk,
  `RODATA_JUNK` per version; then `pad/seg2_800B47E4`); `.data` `D_801272F0` (then
  `pad/seg2_801272F4`).
- Types: `Unk_800CB930` in `include/types/game.h` (methods; the free-function declarations of
  `tu_93B60.h` are gone, tu_8EB0's two calls follow).
- Versions: only the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800CB780` | pop: drop the last `\name`, set the current dir | 12 seg2 loaders | matching | |
| `func_800CB804` | push: append `\name`, set the current dir | same | matching | |
| `func_800CB874` | set the current dir to the path | here, tu_86D20 | matching | |
| `func_800CB8BC` | clear the path (and the current dir) | tu_86D20, tu_8EB0 | matching | |
| `func_800CB8D8` | set the path to a string | tu_86D20, tu_8EB0 | matching | |
| `_._12Unk_800CB930` | destructor | tu_86D20, tu_8EB0 | matching | |
| `__12Unk_800CB930` | constructor | tu_86D20, tu_8EB0 | matching | |

## Proposed names
- `Unk_800CB930` (tentative): a directory stack; `func_800CB804` push, `func_800CB780` pop.
