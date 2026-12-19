# src/main/headline_page — picks two names for the current id from a token file

## Summary
- Purpose: one function, called by seg2's `loadPage__10HeadlineDb` with a path: parses a `GolBinParser`
  file whose token 0x27 opens a counted block of (id, string, string) triples, and for the
  triple whose id equals `gGameSubContext->unk158` (`GameSubContext`) stores the strings in
  `gHeadlineDb`'s table (`setTitle__10HeadlineDbPCc` at +0x88, `setPageName__10HeadlineDbPCc` at +0xC4).
- Strings: none. Data: none.
- Types: none new.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Headline_LoadPage` | reads the triples, keeps the current id's names | `loadPage__10HeadlineDb` | matching (same code at `-O2` and `-O3`) | |

## Open questions
- `GameSubContext::unk158` is an id the file is keyed on (a level or route?).
