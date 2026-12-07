# src/seg2/tu_9BBD0 — Unk_800B5308, a free-flying camera driver

## Summary
- Purpose: `Unk_800B5308 : Unk_800B4B20` (0x1E0 bytes, one instance `D_80127660`; constructor
  and destructor set/clear it). Slot 60 (`func_800D37F0(dt, selected)`): smooths the two turn
  inputs from slot 61 (`unk1C4/1C8`, averaged with the previous `unk1CC/1D0`), turns the forward
  vector about up (0,0,1) and about the side vector (`func_8000E884`), clamps the four target
  rates (`unk19C`, `unk1A8`, `unk1A0`, `unk1A4`) to ±`unk1BC`, moves the current rates
  (`unk18C`, `unk198`, `unk190`, `unk194`) and two more (`unk1AC`, `unk1B4`) toward them, then
  moves the position: forward x `unk18C`, flat forward x `unk198`, side x `unk194`, minus
  `unk190` vertically, clamped to ±1023 per axis; when selected, it sets the camera's direction
  (with a ±2.2 x ±1.7 window) and position. Slots 63..78 set a target rate to 0 or ±`unk1BC`
  (the rider input handler's codes 22..37).
- Strings: none. Data owned: `.rodata` the up vector (0,0,1) of slot 60 and its literals, the
  vtable `_vt.12Unk_800B5308` (`_vt.12Unk_800B5308`, compiled; an alias keeps the atlas name);
  `.data` `D_80127660`.
- Types: `Unk_800B5308` (`include/types/unk_800B5308.h`); `Unk_800B4B20`'s 0x18C..0x198 are
  floats (rates).
- Versions: identical.
- Emission: all ordinary, ROM order; the vtable is the last `.rodata`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800D37F0` | `vfunc60`: fly | vtable, `tu_9C470` | NON_MATCHING tier 2 | |
| `func_800D3F48` | `vfunc61`: new turn inputs (keeps the previous) | vtable, `tu_9CD20` | matching | |
| `_._12Unk_800B5308` | destructor | vtable | matching (alias) | `_._12Unk_800B5308` |
| `__12Unk_800B5308` | constructor (asm label) | `tu_86D20` | matching | `__12Unk_800B5308` |
| `func_800D3FCC`..`func_800D4070` | `vfunc78`..`vfunc63`: set a target rate | vtable | matching | |
| `func_800D407C` | returns `D_80127660` (free function) | | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B5308 -> _._12Unk_800B5308`, `_vt.12Unk_800B5308 -> _vt.12Unk_800B5308` (auto),
  optionally `__12Unk_800B5308 -> __12Unk_800B5308`.
