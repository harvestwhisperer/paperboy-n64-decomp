# src/main/tu_4B090 — picks two names for the current id from a token file

## Summary
- Purpose: one function, called by seg2's `func_800DA210` with a path: parses a `GolBinParser`
  file whose token 0x27 opens a counted block of (id, string, string) triples, and for the
  triple whose id equals `D_8006AB10->unk158` (`GameSubContext`) stores the strings in
  `D_80127950`'s table (`func_800DA5A4` at +0x88, `func_800DA588` at +0xC4).
- Strings: none. Data: none.
- Types: none new.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004A490` | reads the triples, keeps the current id's names | `func_800DA210` | NON_MATCHING tier 1 | |

## Open questions
- `GameSubContext::unk158` is an id the file is keyed on (a level or route?).
