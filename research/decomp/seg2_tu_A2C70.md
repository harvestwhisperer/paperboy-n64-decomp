# src/seg2/tu_A2C70 — the UI hub: screen manager and round HUD

## Summary
- Purpose: two classes.
  - `Unk_800B6950` (0x130 bytes, pal 0x134; constructor `__12Unk_800B6950`, vtable `_vt.12Unk_800B6950`,
    one instance `D_80128010`): the screen manager every game state makes. It derives from
    tu_B38C0's `Unk_800B85A8` (a name table with a growing array of the objects it made), builds
    the UI elements (`Unk_800B7570` subclasses) from the level data (`func_800DCA68`, a switch on
    the description's kind calling the factories `func_800DF190`..`func_800DF944`), shows a
    screen (a chain of elements through `links[UI_LINK_NEXT]`, each with a group at
    `links[UI_LINK_CHILD]`) by its first element's name (`func_800DCED4`), moves the focus
    (`func_800DE81C`), routes the pad's actions to the focused element (`func_800DD8D8`), keeps
    six action tables `D_80128014`..`D_80128028` of {result code, element name, element}
    (`func_800DEA00`.. choose one; `func_800DD7BC` maps an element to its result code), and has
    some forty accessors at the end of the TU.
  - `Unk_800DC554` (0x5C bytes, constructor `__12Unk_800DC554`, one instance `D_80127AD0`, owned
    by the manager at 0x58): the round's HUD: score ("SCOR"), time ("TIME", "%d:%02d"/"%2d"),
    papers, power-ups ("PU3".."PU9"), the medal ("BRONZE!", "SILVER!", "GOLD!"),
    "READY"/"SET"/"GO", drawn with the text writer `D_80129060` on the elements it finds by
    name (`func_800DC418`).
- Strings: the HUD names ("DUMY", "PUF", "IHLT", "IBOS", "SUB", "SCOR", "TIME") lead `.rodata`
  before the first function's floats, so they are a header inline's literals reused by
  `func_800DC418`; "NULL" (`D_800B6190`) and "NULL"/"MCB0"/"ECIN" (`D_800B6530`, between
  `func_800DC518`'s float and `func_800DC5C0`'s strings) are unreferenced literals of header
  inlines; "CAMERA CONTROL MODE", "A NEW CONTROLLER PAK%CHAS BEEN DETECTED", "DEMO", the level
  screens "LV1".."LV12", "FI1".."FI3", "BN1".."BN12", "OPSC" (`D_800B6590`), "NEIG", "SPNP".
- Data owned: `.rodata` above, jump tables, the vtable `_vt.12Unk_800B6950` (kept asm:
  `#pragma interface` in `unk_800B6950.h`); `.data` `D_80127AD0`, `D_80127AD4`, `D_80127AD8`
  (hint strings), `D_80128010`..`D_80128030` (instance, action-table pointers, last screen name),
  `D_80128230`/`D_80128234` (demo screens); `.bss` `D_801295F0`.
- Types: `include/types/unk_800B6950.h` (`Unk_800B6950`, `Unk_800B6950_Action`,
  `UI_ACTIONS_END`), `include/types/unk_800DC554.h`; skeleton `include/types/unk_800B85A8.h`
  (tu_B38C0's base).
- Versions: pal adds a member at 0x12C (two accessors `func_pal_800DFCAC`/`func_pal_800DFCB8`,
  constructor zeroes it), the action tables end with 112 instead of 110 (`UI_ACTIONS_END`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800DA890` | HUD draw | asm (rodata, many externals) |
| `func_800DAC04` | time-out sounds | asm (`Unk_800B49A4` fields) |
| `func_800DACD0`, `func_800DAEC8`, `func_800DB02C`, `func_800DB6E0`, `func_800DB87C`, `func_800DBCCC` | HUD parts: time, hints, score/medal, papers, power-ups, bonus icons | asm |
| `func_800DBE1C` | fill a bar texture of an element (value/max) | asm |
| `func_800DBFD0` | `unk0 = 15` | matching |
| `func_800DBFDC` | reset an element's texture | asm |
| `func_800DC024` | "READY/SET/GO" | asm |
| `func_800DC160`, `func_800DC1EC`, `func_800DC1F4` | empty | matching |
| `func_800DC168` | tally marks ('+' ones, '*' tens) | matching |
| `func_800DC1FC` | needs `Unk_800E3F40` 0x64 | asm |
| `func_800DC22C`, `func_800DC4D4` | | matching |
| `func_800DC260`, `func_800DC3BC` | text draws | asm |
| `func_800DC324`, `func_800DC3A0`, `func_800DC508`, `func_800DC518` | text offsets/pulses | matching |
| `func_800DC340` | "SUB" offset by level kind | NON_MATCHING tier 1 |
| `func_800DC418` | find the HUD's elements | NON_MATCHING tier 1 (matches; literals) |
| `_._12Unk_800DC554`, `__12Unk_800DC554` | HUD destructor, constructor | matching (rename pending `_._12Unk_800DC554`) |
| `func_800DC5C0` | vfunc5: draw | asm |
| `func_800DC944` | camera for the HUD | asm |
| `func_800DCA68` | build an element tree from a description | asm |
| `func_800DCED4` | show a screen by name | matching |
| `func_800DCFF0` | per-frame result (demo cycling) | asm |
| `func_800DD2C0` | round intro sequence | asm |
| `func_800DD6BC` | vfunc4: update | matching |
| `func_800DD7BC` | element → result code | matching |
| `func_800DD8D8` | pad action dispatch | asm (needs tu_9FDA0's `D_80127970` class) |
| `func_800DDCA4` | go to a screen, remembering the way back | matching |
| `func_800DDE08` | place an element at the player | asm |
| `func_800DDF90` | back to level select | asm |
| `func_800DE3FC` | message text (needs `Unk_801274A0` 0x4) | asm |
| `func_800DE498`, `func_800DE4F4`, `func_800DE530`, `func_800DE5AC`, `func_800DE6E8`, `func_800DE778`..`func_800DE8F4`, `func_800DE930`..`func_800DF134` | | matching |
| `func_800DE67C`, `func_800DE6AC` | "TIME" element's value | NON_MATCHING tier 1 (matches; literal) |
| `func_800DF190`..`func_800DF944` | element factories (`new` of other TUs' classes) | asm |
| `func_800DF21C` | register an element (needs `Unk_800CEAC0` 0x84) | asm |
| `func_800DF9C8` | camera vectors | asm |
| `func_800DF614`, `func_800DF7AC`, `func_800DF834`, `func_800DF8BC` | factories of seg3's title flight (`Unk_8012B938`), results (`Unk_8012C2B0`), level intro (`Unk_8012B5E8`), caption list (`Unk_8012AF28`) | matching (pass 6 D) |
| `_._12Unk_800B6950` | destructor | NON_MATCHING tier 1 (needs names) |
| `__12Unk_800B6950` | constructor | matching |
| `func_800DFADC`..`func_800DFCB4`, pal `func_pal_800DFCAC`/`DFCB8` | accessors | matching |

## Open questions
- The factories need the subclasses' headers (tu_9F5C0, tu_9F7C0, tu_AEDE0, tu_B13E0, tu_B1680,
  tu_B1CC0 and seg3), which their owners write.
- Literal placement: the HUD names come from a header inline; a whole-TU match needs that
  header and the order of the inline tail (the accessors).

## Reported to the coordinator
- Renames: `_vt.12Unk_800B6950 _vt.12Unk_800B6950`, `_._12Unk_800B6950 _._12Unk_800B6950`,
  `__12Unk_800B6950 __12Unk_800B6950`, `_._12Unk_800DC554 _._12Unk_800DC554`,
  `__12Unk_800DC554 __12Unk_800DC554` (auto).
- Free functions that became methods (call sites updated): see the final report.
