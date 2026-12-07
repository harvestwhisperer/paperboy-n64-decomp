# src/seg2/falling_motion — FallingMotion, the fly behaviour

## Summary
- Purpose: an `MotionState` (kind 0x39) whose object flies under `gravity` (key 0x34, else
  -16; divided by 3 while `gCheatCodes`'s word 0x254 is set): a ray from the old to the new
  position (`WorldCollision::rayCast__14WorldCollisionP5Vec3fT1P11GolTriangleT1T1Pl`) that hits a surface it moves into puts it at the hit
  and reflects the velocity at a quarter; it turns about its direction by half the distance
  flown (0.3 of that with flags bit 9); a hit with normal z > 0.75 sends key 0x88. `effect`
  (key 0x42): >= 0 a player effect each frame, < 0 one of the object's own every other frame
  (`gFallingEffectFrame` counts the frames), -0x7F none.
- Data owned: `.rodata` vfunc4's literals, `_vt.13FallingMotion` (vtable), then vfunc3's literals (vfunc3
  is an inline tail emitted by `#pragma implementation`); `.data` `gFallingEffectFrame` (the counter; a
  stub while vfunc4 is asm).
- Types: `FallingMotion` (`include/types/falling_motion.h`, `#pragma interface`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__13FallingMotionl` | vfunc4: flies | vtable | NON_MATCHING tier 3 (0x4E8 vs 0x4FC) | |
| `_._13FallingMotion` | destructor | | matching (`.set` alias) | `_._13FallingMotion` |
| `__13FallingMotion` | constructor (kind 0x39) | motion_state_factory | matching (asm label) | `__13FallingMotion` |
| `begin__13FallingMotion` | vfunc3: gravity, effect, clears the probe | vtable | matching (inline tail) | |

## Reported to the coordinator
- Renames (auto): `_vt.13FallingMotion -> _vt.13FallingMotion`, `_._13FallingMotion -> _._13FallingMotion`,
  `__13FallingMotion -> __13FallingMotion`.
- Field needed: `Unk_80128620` (game.h) word at 0x254 (a flag: gravity / 3). vfunc3 reads it
  through a file-local accessor until the struct has it.
- Borrowed `WorldCollision` (G): `rayCast__14WorldCollisionP5Vec3fT1P11GolTriangleT1T1Pl` (the ray cast).
