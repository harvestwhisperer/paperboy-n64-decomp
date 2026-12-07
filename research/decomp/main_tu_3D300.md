# src/main/tu_3D300 — Unk_8003C700, the sound listener's constructor

## Summary
- Purpose: the constructor of the 0x50-byte listener the sound player allocates
  (`Unk_80003E38::vfunc9`, seg3 `__12Unk_801299F0`): position and velocity zero, three
  orientation axes (1,0,0), (0,0,1), (0,1,0), speed of sound 343.0 and its half 171.5 (the
  Doppler clamp, `tu_3D640`), `unk44 = 1`.
- Data owned: `.rodata` the literals `1.0f`, `343.0f`, `171.5f` (scope `literal`), then junk
  (`pad/main_80003B9C`).
- Types: `Unk_8003C700` in `include/types/unk_80003BF8.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `__12Unk_8003C700` | constructor | `Unk_80003E38::vfunc9`, seg3 `__12Unk_801299F0` | matching | (class: listener, tentative) |

## Open questions
- `unk18`/`unk24`/`unk30`: which axis is which. The pan in `tu_3D640` takes the dot product of
  the source direction with `unk30`.
