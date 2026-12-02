# src/main/tu_4C630 — unidentified (16 functions, still asm)

## Summary
- Purpose: not studied in this pass. The functions call each other in a chain, `memset`,
  `__builtin_delete` (a destructor) and `func_8003CEE8`; `tu_4D370` calls into it.
- Data owned: `D_80005488` (us only: 1.0f, then junk).
- Versions: `D_80005488` exists only in us.
- Source: paperboy-n64 `src/4C630.c` (a C file there) has C only for the empty
  `func_8004BF54`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8004BA30` .. `func_8004BF3C` | | asm |
| `func_8004BF54` | empty (`extern "C"`, `tu_4C630.h`) | matching |
| `func_8004BF5C` .. `func_8004C158` | | asm |
