# src/seg2/gol_entity_group — GolEntityGroup, a group of world entities

## Summary
- Purpose: `GolEntityGroup`, a `GolWorldEntity` that holds an array of child entities
  (`children`, `count` of `capacity`) and moves as one: `vfunc1` puts its position at the
  children's centre (relative to the first child) and its radius around all of them; moves
  (`vfunc3`, `vfunc4` with the group's velocity), drawing (`vfunc8`), `vfunc10`, `vfunc11`,
  `vfunc16` and `vfunc19` go to every child; the queries (`vfunc2`, `vfunc12`…`vfunc15`,
  `vfunc17`, `vfunc18`) to the first. `invCount` caches 1/count for the centre. The array comes
  from the heap `gEntityGroupHeapId` selects (`EntityGroup_SetHeapId` sets it; -1 = the default), the same
  per-TU heap id pattern as `gol_bounding_volume`'s `gBoundingVolumeHeapId`.
- Strings: `""` (assert after a failed `new[]`).
- Data owned: `.rodata` `""`, `-1.0f`, `_vt.14GolEntityGroup`, then four literals (`-1.0f`, `1.0f`,
  `-1.0f`, `-1.0f`, scope `literal`); `.data` `gEntityGroupHeapId` (`-1`), then the linker's padding.
- Types: `GolEntityGroup` in `include/types/gol_entity_group.h`.
- Versions: identical.
- Emission: the vtable sits between `vfunc4`'s literal and `vfunc3`'s, so the bodies from
  `vfunc3` (`setPosition__14GolEntityGroupP5Vec3f`) on are `inline`, defined first in reverse ROM order; `vfunc1` is
  declared first so it is the key function. The vector arithmetic goes through `static inline`
  helpers (scale, add, distance), which give the ROM's register copies of the vector addresses.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `computeBounds__14GolEntityGroup` | `vfunc1`: centre and radius from the children | vtable | matching | |
| `update__14GolEntityGroupl` | `vfunc4`: step every child, add the group's velocity × steps | vtable | matching | |
| `EntityGroup_SetHeapId` | sets the allocation heap (`gEntityGroupHeapId`) | | matching | |
| `restoreColors__14GolEntityGroup`…`draw__14GolEntityGroupP15GolRenderDevice` | `vfunc11`, `vfunc10`, `vfunc18`, `vfunc19`, `vfunc17`, `vfunc16`, `vfunc2`, `vfunc3`, `vfunc15`…`vfunc12`, `vfunc8`: to every child / to the first | vtable | matching | |
| `addChild__14GolEntityGroupP14GolWorldEntity` | adds a child (updates `invCount`) | | matching | |
| `freeChildren__14GolEntityGroup`, `allocChildren__14GolEntityGroupUl` | frees / allocates the child array | destructor | matching | |
| `_._14GolEntityGroup`, `__14GolEntityGroup` | destructor, constructor | | matching | |
| `getChild__14GolEntityGroupUl`…`hasChildren__14GolEntityGroup` | child `i`, count, capacity, has an array | | matching | |

## Open questions
- No constructor call to `__14GolEntityGroup` in the ROM outside this TU's vtable users: the class
  may be built by code still in asm under another name, or unused.
