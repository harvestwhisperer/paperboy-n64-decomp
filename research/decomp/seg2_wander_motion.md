# src/seg2/wander_motion — WanderMotion, the circling behaviour

## Summary
- Purpose: an `MotionState` (kind 0x30) that circles its object about a centre: vfunc3 takes
  the object's orientation (`up` 0x70, `side` 0x7C = dir x up), speed (key 0x32), height (key
  0x28), turn rate (key 0x33 in sixteenths of pi, else 2 pi) and centre (its first sphere,
  `getRegion__10GameObjectl(unk10C or 0)`, with that sphere's radius; else its home position, radius 20);
  the update (0x8D4 bytes) is still asm.
- Data owned: `.rodata` the asm functions' literals (`sWanderMotionUp` stub), `_vt.12WanderMotion` (vtable:
  a stub, `_vt.12WanderMotion` set to it, while vfunc3, the key function, is asm).
- Types: `WanderMotion` (`include/types/wander_motion.h`): 0x1C `turn` (f32), 0x28 `wobble`, 0x2C `returning` (pass 8). `sWanderMotionUp` is declared in `src/seg2/wander_motion.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `begin__12WanderMotion` | vfunc3: takes centre, speed, rate | vtable | NON_MATCHING tier 3 (0x1E0 vs 0x1F0) | |
| `update__12WanderMotionl` | vfunc4: wanders: the heading turns by a random walk (`wobble`, `rand`), `height` above the ground; on ground steeper than 45 degrees it backs off and turns round; eases toward key 0x32's speed (rate key 0x3D, else 5) on the ground, falls otherwise; beyond `radius` from the centre it turns back (`returning`) until it faces it within 22.5 degrees (`gAcosTable`) | vtable | NON_MATCHING tier 3 (pass 8) | |
| `_._12WanderMotion` | destructor | | matching (`.set` alias) | `_._12WanderMotion` |
| `__12WanderMotion` | constructor (kind 0x30) | motion_state_factory | matching (asm label) | `__12WanderMotion` |

## Reported to the coordinator
- Renames (auto): `_vt.12WanderMotion -> _vt.12WanderMotion`, `_._12WanderMotion -> _._12WanderMotion`,
  `__12WanderMotion -> __12WanderMotion`.
- Left as asm: `update__12WanderMotionl` (no draft).
- game_object's class (R1): `getRegion__10GameObjectl(index)` returns `&spheres[index]` (0x78, 0x18-byte
  `Region`), `getRegionCount__10GameObject` its byte 0x67.
