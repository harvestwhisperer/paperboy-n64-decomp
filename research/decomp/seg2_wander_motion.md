# src/seg2/wander_motion — WanderMotion, the circling behaviour

## Summary
- Purpose: an `MotionState` (kind 0x30) that circles its object about a centre: vfunc3 takes
  the object's orientation (`up` 0x70, `side` 0x7C = dir x up), speed (key 0x32), height (key
  0x28), turn rate (key 0x33 in sixteenths of pi, else 2 pi) and centre (its first sphere,
  `getRegion__10GameObjectl(unk10C or 0)`, with that sphere's radius; else its home position, radius 20).
- Data owned: `.rodata` the literals (a pooled `(0, 0, 1)` after `begin`'s), `_vt.12WanderMotion` (vtable, compiled).
- Types: `WanderMotion` (`include/types/wander_motion.h`): 0x1C `turn` (f32), 0x28 `wobble` (`u16`: `lhu`/`sh`), 0x2C `returning`.
- Built `-O3`: `begin` and `update` in place, destructor and constructor in the tail.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `begin__12WanderMotion` | vfunc3: takes centre, speed, rate | vtable | matching | |
| `update__12WanderMotionl` | vfunc4: wanders: the heading turns by a random walk (`wobble`, `rand`), `height` above the ground; on ground steeper than 45 degrees it backs off and turns round; eases toward key 0x32's speed (rate key 0x3D, else 5) on the ground, falls otherwise; beyond `radius` from the centre it turns back (`returning`) until it faces it within 22.5 degrees (`gAcosTable`) | vtable | matching | |
| `_._12WanderMotion` | destructor | | matching | `_._12WanderMotion` |
| `__12WanderMotion` | constructor (kind 0x30) | motion_state_factory | matching | `__12WanderMotion` |
