# src/seg2/gol_world_entity — GolWorldEntity

## Summary
- Purpose: `GolWorldEntity` (Lego Racers name, tentative; paperboy-n64
  `src/gol_world_entity.cpp`), the base of every placed object: position, bounding radius
  (`halfExtent`, negative = recompute through `vfunc1`) with x-extent bounds, velocity, a target
  point; 19 virtuals (sphere tests, frustum test via `Frustum_TestSphere`, integration, local/world
  transforms that subclasses with an orientation override).
- Data owned: `.rodata` `_vt.14GolWorldEntity`, then three literals (`1.0f`, `1.0f`,
  `9.999999934e+36f`, scope `literal`), then junk (`pad/seg2_800BD25C`).
- Types: `GolWorldEntity`, `GolWorldEntity_FrustumResult` in `include/types/gol_world_entity.h`.
- Versions: identical.
- Emission: the vtable precedes the literals, so every literal-using body is deferred. The
  first four virtuals (`vfunc9`, `vfunc11`, `vfunc10`, `vfunc19`) are ordinary definitions;
  the rest are `inline` definitions written in reverse ROM order (they emit after the vtable,
  reversed). paperboy-n64 kept the vtable and `vfunc1` as asm instead.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `isTranslucent__14GolWorldEntity`…`draw__14GolWorldEntityP15GolRenderDevice` | `vfunc9`…`vfunc8`: defaults (identity transforms, offsets by `pos`) | vtable | matching | |
| `setTarget__14GolWorldEntityP5Vec3f` | sets `target` | many seg2 TUs | matching | |
| `setRadius__14GolWorldEntityf` | sets `halfExtent` and the x bounds | | matching | |
| `placeAt__14GolWorldEntityP5Vec3f` | sets `pos` and the x bounds | | matching | |
| `getTarget__14GolWorldEntityP5Vec3f` | gets `target` | | matching | |
| `getRadius__14GolWorldEntity` | radius (recomputed when negative) | | matching | |
| `computeBounds__14GolWorldEntity` | `vfunc1`: resets radius and position | vtable | matching | |
| `getCenter__14GolWorldEntityP5Vec3f` | gets `pos` (after recomputing the radius) | | matching | |
| `setPosition__14GolWorldEntityP5Vec3f`, `getPosition__14GolWorldEntityP5Vec3f` | `vfunc3`/`vfunc2`: set/get position | vtable | matching | |
| `overlaps__14GolWorldEntityP14GolWorldEntity` | `vfunc7`: sphere–sphere overlap | vtable | matching | |
| `distanceSq__14GolWorldEntityP5Vec3f` | squared distance to a point | | matching | |
| `testFrustum__14GolWorldEntityP11FrustumDataP28GolWorldEntity_FrustumResult` | `vfunc6`: frustum test | vtable | matching | |
| `integrate__14GolWorldEntityf`, `update__14GolWorldEntityl` | `vfunc5`/`vfunc4`: integrate by `dt` / by whole steps | vtable | matching | |
| `__14GolWorldEntity` | constructor | subclasses | matching | |
| `getMaxX__14GolWorldEntity`, `getMinX__14GolWorldEntity` | max/min x bound | | matching | |
| `setVelocity__14GolWorldEntityP5Vec3f`, `getVelocity__14GolWorldEntityP5Vec3f` | set/get velocity | | matching | |
