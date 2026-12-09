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
- Types: `include/types/cheat_codes.h` (`CheatCodes`, `CheatEntry`, `CheatCodes_Cheat`;
  `#pragma interface`), moved out of game.h; game.h's `Unk_80128620` was this class
  (sfx_voice, srb_reader, game_sub_context use the named flags now).
- Emission (proven by a whole-TU build that matched): the cheat functions are inline static
  members, defined in the .cpp in the order NOFPS, JUMBLE, SCREAM, THUNK, MOON, WAKING, RUSH,
  ALLJUMP, GOFAST, SIDES, FRONTS, [BACKWARD, RANDOM: ordinary, so first in `.text`], LITTLE,
  MAGOO, SUNDAY, 8A80, PWRBST, INVINC, MAXSUBS, NOBUNDLE, UNTIMED, 8A04 ... 89A4, OBVIOUS,
  HEADLINE; their literals come out as they are parsed (the head of `.rodata`) and
  `#pragma implementation "cheat_codes.h"` emits them after the ordinary functions in reverse
  order, then the entry's inline destructor and constructor. Free inline functions are not
  emitted that way (tried: in the .cpp, declared in an interface header, declared inline
  there); only members are. Until the cheat functions have their mangled names
  (`cheatMaxSubs__10CheatCodesl`, ...), that structure is the `NON_MATCHING` branch and the
  build keeps their asm and the literal stubs.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `cheatBackward__10CheatCodesl` | BACKWARD: off SIDES/FRONTS/RANDOM, refresh | table | NON_MATCHING tier 1 (matches; literal order) | `CheatCodes::cheatBackward` |
| `cheatRandom__10CheatCodesl` | RANDOM | table | same | `cheatRandom` |
| `enterCheat__10CheatCodesPCcT1` | enters a cheat by name (if a cheat, not yet entered, room) | pak_save_menu, menu_name_entry | NON_MATCHING tier 2 | |
| `showCodes__10CheatCodes` | shows the entered cheats in the "Codes" list (LBX1, hides SCNO/SCOK): one option item (type 2 properties) per cheat, options "<name>-ON"/"<name>-OFF", the option set by the cheat's state; later items cleared | cheat functions, game_session_frame, pak_save_menu, menu_name_entry | NON_MATCHING tier 1: two pairs of saved registers swapped | |
| `getCheat__10CheatCodesl` | table record i | pak_save_menu | matching | |
| `resetCheats__10CheatCodes` | turns every entered cheat off and forgets them | pak_save_menu | NON_MATCHING tier 2 | |
| `isEntered__10CheatCodesPCc` | whether the named cheat is entered | none | NON_MATCHING tier 2 | |
| `release__10CheatCodes`, `init__10CheatCodes` | empty; count = 0 | GameSubContext | matching | |
| `setName__10CheatEntryPCc` | entry: set name | `enterCheat__10CheatCodesPCcT1` | matching | |
| `_._10CheatCodes`, `__10CheatCodes` | destructor, constructor | game_sub_context | matching | |
| `findIndex__10CheatCodesPCc` | table index of a name (-1) | `enterCheat__10CheatCodesPCcT1` | matching | |
| `getEntry__10CheatCodesl` | entry i | pak_save_menu | matching | |
| `findEntry__10CheatCodesPCc` | entry of a name | cheat functions, ui_commands | NON_MATCHING tier 2 | |
| `cheatAt__10CheatCodesl`, `findCheat__10CheatCodesPCc`, `findCheatByName__10CheatCodesPCc`, `getCheatByName__10CheatCodesPCc`, `lookupCheat__10CheatCodesPCc` | table record by index / name (two copies each) | pak_save_menu, ui_commands, menu_name_entry | matching | |
| `hasEntered__10CheatCodesPCc` | whether entered (copy of `isEntered__10CheatCodesPCc`) | none | NON_MATCHING tier 2 | |
| `isCheat__10CheatCodesPCc`, `isCheatName__10CheatCodesPCc` | whether a name is a cheat | menu_name_entry | matching | |
| `cheatHeadline__10CheatCodesl` .. `cheatNoFps__10CheatCodesl` | the inline cheat functions (HEADLINE, OBVIOUS, 89A4..8A04 unused setters of GameSubContext fields and three unused flags, UNTIMED, NOBUNDLE, MAXSUBS, INVINC, PWRBST, 8A80, SUNDAY, MAGOO, LITTLE, FRONTS, SIDES, GOFAST, ALLJUMP, RUSH, WAKING, MOON, THUNK, SCREAM, JUMBLE, NOFPS) | table, game_session (HEADLINE) | NON_MATCHING tier 1: match, need mangled names | `cheat<Name>` |
| `_._10CheatEntry`, `__10CheatEntry` | entry destructor, constructor (inline) | (inlined) | NON_MATCHING tier 1: match, need names | `_._10CheatEntry`, `__10CheatEntry` |

## Open questions
- `CheatEntry::unk4` (set to 1 when entered and on reset; 0 when built): maybe "hidden".
- The entered-check loops (tier 2): the ROM keeps `i * 0x18` in a register and adds `this`,
  with the entry's 4 as displacement; every C form tried folds the 4 into the offset or
  reduces to a pointer.

## Reported to the coordinator
- Renames (auto, compiler names): the 29 inline cheat functions `func_800E8XXX ->
  func_800E8XXX__12Unk_800E84B4l` (88F4, 893C, 89A4, 89B4, 89C4, 89D4, 89E4, 89F4, 8A04,
  8A14, 8A28, 8A38, 8A60, 8A70, 8A80, 8A90, 8AA0, 8AB0, 8AC0, 8B80, 8C40, 8CA8, 8D10, 8D78,
  8DE0, 8DF0, 8E84, 8F18, 8FAC); `_._10CheatEntry -> _._10CheatEntry`,
  `__10CheatEntry -> __10CheatEntry`. Then the `NON_MATCHING` structure is the TU (drop the
  `#ifdef`s, the literal stubs and the asm; set the cheat-name rows' scope to `literal`).
  Descriptive names (the table pairs each name with its function): `cheat<Name>` (named).
- `UiManager::unk5C` (s32, ui_manager's class): OBVIOUS stores the "LV1" item there; written
  through a cast in the draft until the field exists.
