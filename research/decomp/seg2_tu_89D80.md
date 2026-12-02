# src/seg2/tu_89D80 — game state 1: the front end (Unk_800B1DD0)

## Summary
- Purpose: black background, "UI.LDB"/".LDF", `Unk_800E4044` (tu_AC370), then the screen
  GameSubContext::unk178 asks for: 1 "TOP", 2/3 "SBTY", 4 "CRED", 5 "LV1" (with the item named
  GameSubContext::unk110), 6 "LIC0", 7 "GMWM", otherwise `D_80127954->func_800E5BB8()`.
- Types: `include/types/unk_800B1DD0.h`. The colour func_800CAAAC takes by value is
  `Unk_800B46D8_Color` (has a constructor: the caller copies it to a temporary).
- Data: "UI" (`D_800B1D70`) is a stub while vfunc3 is asm; an `.align 3` before the vtable
  stub stands for the padding the compiler puts before a vtable.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800C19A0` | `vfunc3` | NON_MATCHING tier 2: levelName's address in a saved register, ldb reloaded |
| `func_800C1D28`, `func_800C1D30` | `vfunc5`, `vfunc6` | matching |
| `func_800C1D4C` | `vfunc4` | matching |
| `_._12Unk_800B1DD0`, `__12Unk_800B1DD0` | destructor, constructor | NON_MATCHING tier 1: match, wait for names |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B1DD0 -> _vt.12Unk_800B1DD0`, `__12Unk_800B1DD0 -> __12Unk_800B1DD0`,
  `_._12Unk_800B1DD0 -> _._12Unk_800B1DD0`.
