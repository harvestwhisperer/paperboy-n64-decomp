# src/seg2/falling_motion — FallingMotion, the fly behaviour

## Summary
- Purpose: an `MotionState` (kind 0x39) whose object flies under `gravity` (key 0x34, else
  -16; divided by 3 while `gCheatCodes`'s word 0x254 is set): a ray from the old to the new
  position (`WorldCollision::rayCast__14WorldCollisionP5Vec3fT1P11GolTriangleT1T1Pl`) that hits a surface it moves into puts it at the hit
  and reflects the velocity at a quarter; it turns about its direction by half the distance
  flown (0.3 of that with flags bit 9); a hit with normal z > 0.75 sends key 0x88. `effect`
  (key 0x42): >= 0 a player effect each frame, < 0 one of the object's own every other frame
  (`gFallingEffectFrame` counts the frames), -0x7F none.
- Data owned: `.rodata` update's literals, `_vt.13FallingMotion` (vtable), then begin's literals; `.data` `gFallingEffectFrame`.
- Types: `FallingMotion` (`include/types/falling_motion.h`).
- Versions: identical.
- Built `-O3`: `update` in place, the rest in the tail in reverse source order (after the vtable, so are its literals).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__13FallingMotionl` | vfunc4: flies | vtable | matching | |
| `_._13FallingMotion` | destructor | | matching | `_._13FallingMotion` |
| `__13FallingMotion` | constructor (kind 0x39) | motion_state_factory | matching | `__13FallingMotion` |
| `begin__13FallingMotion` | vfunc3: gravity, effect, clears the probe | vtable | matching (inline tail) | |
