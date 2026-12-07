# src/seg3/tu_FF430 — Unk_8012A7B8, the sound menu's sliders

## Summary
- Purpose: tu_FE010's slider (`Unk_80129F60`) as the sound menu's "SDSE" and "SDM" items
  (0x190 bytes, made by the UI hub's `func_800DF36C`). Drawing (slot 27) places them on the
  skeleton root of the "SDRD" element (the tu_B1680 placement: rotation, root scaled by the
  model's `unk40`, z + 0.1) and, for "SDM", draws "BACK" at (-1, -5.3) there. Action 3 sets
  `step` +1, action 1 -1; while it moves, every update sends event 0x5D (up) or 0x5E (down)
  with the value (slot 26). Actions 2, 4, 5 and 7 stop it and call the sound player's
  `func_8004CE60`; focus on/off send events 0x7A/0x7B.
- Strings: "NULL", "SDSE", "SDM", "SDRD", "BACK" (stubs while slot 27 is parked).
- Data owned: `.rodata` "NULL", slot 27's literals, the vtable `_vt.12Unk_8012A7B8` (stub).
- Types: `include/types/unk_8012A7B8.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80137100` | slot 27: placement on "SDRD", "BACK", the slider's draw | vtable | NON_MATCHING tier 1 (s0/s1) | |
| `func_8013734C`, `func_8013739C` | slots 61, 60: focus off/on, events 0x7B/0x7A | vtable | matching | |
| `func_801373E8`, `func_80137420`, `func_80137448`, `func_80137474` | slots 64, 66, 69, 67: stop | vtable | matching | |
| `func_80137410`, `func_801374A0` | slots 63, 65: step +1 / -1 | vtable | matching | |
| `_._12Unk_8012A7B8` | destructor | vtable | NON_MATCHING tier 1: needs atlas names | `_._12Unk_8012A7B8` |
| `__12Unk_8012A7B8` | constructor | `func_800DF36C` | NON_MATCHING tier 1: needs the vtable's name | `__12Unk_8012A7B8` |
| `func_80137508`, `func_80137524`, `func_801375BC` | slots 24, 26 (reports the value), 57 | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_8012A7B8 -> _._12Unk_8012A7B8`, `__12Unk_8012A7B8 -> __12Unk_8012A7B8`,
  `_vt.12Unk_8012A7B8 -> _vt.12Unk_8012A7B8` (auto).
