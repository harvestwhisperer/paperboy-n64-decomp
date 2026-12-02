# src/seg2/tu_E1CC0 — Unk_800BC810, the effect of Master.EDB type 0x50000

## Summary
- Purpose: shows the model resource (`Unk_800CAA20::model`) its record (`Unk_8011C0CC`)
  names, taken from list 1 of `D_80129590` (`func_8011C6CC`), placed at the owner each update
  (`func_801198E0`: owner slots 30/33, the camera `D_801274A0`, `vec3_normalize`,
  `func_8000E884`); drawn while `enabled` (slots 7/8) if `D_801282B0->unk60` and bit 4 of
  `D_80128FD8`'s 0x94 is clear (records whose unk0 is 0x28 skip that test).
- Data owned: `.rodata` 0x800BC7D0 (a `Vec3f` up vector), the update's literals, the vtable,
  two literals (-1, 1; compiled, scope literal).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801198E0` | slot 3: update and place the model | vtable | asm (not drafted) |  |
| `func_80119E04` | slot 4: draw | vtable | matching |  |
| `func_80119ED4`, `func_80119EDC` | slots 8/7: hide/show (0x28 records reset the model) | vtable | matching |  |
| `func_80119F3C`..`func_80119FC8` | slots 12, 11, 10, 9, 2, 6 | vtable | matching |  |
| destructor, constructor |  | factory | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_800BC810`, `__12Unk_800BC810` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
