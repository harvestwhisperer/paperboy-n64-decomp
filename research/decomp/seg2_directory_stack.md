# src/seg2/directory_stack — DirectoryStack, the working directory

## Summary
- Purpose: `DirectoryStack`, a 0x100-byte path (its one instance is `gDirectoryStack`, set by the
  constructor and cleared by the destructor). Push (`push__14DirectoryStackPCc`: append `\name`), pop
  (`pop__14DirectoryStack`: cut at the last `\`), set, clear; every change goes to
  `GolStream::setCurrentDir` (inlined in push/pop, called through `apply__14DirectoryStack` otherwise).
  Used around every database load in seg2 (game_session, cinema_state, track_obj_manager, ui_level_db, headline_db,
  ui_manager, game_object_manager, object_desc_db, text_renderer, effect_master) and by `GameSubContext::createHelpers__14GameSubContext`.
- Strings: `"\\"` (the separator).
- Data owned: `.rodata` `D_800B47E0` (`"\\"`, scope `literal`; the rest of its word is junk,
  `RODATA_JUNK` per version; then `pad/seg2_800B47E4`); `.data` `gDirectoryStack` (then
  `pad/seg2_801272F4`).
- Types: `DirectoryStack` in `include/types/game.h` (methods; the free-function declarations of
  `directory_stack.h` are gone, game_sub_context's two calls follow).
- Versions: only the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `pop__14DirectoryStack` | pop: drop the last `\name`, set the current dir | 12 seg2 loaders | matching | |
| `push__14DirectoryStackPCc` | push: append `\name`, set the current dir | same | matching | |
| `apply__14DirectoryStack` | set the current dir to the path | here, game_session | matching | |
| `clear__14DirectoryStack` | clear the path (and the current dir) | game_session, game_sub_context | matching | |
| `set__14DirectoryStackPCc` | set the path to a string | game_session, game_sub_context | matching | |
| `_._14DirectoryStack` | destructor | game_session, game_sub_context | matching | |
| `__14DirectoryStack` | constructor | game_session, game_sub_context | matching | |

## Proposed names
- `DirectoryStack` (tentative): a directory stack; `push__14DirectoryStackPCc` push, `pop__14DirectoryStack` pop.
