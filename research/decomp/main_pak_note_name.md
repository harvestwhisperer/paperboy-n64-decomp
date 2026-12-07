# src/main/pak_note_name — Controller Pak character converters

## Summary
- Purpose: (paperboy-n64 `7FE0.cpp`) converts Controller Pak note text between the Pak's
  character codes and ASCII: `Pak_NoteNameToAscii` Pak → ASCII (NUL ends, a leading NUL is a space,
  unknown codes `*`), `Pak_AsciiToNoteName` ASCII → Pak (upper-cased; unknown characters 0x38).
  Called by the Controller Pak code (`pak_file_system`).
- Strings, data: none.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Pak_NoteNameToAscii` | Pak font → ASCII | `pak_file_system` | matching | |
| `Pak_AsciiToNoteName` | ASCII → Pak font | `pak_file_system` | matching | |

## Open questions
- TU boundary at ROM 0x8260 (pass 3): the next TU (`game_main`) starts with the heap setup and
  owns the first `.data`/`.rodata` of the old range; this one has none.

## Reported to the coordinator
- `src/main/pak_note_name.h` includes `game_main.h`/`game_context.h` until the 54 files that include it
  include those directly (`__assert`, the heap ids, `GameContext`'s globals moved there).
