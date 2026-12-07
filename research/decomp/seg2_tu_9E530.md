# src/seg2/tu_9E530 — the player's controls (Unk_800B5918)

## Summary
- Purpose: `Unk_800B5918`, the subclass of tu_9CA70's input queue (`Unk_800B55D8`) that drives the
  player (`player`, 0x190; tu_86D20's `func_800BE9EC` builds it with 0x194 bytes, stores the
  vtable and sets `player = D_80128FD8`). Each queued controller event (`queue`, an
  `Unk_80004458`) is a button number times two, plus one when released, and a time; while a
  recording plays (`D_8006AB10->unk168`), the events come from the recording `D_801272E0`
  instead. `func_800D6150` maps events 10..30 to the player's action setters
  (`Unk_80128FD8::func_801070D4`...), events 32/33 start and end a pause (snapshot of the
  buttons, then a replay of what changed meanwhile, `func_800D7030`), and 0/2/8 end the input
  (result returned by `vfunc3`). Button 11 is a modifier: with it held, and the player's 0x1B4
  set, some presses call a second action. Two quick presses of buttons 11/13/14 (175 or 300
  ticks between them, from the press times in `cur.stamp`) choose a different action.
- The button layouts: four tables of 16 controller codes (`D_80127870`...`D_801278D0`, picked by
  the game context's 0x130 through `func_800D6D84` into `D_80127938`), the stick table
  `D_8012793C` (`D_801278F0`), the action names (`D_80127790`: "Go", "Jump", "Zoom", "Brake",
  "Look", "Throw L", "Throw R", "Pause", "Powerup") and the controller button names
  (`D_80127810`: "CCST", "CCA", "CCB", "CCCN", "CCCE", "CCCW", "CCCS", "CCRS", "CCLS", "CCZ"
  with their codes), read by the controls menu (tu_9FDA0 `func_800D8890`, tu_DBE20).
- Strings: none in `.rodata`; the names above are `.data`.
- Data owned: `.rodata` `D_800B57F0` (two words, 300 and 175: the double-press windows; the code
  uses them as immediates), the jump tables of `func_800D6150`, the floats of `func_800D6B40`,
  `_vt.12Unk_800B5918` (compiled; atlas name `_vt.12Unk_800B5918` until the rename), then 0x18 bytes of
  linker junk (`pad/seg2_800B5948`). `.data` `D_80127730`...`D_8012793C` (asm while
  `func_800D6B40` is a draft).
- Types: `Unk_800B5918`, `Unk_800B5918_Buttons` (time, 18 down flags, 18 change times),
  `Unk_800B5918_Action`, `Unk_800B5918_Button` (`include/types/unk_800B5918.h`); the base
  `Unk_800B55D8` (`include/types/unk_800B55D8.h`, tu_9CA70's: stand-in definition), the camera
  `Unk_800B4F90` (`include/types/unk_800B4F90.h`, tu_98F50's: stand-in).
- Versions: identical.
- Emission: ordinary functions in ROM order, the vtable after them (its key function is
  `vfunc5`, declared first). The `Unk_800B5918_Buttons` members and `func_800D7030`/
  `func_800D7110` are inline in the original (inlined into `func_800D6150`, `vfunc1`, `vfunc2`
  and emitted at the end of `.text`): here each is a `static inline` helper plus the
  emitted function.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800D6150` | handle one event (see above) | `vfunc3`, `func_800D7030` | matching | `HandleEvent` |
| `func_800D69CC` | `vfunc3`: feed the queued (or recorded) events to `func_800D6150` | vtable | matching | |
| `func_800D6B40` | is the input mapped to `code` held (buttons, then stick past 0.25) | `Unk_80128FD8::func_80103200`, `func_8010335C` | NON_MATCHING tier 1 | |
| `func_800D6CC0` | slot of a code in the current layout | tu_DBE20 | matching | |
| `func_800D6D84` | select the layout `D_80127938` | tu_86D20, tu_9FDA0 | matching | |
| `func_800D6E18`, `func_800D6E30` | controller button entry / code | tu_9FDA0 | matching | |
| `func_800D6E4C` | action name by id | tu_9FDA0 | matching | |
| `func_800D6E90` | `D_80127860[i]` | tu_DBE20 | matching | |
| `func_800D6EAC` | `vfunc4`: pass the stick (or the recording's) to the player's `vfunc60` | vtable | matching | |
| `func_800D6F44` | `vfunc5`: nothing | vtable | matching | |
| `func_800D6F4C` | `vfunc2`: clear both button states | vtable, `vfunc1` | matching | |
| `func_800D6F9C` | `vfunc1`: reset (no player, base words, buttons, snapshot) | vtable, tu_86D20 | matching | |
| `func_800D7030` | replay the changes since the snapshot | tu_9D0B0 | matching | |
| `func_800D7110` | snapshot the buttons | | matching | |
| `func_800D7140`, `func_800D7160`, `func_800D7180`, `func_800D71AC` | `Unk_800B5918_Buttons` getters, set, clear | | matching | |

## Open questions
- Which buttons the event numbers are (10.. are presses of buttons 5..15); the layout tables map
  controller codes to slots, so the names would come from the controls menu.
- `D_80127860` (16 bytes: 6, 5, 4, 3, 0..., 2, 1) is read by tu_DBE20 only.

## Reported to the coordinator
- Renames: `_vt.12Unk_800B5918 -> _vt.12Unk_800B5918` (auto; the vtable, compiled here; the alias at the
  end of the `.cpp` goes with the rename).
- New stand-in classes for other owners: `Unk_800B55D8` (tu_9CA70), `Unk_800B4F90` (tu_98F50,
  with `func_800D0338` of tu_984C0), `src/seg2/tu_98F50.h` (`D_8012765C`).
- `tools/obj_fit.py --apply` skips junk of 0x10 bytes or more; the 0x18-byte pad after this
  TU's vtable was added by hand the same way (`pad/seg2_800B5948`).
