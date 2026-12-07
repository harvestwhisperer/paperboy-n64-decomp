# src/seg3/tu_FE010 — Unk_80129F60, a slider menu item

## Summary
- Purpose: a menu item (tu_AFA30's `Unk_800B7570`, 0x190 bytes) that is a slider: `value`
  (0..100, 50 at first) moves by `step` every update (`func_80135EA0`, clamped) and poses the
  model at that share of its animation 0x4D (`func_80135CE0`: frame = value / 100 * (length - 1)
  * 33, set with flag 0x10000 on, then `vfunc24(0)`). Focus (slot 60) plays sound 0xEC; the
  caption is drawn at (3, 1.5) in colour 5 and scale 1.1 while focused, colour 1 and 1.0
  otherwise. No factory makes it directly: tu_FF430 and tu_107570 derive from it (their
  actions set `step` to -1/0/+1 and report the value).
- Strings: "NULL" (unreferenced; stays a stub).
- Data owned: `.rodata` "NULL", the literals of `func_80135CE0` and `func_80136034`, the vtable
  `_vt.12Unk_80129F60` (76 slots; stub). The linker's junk after the last literal (1.5f) is
  `pad/seg3_8012A1D4`.
- Types: `include/types/unk_80129F60.h` (`#pragma interface`: the vtable stays a stub).
- Emission: overrides and helpers in ROM order around the vtable stub; the slots after it are
  ordinary bodies (an inline tail in the original).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80135CE0` | steps the value; poses animation 0x4D at value% | slot 26 | matching | |
| `func_80135E84` | the value (u8) | tu_107570, slot 26 | matching | |
| `func_80135E90` | sets the value and `changed` | (none in us) | matching | |
| `func_80135EA0` | value += step, clamped to 0..100 | `func_80135CE0` | matching | |
| `func_80135ED8`, `func_80135EE0`, `func_80135EE8` | slots 62 (empty), 61 (focus off), 60 (focus on, sound 0xEC) | vtable, tu_107570 | matching | |
| `_._12Unk_80129F60` | destructor | derived destructors | NON_MATCHING tier 1: needs its atlas name | `_._12Unk_80129F60` |
| `__12Unk_80129F60` | constructor (value 50) | derived constructors | NON_MATCHING tier 1: needs the vtable's name | `__12Unk_80129F60` |
| `func_80135F88` | slot 24: the base's | vtable, derived | matching | |
| `func_80135FA4` | slot 26: `func_80135CE0`, then the model's vfunc3(dt) | vtable, derived | matching | |
| `func_80135FF0` | slot 57: the base's, then clears flag 0x10000 | vtable, derived | matching | |
| `func_80136034` | slot 27: draws the caption | vtable, derived | matching | |
| `func_801360C4` | the step | | matching | |
| `func_801360D0`..`func_80136128` | slots 74..63: empty or `return 1` | vtable | matching | |
| `func_80136130` | sets the step | | matching | |

## Open questions
- `func_80135CE0` compares the animation index with a local 0 (`s32 first = 0;`): the ROM's
  `slti`/`bnel` needs the comparison against a register at expansion.

## Reported to the coordinator
- Renames: `_._12Unk_80129F60 -> _._12Unk_80129F60`, `__12Unk_80129F60 -> __12Unk_80129F60`,
  `_vt.12Unk_80129F60 -> _vt.12Unk_80129F60` (auto).
