# src/seg3/tu_FE470 — Unk_8012A208, scrolling text lines

## Summary
- Purpose: a menu item (tu_AFA30's `Unk_800B7570`, 0x198 bytes, made by the UI hub's
  `func_800DF58C`) whose properties block (type 6, `Unk_800F1B78_Props6`) holds lines of text
  (0x20 bytes each) and their count: the credits-style scroller. Focus (slot 60) starts the
  lines at -10 with a line height of 1.2 and sends event 0x7A; every update (slot 26) moves them
  up by dt / 1000; once the last has passed (`end` = count * 1.2 + 12) they start again at -12 and
  the hub gets action 0 (`func_800DD8D8(0)`). Drawing (slot 27) shows the lines between heights
  -8 and 12 at scale 0.8, fading those within 1 of either edge (render device vfunc46/47).
- Strings: "NULL" (unreferenced; stays a stub).
- Data owned: `.rodata` "NULL", the literals of slots 27, 60 and 26, the vtable `_vt.12Unk_8012A208`
  (stub, after `.align 3`: the 1.0f before it ends on a 4-byte boundary). The junk after the
  last literal (-12.0f) is `pad/seg3_8012A48C` (us 0xFFFFFFFF, pal 0).
- Types: `include/types/unk_8012A208.h`.
- Emission: slot 60's literals come after the vtable, so the vtable stub sits before slot 60.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80136140` | slot 27: draws the visible lines with fading | vtable | matching | |
| `func_80136318`, `func_80136320`, `func_80136328`, `func_80136330` | slots 65, 63 (`return 1`), 62, 61 (empty) | vtable | matching | |
| `func_80136338` | slot 60: starts the scroll, event 0x7A | vtable | matching | |
| `_._12Unk_8012A208` | destructor | vtable | NON_MATCHING tier 1: needs its atlas name | `_._12Unk_8012A208` |
| `__12Unk_8012A208` | constructor | `func_800DF58C` | NON_MATCHING tier 1: needs the vtable's name | `__12Unk_8012A208` |
| `func_80136430` | slot 24: the base's | vtable | matching | |
| `func_8013644C` | slot 26: the model's vfunc3, scrolls, wraps | vtable | matching | |
| `func_801364DC` | slot 57: the base's | vtable | matching | |
| `func_801364F8`..`func_80136540` | slots 74..64: empty or `return 1` | vtable | matching | |

## Open questions
- `Unk_800F1B78_Props6::entries` are text lines (`char[0x20]`); the struct still calls them
  `Unk_800F1B78_Props6_Entry` with a `u8 unk0`, and `unk54` (their count) is read as unsigned.

## Reported to the coordinator
- Renames: `_._12Unk_8012A208 -> _._12Unk_8012A208`, `__12Unk_8012A208 -> __12Unk_8012A208`,
  `_vt.12Unk_8012A208 -> _vt.12Unk_8012A208` (auto).
- Layout: `Unk_800F1B78_Props6::entries` as `char lines[0x8C][0x20]`, `unk54` as `u32 lineCount`
  (this TU's draw and focus code).
