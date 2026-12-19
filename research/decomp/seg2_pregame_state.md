# src/seg2/pregame_state — game state 4: the pre-game screen (PreGameState)

## Summary
- Purpose: "PREGAME.LDB", screen "NEIG" (the neighbourhood). Every state makes the same five
  objects: the UI hub screen (`UiManager`, ui_manager), the state's level database reader
  (`UiLevelDb`, ui_level_db), `UiCommandRegistry` (ui_commands), `TextRenderer` (text_renderer) and the name
  table `ObjectNameTable` (object_name_table); `vfunc4` deletes them.
- Types: `include/types/pre_game_state.h`.

## Functions (ROM order)
Built `-O3`, whole. Source order: constructor, destructor, `enter`, then `exit`, `update`, `draw` (the tail, reversed).
| Function | What |
|---|---|
| `enter__12PreGameState` | makes the five objects, loads the databases, shows the screen |
| `draw__12PreGameState`, `update__12PreGameStatel` | empty; the base's |
| `exit__12PreGameState` | deletes the objects |
| `_._12PreGameState`, `__12PreGameState` | destructor, constructor |

`enter`: the level's name goes through an inline helper (`getLevelName`), so `levelName`'s address is built at each use; the
draft stored the database's name in `UiLevelDb::name` (the directory), the ROM in `unk6C` (what `setName` sets).
