# src/seg2/tu_98F50 — Unk_800B4F90, the paperboy's bike

## Summary
- Purpose: `Unk_800B4F90 : Unk_800B4B20` (0x464 bytes, one instance `D_8012765C`, set by the
  constructor `__12Unk_800B4F90` and cleared by the destructor): the bike the rider's input
  handler drives. Slot 60 (`func_800D268C`) is its physics step (with `func_800D11D0`,
  `func_800D1F6C`); slots 63..78 set four steering inputs (0x420..0x42C) to 0/±1; `gear`
  (0x2B4) selects a row of the handling table `D_80127540` (`func_800D0B70`: speeds, angles in
  degrees converted to radians, and the camera's view angle), `func_800D35B8`/`func_800D3638`
  map an 8-step selector (0x2B8; `func_800D3638` cycles it, skipped in game modes 18 and 27,
  and reports it through `func_800CEA3C`) onto gears 0,1,2,3,4,3,2,1; a damped spring at
  0x2C4..0x2D4 (`func_800D3138`); `func_800D2DF4` pushes it out of another object's radius;
  `func_800D33CC` (free function) drops a point onto the ground with `func_800EFC40`;
  `func_800D3314` (free) is the law-of-cosines angle through main's acos table `D_8006C5F0`.
- Strings: none. Data owned: `.rodata` literals, the constants (0,0,1) `D_800B4E0C` and
  (0,0,-1) `D_800B4F84`, the vtable `_vt.12Unk_800B4F90` (asm stub; the class header is `#pragma
  interface`, so the compiler does not emit it while bodies are parked), two jump tables, then
  linker junk (`D_800B5288` stub). `.data` `D_80127540` (7 rows of 9 floats), `D_8012763C`
  (set by `func_800D33BC`), `D_80127640`..`D_80127658`, `D_8012765C`.
- Types: `Unk_800B4F90`, `Unk_800B4F90_Params` (`include/types/unk_800B4F90.h`); the members
  at 0x2DC/0x348/0x3B4 are tu_B78F0's `Unk_800EFEBC` (stand-in header `unk_800EFEBC.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800D0B70` | apply a gear's handling row | NON_MATCHING tier 1 |
| `__12Unk_800B4F90` | constructor | NON_MATCHING tier 2 |
| `func_800D0F74` | follow `unk1E0` (reads the player's 0x494, 0x234) | asm |
| `func_800D11D0`, `func_800D1F6C`, `func_800D268C` | physics (815/476/507 lines) | asm |
| `func_800D1DE8` | heading and side vectors from the target | matching |
| `func_800D2DF4` | push out of another object | matching |
| `func_800D2F30`..`func_800D2FE0` | `vfunc78`..`vfunc63`: steering inputs | matching |
| `func_800D2FF0` | `vfunc32`: set position, update the camera | matching |
| `func_800D30E8` | `vfunc27` (needs `Unk_800B8BC8::unk5C`'s class: vptr at 4, slot 4) | asm |
| `func_800D3138` | damped spring step | matching |
| `func_800D3198` | `unk2B0` from the slope, clamped | matching |
| `func_800D3224` | find the player's object 3 (`func_800FF28C`), register with `D_80129040` | asm |
| `func_800D32F0` | `unk70->unk64` is 6 or 20 | asm |
| `func_800D3314` | law-of-cosines angle (free) | NON_MATCHING tier 1 |
| `func_800D33BC` | `D_8012763C = 1` | matching |
| `func_800D33CC` | drop onto the ground (free) | matching |
| `func_800D3474` | `vfunc61`: turn inputs | matching |
| `func_800D3490`, `func_800D34E4` | offset to the followed object / follow it | matching |
| `func_800D351C` | `vfunc62`: set the camera, move to it | matching |
| `_._12Unk_800B4F90` | destructor | matching (alias) |
| `func_800D35B8`, `func_800D3638` | selector to gear | matching |
| `func_800D3714`..`func_800D37D8` | accessors; `func_800D37D8` returns `D_8012765C` (free) | matching |

## Open questions
- The asm functions need: `Unk_800BA688` (the player) as an `Unk_800B9300` with fields 0x234 and
  0x494; `Unk_800B8BC8::unk5C`/`unk70`'s classes; `D_80129040`'s class (tu_D6330) and
  `func_800EF3F4` (tu_B4920).
- Pass 4 left the three physics functions as asm (not drafted).

## Reported to the coordinator
- Renames: `_._12Unk_800B4F90 -> _._12Unk_800B4F90`, `_vt.12Unk_800B4F90 -> _vt.12Unk_800B4F90` (auto),
  optionally `__12Unk_800B4F90 -> __12Unk_800B4F90`.
