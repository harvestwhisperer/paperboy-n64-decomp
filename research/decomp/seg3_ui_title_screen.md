# src/seg3/ui_title_screen — UiTitleScreen, the title screen's camera flight and prompt

## Summary
- Purpose: a UI element (`UiElement` plus 0x8C bytes; 0x210, made by the screen manager's
  `makeTitleFlight__9UiManagerP12ObjectRecord`). Gaining the focus (slot 60) takes the level's start view from gWorldLevelDb
  (eye at 0x1C, target 0x28, up 0x34) and opens the menu camera's window wide (±20, ±15).
  Each frame (slot 26) it turns the scene by π/6 until the view has faced forward six times
  (`vfunc30` gives the direction; atan within ±1°), then starts music track 0x38 once
  (`GameSubContext::unkF0`); it closes the window to ±2.2 × ±1.7; after two seconds it sets
  `prompt` and polls the Rumble Pak (`gInputRouter->hasRumblePak__11InputRouter`) every second. Drawing
  (slot 27) places the menu camera (`placeCamera__13UiTitleScreen`: eye, the target turned round the up
  axis by the shared gTitleSceneAngle, far clip 3000, the window), draws the level's objects
  (gGameObjectManager), the screen's elements, itself turned by `angle`, gHeadlineDb's title in font 2
  (by its line count), "%VABT:GO" and, without a Rumble Pak, "If Using a Rumble Pak%Cinsert
  it now". `skipFlight__13UiTitleScreen` skips to the end state; `isDone__13UiTitleScreen` reports it.
- Strings: "NULL" (head of `.rodata`, unreferenced), "%VABT:GO", "If Using a Rumble
  Pak%Cinsert it now".
- Data owned: `.rodata` "NULL", the literals, the shared direction vectors `D_8012B870`
  {1,0,0} and `D_8012B87C` {0,0,1} (initialisers of locals in slots 26 and 27), the vtable `_vt.13UiTitleScreen`
  (compiled) and `skipFlight__13UiTitleScreen`'s literals after it. `.data` `gTitleSceneAngle` (f32, the turning
  angle) and 12 bytes of linker junk.
- Built `-O3`: the small functions stand in the source in reverse ROM order (constructor first); the vtable is compiled.
- Types: `include/types/ui_title_screen.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `placeCamera__13UiTitleScreen` | places the menu camera | slot 27 | matching | |
| `render__13UiTitleScreen` | slot 27: draws | vtable | matching | |
| `advance__13UiTitleScreenl` | slot 26: advances the flight, the prompt timers | vtable | matching | |
| `focusIn__13UiTitleScreen` | slot 60: starts the flight | vtable | matching | |
| `skipFlight__13UiTitleScreen` | skips to the end of the flight | none | matching | |
| `pressLeft__13UiTitleScreen`, `pressRight__13UiTitleScreen` | slots 65, 63: return 1 | vtable | matching | |
| `focusOut__13UiTitleScreen` | slot 61: redraws the screen's elements (`setHudCamera__9UiManager`) | vtable | matching | |
| `_._13UiTitleScreen` | destructor | vtable | NON_MATCHING tier 1: matches, needs its atlas name | `_._13UiTitleScreen` |
| `__13UiTitleScreen` | constructor (asm label) | `makeTitleFlight__9UiManagerP12ObjectRecord` | matching | `__13UiTitleScreen` |
| `release__13UiTitleScreen` | slot 24: base's | vtable | matching | |
| `drawLevelObjects__13UiTitleScreen` | shows and draws the level's objects (inlined in slot 27) | none | matching | |
| `drawElements__13UiTitleScreen` | draws the elements with the menu camera (inlined in slot 27) | none | matching | |
| `reset__13UiTitleScreen` | slot 57: resets the state | vtable | matching | |
| `isDone__13UiTitleScreen` | `done` | none | matching | |
| `pressCRight__13UiTitleScreen`..`select__13UiTitleScreen` | slots 74..62: nothing / return 1 | vtable | matching | |

## Open questions
- The globals gGameContextPtr's render device, gWorldLevelDb and gInputRouter are read through
  `static inline` getters where the ROM reloads them at each use.

## Reported to the coordinator
- Renames: `_vt.13UiTitleScreen -> _vt.13UiTitleScreen`, `_._13UiTitleScreen -> _._13UiTitleScreen`,
  `__13UiTitleScreen -> __13UiTitleScreen` (auto).
- `LevelDb::unk1C..unk3C` (gWorldLevelDb's start view) are three Vec3f (eye 0x1C, target
  0x28, up 0x34), read here through casts.
