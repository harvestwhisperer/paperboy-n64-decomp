# src/main/tu_7FE0 — Controller Pak character converters

## Summary
- Purpose: (paperboy-n64 `7FE0.cpp`) converts Controller Pak note text between the Pak's
  character codes and ASCII: `Pak_NoteNameToAscii` Pak → ASCII (NUL ends, a leading NUL is a space,
  unknown codes `*`), `Pak_AsciiToNoteName` ASCII → Pak (upper-cased; unknown characters 0x38).
  Called by the Controller Pak code (`tu_4A000`).
- Strings, data: none.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Pak_NoteNameToAscii` | Pak font → ASCII | `tu_4A000` | matching | |
| `Pak_AsciiToNoteName` | ASCII → Pak font | `tu_4A000` | matching | |

## Open questions
- TU boundary at ROM 0x8260 (pass 3): the next TU (`tu_8260`) starts with the heap setup and
  owns the first `.data`/`.rodata` of the old range; this one has none.

## Reported to the coordinator
- `src/main/tu_7FE0.h` includes `tu_8260.h`/`tu_8660.h` until the 54 files that include it
  include those directly (`__assert`, the heap ids, `GameContext`'s globals moved there).
