# src/seg3/level_sign — LevelSign, the level signs of the level-select screen

## Summary
- Purpose: a menu item (ui_element's `UiElement`, 0x190 bytes, made by the UI hub's
  `makeLevelSign__9UiManagerP12ObjectRecord`): one level's sign. Its properties are type 4 (`ObjectRecord_Props4`), whose
  `unk6C` holds the level's code (looked up in the level table `gLevelTable`). While it is the
  shown sign (`shown`, set on focus, which also makes it the hub's `unk5C`) it draws (slot 27):
  the arrows to links 6 and 7 ("LRAR", and "RRAR" when that level is open, else "RGAR" with
  "NEED n" points and, for 3 s after a refused turn, "GET n" in "TBOX"/"MBOX"), the level's name
  on "OVMM", an info panel (link 5: the medal "DABL/DABZ/DASR/DAGD" of a finished level, else
  "DAMT" with the coins found "CN1".."CN3" and "GET n" coins), the counts ("TOTAL", "n of m",
  "LEVEL COMPLETE!") or the medal ("UABL/UABZ/UASR/UAGD", "BRONZE"/"SILVER"/"GOLD", "+n"), and
  the button prompts "\x02:MENU" and "\x01:GO". Actions 1/3/5/7 turn to links 6/7/4/5 (turn
  animations 0xC7/0xC5/0xCB/0xC9, `gLevelSignTurn` 0..3, sounds 0xFD/0xFB/0xD8); when the turn ends
  the update (slot 26) plays the idle animation of that direction (0xC8/0xC6/0xCC/0xCA). Action
  0 (slot 62) starts the level when it is open (or GameSubContext::unk120 is set): sound 0x106,
  the hub's screen name into GameSubContext::unk110, "STTutor" sets unk128, music 0x25, and
  `findNextLocked__9LevelSign` records the first level along link 7 (else 4) not yet open in `gNextLevelIndex`/
  `gNextLevelName` (ui_commands's data).
- Strings: "NULL", the element names above, "%d", "NEED", "GET", "+%d", "TOTAL", "of %d",
  "LEVEL", "COMPLETE!", "SCORE", "INFO", "%c", "STTutor".
- Data owned: `.rodata` (literals, the vtable `_vt.9LevelSign` as a stub); `.data` `gLevelSignTurn`..
  `gLevelSignBlinkTimer` (turn state, blink timer; `level_sign.h`). The junk after the last literal (1.7f) is
  `pad/seg3_8012AED8`.
- Types: `include/types/level_sign.h`. Declared in `ui_commands.h`: `gNextLevelIndex`..`gNextLevelName`.
- Emission: the strings at the head of `.rodata` ("OVMM", "SBHP", "LRAR".."RGAR") belong to
  `drawName__9LevelSignPCc`, `placeSbhp__9LevelSignP5Vec3f`, `updateArrows__9LevelSignl`, an inline tail in the original; they are
  `static inline` helpers at the top (also inlined into slots 26 and 27), and the tail bodies
  are ordinary functions after the vtable stub. `drawCounts__9LevelSignP14LevelSlotFlagsP11LevelRecordP9LevelInfol` and `drawScore__9LevelSignP11LevelRecord` match but
  stay parked: their literals ("%d", "TOTAL", "DUMY", "MBOX") are shared with parked functions
  and come first in those functions' places.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `drawArrows__9LevelSign` | the arrows, "NEED", "GET n" | slot 27 | NON_MATCHING tier 2 | |
| `drawMedal__9LevelSign` | the medal and "+n" | slot 27 | NON_MATCHING tier 2 | |
| `drawCounts__9LevelSignP14LevelSlotFlagsP11LevelRecordP9LevelInfol` | counts, "LEVEL COMPLETE!" | slot 27 | NON_MATCHING tier 1 (matches; literals) | |
| `drawScore__9LevelSignP11LevelRecord` | "SCORE"/"TOTAL" (unused) | none | NON_MATCHING tier 1 (matches; literals) | |
| `render__9LevelSign` | slot 27: draws the sign | vtable | NON_MATCHING tier 2 | |
| `drawInfoPanel__9LevelSignP9UiElementSc` | the info panel (link 5) | slot 27 | NON_MATCHING tier 2 | |
| `advance__9LevelSignl` | slot 26: arrows, timers, turn end, idle animation | vtable | NON_MATCHING tier 1 | |
| `focusIn__9LevelSign` | slot 60: focus | vtable | NON_MATCHING tier 1 | |
| `select__9LevelSign` | slot 62: starts the level | vtable | NON_MATCHING tier 2 | |
| `findNextLocked__9LevelSign` | the first level not yet open | slot 62 | matching | |
| `pressRight__9LevelSign`, `pressLeft__9LevelSign`, `pressUp__9LevelSign`, `pressDown__9LevelSign` | slots 63, 65, 67, 69: turns | vtable | NON_MATCHING tier 2, tier 2, matching, tier 2 | |
| `focusOut__9LevelSign` | slot 61: not shown | vtable | matching | |
| `_._9LevelSign`, `__9LevelSign` | destructor, constructor | vtable, `makeLevelSign__9UiManagerP12ObjectRecord` | NON_MATCHING tier 1: atlas names | `_._9LevelSign`, `__9LevelSign` |
| `release__9LevelSign` | slot 24 | vtable | matching | |
| `setTextScale__9LevelSign`..`func_80139C90` | inline tail: text scale 1.3, the arrows' update, "SBHP" placement, the name on "OVMM", empties | none | matching | |
| `reset__9LevelSign` | slot 57: hidden, everything reset | vtable | matching | |
| `clearPromptTimers__9LevelSign`..`getNextLevel__9LevelSign` | accessors of ui_commands's `gNextLevelIndex`..`gNextLevelName` | none | matching | |
| `func_80139D94`..`releaseRight__9LevelSign` | slots 74..64: empty | vtable | matching | |

## Open questions
- GameSubContext: byte 0x15C (read as `u8`; the header has `u32 pad15C`), byte 0xE7 (the low
  byte of `unkE4`: the current level), `countLevelFlags__14GameSubContextUc` returns a signed byte.
- `GameSettings::unk20[]` is indexed by level - 1 for levels 12 and 19.

## Reported to the coordinator
- Renames: `_._9LevelSign -> _._9LevelSign`, `__9LevelSign -> __9LevelSign`,
  `_vt.9LevelSign -> _vt.9LevelSign` (auto).
- Layout: `GameSubContext` 0x15C `u8`; `countLevelFlags__14GameSubContextUc` returns `s8`.
