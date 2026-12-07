# src/seg2/tu_984C0 — Unk_800B4B20, a round object that drives a camera

## Summary
- Purpose: `Unk_800B4B20 : Unk_800B9300` (tu_C2F00's round object, itself on tu_BFF50's
  `Unk_800B8BC8`), 0x1E0 bytes: a camera (`camera`, a `GolCameraBase`, set through slot 62), a
  smoothed position `unk150` and forward vector `unk15C` (`func_800D00E0` blends them toward
  the entity's position and the offsets `unk174`/`unk180` with the factor exp(-dt/1000 *
  unk1D8), summed as a series), the up vector `unk168`, steering state `unk18C..unk1D4` and
  the step `unk1BC` that `func_800D06C4`/`func_800D0698` raise and lower. Slots 63..78 are empty
  here; tu_9CD20's input handler calls them (rider controls), and the subclasses
  `Unk_800B4F90` (tu_98F50, the paperboy's bike, `D_8012765C`) and `Unk_800B5308` (tu_9BBD0,
  `D_80127660`) override them.
- `func_800D0430` sets the view angle `unk1DC` and gives the camera a 4:3 near-plane window
  (`GolCameraBase::vfunc5`) from `GameSubContext::unkBC`; `func_800D0340` places a point
  ahead of the entity at the camera's far distance; `func_800D0594` builds the 3x3 orientation
  (up x forward, -up, forward).
- Strings: none. Data owned: `.rodata` the literals (100, 0.001, 1.0 double, 1/64 ...), the
  vtable `_vt.12Unk_800B4B20` (`_vt.12Unk_800B4B20`, 78 slots), then linker junk
  (`pad/seg2_800B4DD8`).
- Types: `Unk_800B4B20` (`include/types/unk_800B4B20.h`, `#pragma interface`). The base classes
  `Unk_800B8BC8`/`Unk_800B9300` are defined here too (`include/types/unk_800B8BC8.h`,
  `unk_800B9300.h`) for want of their owners' headers: slots and the fields the vehicles read.
- Versions: identical.
- Emission: the ROM has `func_800D00E0`'s literals, then the vtable, then everything else's
  literals: `func_800D00E0` (and `func_800D0338`) are ordinary, every later body is an `inline`
  definition emitted after the vtable (written in reverse ROM order, with `#pragma
  implementation`; checked: all of them match that way). While three bodies are parked the file
  has every body ordinary in ROM order and the vtable as an asm stub (`#pragma interface`,
  no implementation).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800D00E0` | blend position/forward toward targets by exp(-k dt) | tu_98F50, tu_9BBD0 | NON_MATCHING tier 2 | |
| `func_800D0338` | set `unk1D8` (blend rate) | | matching | |
| `func_800D0340` | point ahead at the camera's far distance | | NON_MATCHING tier 1 | |
| `func_800D0430` | set the view angle, the camera window | tu_98F50, tu_9BBD0 | NON_MATCHING tier 1 | |
| `func_800D04D0` | `camera->vfunc9` (project a point) | tu_9C470 | matching | |
| `func_800D0500` | a * b * c (free function) | | matching | |
| `func_800D0514`..`func_800D0574` | set/get `unk180`, `unk174` | tu_98F50 | matching | |
| `func_800D0594` | orientation matrix | tu_9C470 | matching | |
| `func_800D0658`, `func_800D0678` | get up / forward | tu_9C470 | matching | |
| `func_800D0698`, `func_800D06C4` | lower / raise the step `unk1BC` | tu_9CD20 | matching | |
| `func_800D07CC` | reset steering state | here, tu_9C470 | matching | |
| `func_800D0840` | `vfunc62`: set the camera | vtable | matching | |
| `func_800D0848` | `vfunc24`: the base's | vtable | matching | |
| `func_800D0864`, `func_800D086C` | `vfunc61`, `vfunc60`: empty | vtable | matching | |
| `func_800D0874` | `vfunc57`: reset at the rig camera's position | vtable | matching | |
| `_._12Unk_800B4B20` | destructor | vtable, tu_98F50, tu_9BBD0 | matching (alias) | `_._12Unk_800B4B20` |
| `__12Unk_800B4B20` | constructor | tu_98F50, tu_9BBD0 | matching (alias) | `__12Unk_800B4B20` |
| `func_800D0A24`..`func_800D0A50` | get `unk1D8`, set forward, set position | | matching | |
| `func_800D0A70`..`func_800D0AE8` | `vfunc78`..`vfunc63`: empty | vtable | matching | |
| `func_800D0AF0`, `func_800D0AF8` | empty (unreferenced) | | matching | |
| `func_800D0B00`..`func_800D0B50` | set `unk1B8`/`unk1B0` to 0 / ±0.01 | | matching | |
| `func_800D0B60` | get the camera | | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B4B20 -> _._12Unk_800B4B20`, `__12Unk_800B4B20 -> __12Unk_800B4B20`,
  `_vt.12Unk_800B4B20 -> _vt.12Unk_800B4B20` (auto); then drop the aliases at the end of the file.
  The base's destructor `_._12Unk_800B9300` is `_._12Unk_800B9300` (aliased here too).
- Classes owned by others, defined here: `Unk_800B8BC8` (tu_BFF50), `Unk_800B9300` (tu_C2F00);
  `Unk_800D4674` (tu_9C470, mine). See the report for the slot signatures used.
