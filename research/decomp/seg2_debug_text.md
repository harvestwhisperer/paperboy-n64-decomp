# src/seg2/debug_text — the session's debug text (DebugText)

## Summary
- Purpose: lines of text drawn with font 0 of "game.fdb" (the platform's font table,
  `N64Platform::vfunc14`) through the render device of `gTrackObjManager`; one per call at x 20,
  16 pixels apart. Instance `gDebugText`; the session's unk1C.
- Strings: "game.fdb" (literal of an inline helper defined first, so it heads the `.rodata`),
  the two 1.0f literals, then `pad/seg2_800B1AF4`.
- Types: `include/types/debug_text.h`.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `home__9DebugText` | first line at y 20 | matching | |
| `printLine__9DebugTextPCc` | draw a line, next line | matching | |
| `printAt__9DebugTextPCcll` | draw text at (x, y) | matching | |
| `unloadFont__9DebugText` | delete the font table | matching | |
| `loadFont__9DebugText` | load "game.fdb" | matching | |
| `_._9DebugText` | destructor | NON_MATCHING tier 1: matches, waits for its name | `_._9DebugText` |
| `__9DebugText` | constructor | matching (asm label) | `__9DebugText` |

## Reported to the coordinator
- Renames: `__9DebugText -> __9DebugText`, `_._9DebugText -> _._9DebugText`.
- `N64Platform::vfunc14` returns `N64FontSet*` (it does `new` + `__10N64FontSet`),
  `vfunc27(N64FontSet*)` deletes it (also changed in the base `GolPlatform`).
