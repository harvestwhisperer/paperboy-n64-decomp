# src/seg2/tu_B1CC0 — Unk_800B7DD8, a blinking or scrolling caption

## Summary
- Purpose: a menu item (tu_AFA30's `Unk_800B7570` plus 0x14 bytes; 0x198, made by the UI hub's
  `func_800DF724`) that draws its description's caption (`Unk_800F1B78_Props5::caption` at 0x7C) in
  the description's colour (0..6) and scale (percent, 0xFF = 1.0). With `blinks` it shows for
  `onTime` and hides for `offTime`; with `scrolls` it moves up or down by `scrollStep` between
  `top` and `bottom`, wrapping to `start`; with neither it stands still. After `duration` it
  stops, marks the description hidden (`desc->func_800E7990(1)`) and hides the item; slot 60 starts it
  after `delay`.
- Strings: "NULL" (unreferenced, stays a stub).
- Data owned: `.rodata` "NULL", the literals of `func_800E98E0` (still asm), the vtable
  `_vt.12Unk_800B7DD8` (76 slots). The tutorial texts after the vtable belong to tu_B2220 (its
  `D_80128634` points at them); the `.rodata` cut is wrong there (see seg2_tu_B2220.md).
- Types: `include/types/unk_800B7DD8.h`; its properties block is type 5 (`Unk_800F1B78_Props5`,
  `Unk_800B7DD8_Style` in `unk_800F1B78_props.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800E98E0` | slot 27: draws the caption (blinking, scrolling or still) | vtable | NON_MATCHING tier 2 | |
| `func_800E9A60` | blinks (dt, desc) | slot 26 | matching | |
| `func_800E9B74` | slot 60: delay from the description, event 0x7A | vtable | matching | |
| `_._12Unk_800B7DD8`, `__12Unk_800B7DD8` | destructor, constructor | hub | NON_MATCHING tier 1: needs atlas names | `_._12Unk_800B7DD8`, `__12Unk_800B7DD8` |
| `func_800E9C14` | slot 24: base's | vtable | matching | |
| `func_800E9C30` | scrolls (dt, desc), using the text width (`func_801152C4`) | slot 26 | matching | |
| `func_800E9D00` | slot 26 (dt): model, blink, scroll | vtable | matching | |
| `func_800E9D80` | slot 57: base's, then resets the state (shown) | vtable | matching | |
| `func_800E9DBC` | sets the elapsed time | none in seg2 | matching | |
| `func_800E9DC4`..`func_800E9E2C` | slots 74..61: empty or `return 1` | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B7DD8 -> _._12Unk_800B7DD8`, `__12Unk_800B7DD8 -> __12Unk_800B7DD8`,
  `_vt.12Unk_800B7DD8 -> _vt.12Unk_800B7DD8` (auto).
