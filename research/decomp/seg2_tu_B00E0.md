# src/seg2/tu_B00E0 — the cheat codes (Unk_800E84B4)

## Summary
- Purpose: the cheat codes. `D_801284B0` (`.data`) is a table of 23 cheats, `{char name[12];
  void (*apply)(s32 on)}`: MAXSUBS, NOFPS, UNTIMED, OBVIOUS, HEADLINE, NOBUNDLE, PWRBST,
  INVINC, JUMBLE, SCREAM, THUNK, MOON, WAKING, RUSH, ALLJUMP, GOFAST, SIDES, FRONTS, BACKWARD,
  RANDOM, LITTLE, MAGOO, SUNDAY. `Unk_800E84B4` (one instance `D_80128620`,
  `GameSubContext::unk9C`) holds the entered cheats (`Unk_800E8FE4`, 0x18 bytes: table index,
  a flag, enabled, a name) and one flag word per cheat, set by its function; the functions of a
  group (SCREAM/THUNK/JUMBLE, WAKING/RUSH, ALLJUMP/GOFAST, SIDES/FRONTS/BACKWARD/RANDOM) turn
  the others off. `func_800E801C` shows the list in the "Codes" UI ("SCNO", "SCOK", "LBX1";
  "-ON"/"-OFF" captions).
- Strings: the cheat names (literals of the cheat functions), "TT1"/"LV1" (OBVIOUS),
  "HEADLINE", "SCNO", "SCOK", "LBX1", "Codes", "", "-ON", "-OFF" (then junk " Duplicate ").
- Data owned: `.data` `D_801284B0` (the table), `D_80128620` (the instance).
- Types: `include/types/unk_800E84B4.h` (`Unk_800E84B4`, `Unk_800E8FE4`, `Unk_800E84B4_Cheat`;
  `#pragma interface`), moved out of game.h; game.h's `Unk_80128620` was this class
  (tu_4C630, tu_4EE50, tu_8EB0 use the named flags now).
- Emission (proven by a whole-TU build that matched): the cheat functions are inline static
  members, defined in the .cpp in the order NOFPS, JUMBLE, SCREAM, THUNK, MOON, WAKING, RUSH,
  ALLJUMP, GOFAST, SIDES, FRONTS, [BACKWARD, RANDOM: ordinary, so first in `.text`], LITTLE,
  MAGOO, SUNDAY, 8A80, PWRBST, INVINC, MAXSUBS, NOBUNDLE, UNTIMED, 8A04 ... 89A4, OBVIOUS,
  HEADLINE; their literals come out as they are parsed (the head of `.rodata`) and
  `#pragma implementation "unk_800E84B4.h"` emits them after the ordinary functions in reverse
  order, then the entry's inline destructor and constructor. Free inline functions are not
  emitted that way (tried: in the .cpp, declared in an interface header, declared inline
  there); only members are. Until the cheat functions have their mangled names
  (`func_800E8A38__12Unk_800E84B4l`, ...), that structure is the `NON_MATCHING` branch and the
  build keeps their asm and the literal stubs.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800E7D00` | BACKWARD: off SIDES/FRONTS/RANDOM, refresh | table | NON_MATCHING tier 1 (matches; literal order) | `Unk_800E84B4::cheatBackward` |
| `func_800E7DC8` | RANDOM | table | same | `cheatRandom` |
| `func_800E7E90` | enters a cheat by name (if a cheat, not yet entered, room) | tu_AC440, tu_FE880 | NON_MATCHING tier 2 | |
| `func_800E801C` | shows the entered cheats in the "Codes" UI list | cheat functions, tu_85BC0, tu_AC440, tu_FE880 | asm: needs tu_AFA30's class (U1's `Unk_800B7570`: the item's +0x6C text block, `func_800E7650`, `func_800E7990`) | |
| `func_800E82D0` | table record i | tu_AC440 | matching | |
| `func_800E82E4` | turns every entered cheat off and forgets them | tu_AC440 | NON_MATCHING tier 2 | |
| `func_800E83A4` | whether the named cheat is entered | none | NON_MATCHING tier 2 | |
| `func_800E8438`, `func_800E8440` | empty; count = 0 | GameSubContext | matching | |
| `func_800E8448` | entry: set name | `func_800E7E90` | matching | |
| `_._12Unk_800E84B4`, `__12Unk_800E84B4` | destructor, constructor | tu_8EB0 | matching | |
| `func_800E8550` | table index of a name (-1) | `func_800E7E90` | matching | |
| `func_800E85B8` | entry i | tu_AC440 | matching | |
| `func_800E85D0` | entry of a name | cheat functions, tu_9FDA0 | NON_MATCHING tier 2 | |
| `func_800E8674`, `func_800E8688`, `func_800E86F0`, `func_800E8758`, `func_800E8774` | table record by index / name (two copies each) | tu_AC440, tu_9FDA0, tu_FE880 | matching | |
| `func_800E8790` | whether entered (copy of `func_800E83A4`) | none | NON_MATCHING tier 2 | |
| `func_800E8824`, `func_800E888C` | whether a name is a cheat | tu_FE880 | matching | |
| `func_800E88F4__12Unk_800E84B4l` .. `func_800E8FAC__12Unk_800E84B4l` | the inline cheat functions (HEADLINE, OBVIOUS, 89A4..8A04 unused setters of GameSubContext fields and three unused flags, UNTIMED, NOBUNDLE, MAXSUBS, INVINC, PWRBST, 8A80, SUNDAY, MAGOO, LITTLE, FRONTS, SIDES, GOFAST, ALLJUMP, RUSH, WAKING, MOON, THUNK, SCREAM, JUMBLE, NOFPS) | table, tu_86D20 (HEADLINE) | NON_MATCHING tier 1: match, need mangled names | `cheat<Name>` |
| `_._12Unk_800E8FE4`, `__12Unk_800E8FE4` | entry destructor, constructor (inline) | (inlined) | NON_MATCHING tier 1: match, need names | `_._12Unk_800E8FE4`, `__12Unk_800E8FE4` |

## Open questions
- `Unk_800E8FE4::unk4` (set to 1 when entered and on reset; 0 when built): maybe "hidden".
- The entered-check loops (tier 2): the ROM keeps `i * 0x18` in a register and adds `this`,
  with the entry's 4 as displacement; every C form tried folds the 4 into the offset or
  reduces to a pointer.

## Reported to the coordinator
- Renames (auto, compiler names): the 29 inline cheat functions `func_800E8XXX ->
  func_800E8XXX__12Unk_800E84B4l` (88F4, 893C, 89A4, 89B4, 89C4, 89D4, 89E4, 89F4, 8A04,
  8A14, 8A28, 8A38, 8A60, 8A70, 8A80, 8A90, 8AA0, 8AB0, 8AC0, 8B80, 8C40, 8CA8, 8D10, 8D78,
  8DE0, 8DF0, 8E84, 8F18, 8FAC); `_._12Unk_800E8FE4 -> _._12Unk_800E8FE4`,
  `__12Unk_800E8FE4 -> __12Unk_800E8FE4`. Then the `NON_MATCHING` structure is the TU (drop the
  `#ifdef`s, the literal stubs and the asm; set the cheat-name rows' scope to `literal`).
  Descriptive names (the table pairs each name with its function): `cheat<Name>` (named).
- `Unk_800B6950::unk5C` (s32, tu_A2C70's class): OBVIOUS stores the "LV1" item there; written
  through a cast in the draft until the field exists.
- tu_AFA30's class (`Unk_800B7570`) for `func_800E801C`.
