# src/seg3/tu_FF910 — Unk_8012AC58, the level signs of the level-select screen

## Summary
- Purpose: a menu item (tu_AFA30's `Unk_800B7570`, 0x190 bytes, made by the UI hub's
  `func_800DF47C`): one level's sign. Its properties are type 4 (`Unk_800F1B78_Props4`), whose
  `unk6C` holds the level's code (looked up in the level table `D_80127330`). While it is the
  shown sign (`shown`, set on focus, which also makes it the hub's `unk5C`) it draws (slot 27):
  the arrows to links 6 and 7 ("LRAR", and "RRAR" when that level is open, else "RGAR" with
  "NEED n" points and, for 3 s after a refused turn, "GET n" in "TBOX"/"MBOX"), the level's name
  on "OVMM", an info panel (link 5: the medal "DABL/DABZ/DASR/DAGD" of a finished level, else
  "DAMT" with the coins found "CN1".."CN3" and "GET n" coins), the counts ("TOTAL", "n of m",
  "LEVEL COMPLETE!") or the medal ("UABL/UABZ/UASR/UAGD", "BRONZE"/"SILVER"/"GOLD", "+n"), and
  the button prompts "\x02:MENU" and "\x01:GO". Actions 1/3/5/7 turn to links 6/7/4/5 (turn
  animations 0xC7/0xC5/0xCB/0xC9, `D_801481F0` 0..3, sounds 0xFD/0xFB/0xD8); when the turn ends
  the update (slot 26) plays the idle animation of that direction (0xC8/0xC6/0xCC/0xCA). Action
  0 (slot 62) starts the level when it is open (or GameSubContext::unk120 is set): sound 0x106,
  the hub's screen name into GameSubContext::unk110, "STTutor" sets unk128, music 0x25, and
  `func_80139264` records the first level along link 7 (else 4) not yet open in `D_80127958`/
  `D_80127968` (tu_9FDA0's data).
- Strings: "NULL", the element names above, "%d", "NEED", "GET", "+%d", "TOTAL", "of %d",
  "LEVEL", "COMPLETE!", "SCORE", "INFO", "%c", "STTutor".
- Data owned: `.rodata` (literals, the vtable `_vt.12Unk_8012AC58` as a stub); `.data` `D_801481F0`..
  `D_80148204` (turn state, blink timer; `tu_FF910.h`). The junk after the last literal (1.7f) is
  `pad/seg3_8012AED8`.
- Types: `include/types/unk_8012AC58.h`. Declared in `tu_9FDA0.h`: `D_80127958`..`D_80127968`.
- Emission: the strings at the head of `.rodata` ("OVMM", "SBHP", "LRAR".."RGAR") belong to
  `func_80139BFC`, `func_80139B64`, `func_80139A84`, an inline tail in the original; they are
  `static inline` helpers at the top (also inlined into slots 26 and 27), and the tail bodies
  are ordinary functions after the vtable stub. `func_80137DD4` and `func_80138170` match but
  stay parked: their literals ("%d", "TOTAL", "DUMY", "MBOX") are shared with parked functions
  and come first in those functions' places.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801375E0` | the arrows, "NEED", "GET n" | slot 27 | NON_MATCHING tier 2 | |
| `func_80137AD0` | the medal and "+n" | slot 27 | NON_MATCHING tier 2 | |
| `func_80137DD4` | counts, "LEVEL COMPLETE!" | slot 27 | NON_MATCHING tier 1 (matches; literals) | |
| `func_80138170` | "SCORE"/"TOTAL" (unused) | none | NON_MATCHING tier 1 (matches; literals) | |
| `func_80138320` | slot 27: draws the sign | vtable | NON_MATCHING tier 2 | |
| `func_801386F4` | the info panel (link 5) | slot 27 | NON_MATCHING tier 2 | |
| `func_80138C08` | slot 26: arrows, timers, turn end, idle animation | vtable | NON_MATCHING tier 1 | |
| `func_80138F98` | slot 60: focus | vtable | NON_MATCHING tier 1 | |
| `func_801390CC` | slot 62: starts the level | vtable | NON_MATCHING tier 2 | |
| `func_80139264` | the first level not yet open | slot 62 | matching | |
| `func_8013937C`, `func_801395CC`, `func_80139718`, `func_80139800` | slots 63, 65, 67, 69: turns | vtable | NON_MATCHING tier 2, tier 2, matching, tier 2 | |
| `func_801399E8` | slot 61: not shown | vtable | matching | |
| `_._12Unk_8012AC58`, `__12Unk_8012AC58` | destructor, constructor | vtable, `func_800DF47C` | NON_MATCHING tier 1: atlas names | `_._12Unk_8012AC58`, `__12Unk_8012AC58` |
| `func_80139A48` | slot 24 | vtable | matching | |
| `func_80139A64`..`func_80139C90` | inline tail: text scale 1.3, the arrows' update, "SBHP" placement, the name on "OVMM", empties | none | matching | |
| `func_80139C98` | slot 57: hidden, everything reset | vtable | matching | |
| `func_80139D30`..`func_80139D84` | accessors of tu_9FDA0's `D_80127958`..`D_80127968` | none | matching | |
| `func_80139D94`..`func_80139DCC` | slots 74..64: empty | vtable | matching | |

## Open questions
- GameSubContext: byte 0x15C (read as `u8`; the header has `u32 pad15C`), byte 0xE7 (the low
  byte of `unkE4`: the current level), `func_80008F50` returns a signed byte.
- `Unk_800CE964::unk20[]` is indexed by level - 1 for levels 12 and 19.

## Reported to the coordinator
- Renames: `_._12Unk_8012AC58 -> _._12Unk_8012AC58`, `__12Unk_8012AC58 -> __12Unk_8012AC58`,
  `_vt.12Unk_8012AC58 -> _vt.12Unk_8012AC58` (auto).
- Layout: `GameSubContext` 0x15C `u8`; `func_80008F50` returns `s8`.
