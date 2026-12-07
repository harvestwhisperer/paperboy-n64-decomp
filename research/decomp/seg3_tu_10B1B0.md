# src/seg3/tu_10B1B0 — a movie event with a position and two vectors (Unk_8012CB30)

## Summary
- Purpose: a `.cdb` event (token 0x37) with a position (token 0x33) and two vectors (token
  0x34; (1, 0, 0) and (0, 0, 1) by default). The movie only starts and stops it and tells the
  listener (slots 7/8); the getters `func_80143198`/`func_801431D0` are for the listener
  (tu_F5C80's player). Same shape as the model event's placement (Unk_8012C830 `pos`, `vecA`,
  `vecB`): possibly a sound or effect placement.
- Data owned: `.rodata` `_vt.12Unk_8012CB30` (the vtable), then two 1.0f literals.
- Types: `Unk_8012CB30` (`include/types/unk_8012CB30.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80142E80` | reads the event | `func_80141EA0` | matching | |
| `func_80142FF4` | `vfunc6`: stop | vtable | matching | |
| `func_80143054` | `vfunc5`: start | vtable | matching | |
| `func_801430B4`, `func_801430E4` | reset the vectors (two copies) | dtor, ctor | matching | |
| `_._12Unk_8012CB30` | destructor | vtable | NON_MATCHING tier 1: matches, needs its name | `_._12Unk_8012CB30` |
| `__12Unk_8012CB30` | constructor | `func_80141EA0` | matching | `__12Unk_8012CB30` |
| `func_80143198`, `func_801431D0` | the vectors, the position | — | matching | |

## Reported to the coordinator
- Renames: `_vt.12Unk_8012CB30 -> _vt.12Unk_8012CB30`, `_._12Unk_8012CB30 -> _._12Unk_8012CB30`,
  `__12Unk_8012CB30 -> __12Unk_8012CB30`.
- TU boundary: the vtable at the head of the `.rodata` piece and the literals after it are
  the class's (ordinary bodies after a stub vtable reproduce the order).
