# src/main/tu_8DA0 — closes the app's archives and returns to GAMEDATA

## Summary
- Purpose: one free function, called by `tu_88330` (seg2 game start) with an unused argument:
  closes every archive of the app (`D_8006AB04->unk48`, an `Unk_80000B78`), then
  `GolStream::setCurrentDir("GAMEDATA")`. Both are inlined: `GolApp::func_8000C6C0`'s loop
  and `setCurrentDir` (whose NULL test stays, the inlining being at RTL level).
- Strings: `"GAMEDATA"` (`D_80000670`, still asm while the function is a draft).
- Data owned: none.
- Types: none.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800081A0` | closes the archives, `setCurrentDir("GAMEDATA")` | `func_800BFF50` | NON_MATCHING tier 2 | |

## Open questions
- The inlined loop keeps its test at the top (`j` back, induction variables reduced). A `for`
  or `while` in an inline helper rotates; a `goto` loop keeps the shape but loses the strength
  reduction. `GolApp::func_8000C6C0` can't be declared `inline` while it has an asm label.
