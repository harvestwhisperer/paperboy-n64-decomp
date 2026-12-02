# src/seg2/tu_EA5D0 — GolWorldEntity

## Summary
- Purpose: `GolWorldEntity` (Lego Racers name, tentative; paperboy-n64
  `src/gol_world_entity.cpp`), the base of every placed object: position, bounding radius
  (`halfExtent`, negative = recompute through `vfunc1`) with x-extent bounds, velocity, a target
  point; 19 virtuals (sphere tests, frustum test via `func_80029480`, integration, local/world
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
| `func_801221F0`…`func_8012230C` | `vfunc9`…`vfunc8`: defaults (identity transforms, offsets by `pos`) | vtable | matching | |
| `func_80122314` | sets `target` | many seg2 TUs | matching | |
| `func_80122330` | sets `halfExtent` and the x bounds | | matching | |
| `func_80122354` | sets `pos` and the x bounds | | matching | |
| `func_80122390` | gets `target` | | matching | |
| `func_801223AC` | radius (recomputed when negative) | | matching | |
| `func_801223FC` | `vfunc1`: resets radius and position | vtable | matching | |
| `func_80122414` | gets `pos` (after recomputing the radius) | | matching | |
| `func_80122480`, `func_8012249C` | `vfunc3`/`vfunc2`: set/get position | vtable | matching | |
| `func_801224B8` | `vfunc7`: sphere–sphere overlap | vtable | matching | |
| `func_801225B0` | squared distance to a point | | matching | |
| `func_8012263C` | `vfunc6`: frustum test | vtable | matching | |
| `func_801226B4`, `func_8012277C` | `vfunc5`/`vfunc4`: integrate by `dt` / by whole steps | vtable | matching | |
| `__14GolWorldEntity` | constructor | subclasses | matching | |
| `func_8012288C`, `func_801228DC` | max/min x bound | | matching | |
| `func_8012292C`, `func_80122948` | set/get velocity | | matching | |
