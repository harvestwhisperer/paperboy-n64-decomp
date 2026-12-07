# src/seg2/tu_ED9F0 — Particle

## Summary
- Purpose: `Particle` (paperboy-n64 `src/util/particle.cpp`; behaviour name, tentative), a
  `GolWorldEntity` with four extra words; one integration step under a constant acceleration.
- Data owned: `.rodata` `D_800BD550`, the `0.5f` literal (scope `literal`), then junk
  (`pad/seg2_800BD554`).
- Types: `Particle` in `include/types/util/particle.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `step__8ParticlefP5Vec3f` | `pos += vel*dt + dt/2 * accel*dt; vel += accel*dt` | | matching | |
| `__8Particle` | constructor | | matching | |
