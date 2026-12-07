# src/seg2/tu_93B60 — DirectoryStack, the working directory

## Summary
- Purpose: `DirectoryStack`, a 0x100-byte path (its one instance is `gDirectoryStack`, set by the
  constructor and cleared by the destructor). Push (`push__14DirectoryStackPCc`: append `\name`), pop
  (`pop__14DirectoryStack`: cut at the last `\`), set, clear; every change goes to
  `GolStream::setCurrentDir` (inlined in push/pop, called through `apply__14DirectoryStack` otherwise).
  Used around every database load in seg2 (tu_86D20, tu_88A80, tu_90C10, tu_98090, tu_A2470,
  tu_A2C70, tu_BA380, tu_BCFA0, tu_DBE20, tu_E1810) and by `GameSubContext::createHelpers__14GameSubContext`.
- Strings: `"\\"` (the separator).
- Data owned: `.rodata` `D_800B47E0` (`"\\"`, scope `literal`; the rest of its word is junk,
  `RODATA_JUNK` per version; then `pad/seg2_800B47E4`); `.data` `gDirectoryStack` (then
  `pad/seg2_801272F4`).
- Types: `DirectoryStack` in `include/types/game.h` (methods; the free-function declarations of
  `tu_93B60.h` are gone, tu_8EB0's two calls follow).
- Versions: only the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `pop__14DirectoryStack` | pop: drop the last `\name`, set the current dir | 12 seg2 loaders | matching | |
| `push__14DirectoryStackPCc` | push: append `\name`, set the current dir | same | matching | |
| `apply__14DirectoryStack` | set the current dir to the path | here, tu_86D20 | matching | |
| `clear__14DirectoryStack` | clear the path (and the current dir) | tu_86D20, tu_8EB0 | matching | |
| `set__14DirectoryStackPCc` | set the path to a string | tu_86D20, tu_8EB0 | matching | |
| `_._14DirectoryStack` | destructor | tu_86D20, tu_8EB0 | matching | |
| `__14DirectoryStack` | constructor | tu_86D20, tu_8EB0 | matching | |

## Proposed names
- `DirectoryStack` (tentative): a directory stack; `push__14DirectoryStackPCc` push, `pop__14DirectoryStack` pop.
