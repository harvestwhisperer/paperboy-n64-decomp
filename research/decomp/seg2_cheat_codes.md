# src/seg2/cheat_codes — the cheat codes (CheatCodes)

## Summary
- Purpose: the cheat codes. `gCheatTable` (`.data`) is a table of 23 cheats, `{char name[12];
  void (*apply)(s32 on)}`: MAXSUBS, NOFPS, UNTIMED, OBVIOUS, HEADLINE, NOBUNDLE, PWRBST,
  INVINC, JUMBLE, SCREAM, THUNK, MOON, WAKING, RUSH, ALLJUMP, GOFAST, SIDES, FRONTS, BACKWARD,
  RANDOM, LITTLE, MAGOO, SUNDAY. `CheatCodes` (one instance `gCheatCodes`,
  `GameSubContext::unk9C`) holds the entered cheats (`CheatEntry`, 0x18 bytes: table index,
  a flag, enabled, a name) and one flag word per cheat, set by its function; the functions of a
  group (SCREAM/THUNK/JUMBLE, WAKING/RUSH, ALLJUMP/GOFAST, SIDES/FRONTS/BACKWARD/RANDOM) turn
  the others off. `showCodes__10CheatCodes` shows the list in the "Codes" UI ("SCNO", "SCOK", "LBX1";
  "-ON"/"-OFF" captions).
- Strings: the cheat names (literals of the cheat functions), "TT1"/"LV1" (OBVIOUS),
  "HEADLINE", "SCNO", "SCOK", "LBX1", "Codes", "", "-ON", "-OFF" (then junk " Duplicate ").
- Data owned: `.data` `gCheatTable` (the table), `gCheatCodes` (the instance).
- Types: `include/types/cheat_codes.h` (`CheatCodes`, `CheatEntry`, `CheatCodes_Cheat`), moved out of game.h; game.h's `Unk_80128620` was this class
  (sfx_voice, srb_reader, game_sub_context use the named flags now).
- Built `-O3`; every function but `showCodes` matches. The source is in its natural order: the entry's constructor and
  destructor, the cheat functions NOFPS .. HEADLINE (the tail reversed), then the methods `isCheatName` .. `getCheat`
  (reversed too), with `enterCheat` behind `hasEntered` (it inlines it and `isCheat`). BACKWARD and RANDOM are in place
  because they read `gCheatCodes` through a getter for each group member (75 instructions, limit 72); the other
  cheat functions keep it in a local. An entry's fields are read and set through its inline methods (the ROM adds
  `this` to the entry's offset again for each).
- `showCodes`: only two saved registers are swapped, the list item (ROM `$s3`) and the entry (`$s4`). The item has 15
  weighted references over 123 instructions, the entry 8 over 60; the ROM needs index > item > entry. Inline helpers
  for the "-ON"/"-OFF" texts give the same code and move it closer (64/127); `do { } while (0)` around the item's and the
  index's first use gives the order but lets `gCheatTable`'s address stay in a register.
  Pass 17 (about 290 generated wordings): the priorities are index 12/29 = 0.414, entry 24/60 = 0.400, item 45/123 = 0.366, so either the entry lives
  13 instructions longer (and the item with it), or the item and the index each have one more reference in the loop. No order of
  `i`, the entry and its tests changes the counts; a helper that takes `buf` makes its address a saved register and spills `this`.
  An inline `nextOf(item)` in the loop's condition gives the same code; written `if (e != NULL) e = e->getLink(1); return e;` it raises the
  item to 0.548 (two references, one extra instruction), past the index too. `showCodes` may as well stand at the end of the
  source (behind `getCheat`, `getEntry`, which it could then inline): the code is the same either way.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `cheatBackward__10CheatCodesl` | BACKWARD: off SIDES/FRONTS/RANDOM, refresh | table | matching | `CheatCodes::cheatBackward` |
| `cheatRandom__10CheatCodesl` | RANDOM | table | matching | `cheatRandom` |
| `enterCheat__10CheatCodesPCcT1` | enters a cheat by name (if a cheat, not yet entered, room) | pak_save_menu, menu_name_entry | matching | |
| `showCodes__10CheatCodes` | shows the entered cheats in the "Codes" list (LBX1, hides SCNO/SCOK): one option item (type 2 properties) per cheat, options "<name>-ON"/"<name>-OFF", the option set by the cheat's state; later items cleared | cheat functions, game_session_frame, pak_save_menu, menu_name_entry | NON_MATCHING tier 1: two saved registers swapped | |
| `getCheat__10CheatCodesl` | table record i | pak_save_menu | matching | |
| `resetCheats__10CheatCodes` | turns every entered cheat off and forgets them | pak_save_menu | matching | |
| `isEntered__10CheatCodesPCc` | whether the named cheat is entered | none | matching | |
| `release__10CheatCodes`, `init__10CheatCodes` | empty; count = 0 | GameSubContext | matching | |
| `setName__10CheatEntryPCc` | entry: set name | `enterCheat__10CheatCodesPCcT1` | matching | |
| `_._10CheatCodes`, `__10CheatCodes` | destructor, constructor | game_sub_context | matching | |
| `findIndex__10CheatCodesPCc` | table index of a name (-1) | `enterCheat__10CheatCodesPCcT1` | matching | |
| `getEntry__10CheatCodesl` | entry i | pak_save_menu | matching | |
| `findEntry__10CheatCodesPCc` | entry of a name | cheat functions, ui_commands | matching | |
| `cheatAt__10CheatCodesl`, `findCheat__10CheatCodesPCc`, `findCheatByName__10CheatCodesPCc`, `getCheatByName__10CheatCodesPCc`, `lookupCheat__10CheatCodesPCc` | table record by index / name (two copies each) | pak_save_menu, ui_commands, menu_name_entry | matching | |
| `hasEntered__10CheatCodesPCc` | whether entered (copy of `isEntered__10CheatCodesPCc`) | none | matching | |
| `isCheat__10CheatCodesPCc`, `isCheatName__10CheatCodesPCc` | whether a name is a cheat | menu_name_entry | matching | |
| `cheatHeadline__10CheatCodesl` .. `cheatNoFps__10CheatCodesl` | the inline cheat functions (HEADLINE, OBVIOUS, 89A4..8A04 unused setters of GameSubContext fields and three unused flags, UNTIMED, NOBUNDLE, MAXSUBS, INVINC, PWRBST, 8A80, SUNDAY, MAGOO, LITTLE, FRONTS, SIDES, GOFAST, ALLJUMP, RUSH, WAKING, MOON, THUNK, SCREAM, JUMBLE, NOFPS) | table, game_session (HEADLINE) | matching | `cheat<Name>` |
| `_._10CheatEntry`, `__10CheatEntry` | entry destructor, constructor (inline) | (inlined) | matching | `_._10CheatEntry`, `__10CheatEntry` |

## Open questions
- `CheatEntry::unk4` (set to 1 when entered and on reset; 0 when built): maybe "hidden".

## Reported to the coordinator
- `UiManager::unk5C` (s32, ui_manager's class): OBVIOUS stores the "LV1" item there; written
  through a cast in the draft until the field exists.
