# src/seg2/region — Region, an attachable sphere

## Summary
- Purpose: a sphere (centre, radius) that can be attached (flags bit 0) to a parent object:
  attached, its centre is an offset in the parent entity's frame (GolWorldEntity vfunc14/15
  turn it to and from world space). No vtable.
- Data owned: `.rodata` the 1.0 literal (`D_800BBA90`, scope literal), junk after it
  (`pad/seg2_800BBA94`).
- Built `-O3`, whole: `attachTo` and `contains` in place (both inline `getWorldPos`), the rest the reversed tail.
- Types: `Region`, `Region_Parent` (`include/types/region.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `attachTo__6RegionP10GameObject` | sets the parent, keeping the world centre | matching |
| `contains__6RegionP5Vec3f` | point inside | matching |
| `setWorldPos__6RegionP5Vec3f` | sets the world centre | matching |
| `getWorldPos__6RegionP5Vec3f` | world centre | matching |
| `setAttached__6Regionl` | attach/detach, keeping the world centre | matching |
| `copy__6RegionP6Region`, `copyAttached__6RegionP6Region` | copy from another | matching |
| `release__6Region`, `func_80113968` | empty | matching |
| `_._6Region`, `__6Region` | destructor, constructor | matching (aliases) |

## Open questions
- The parent's class (position at 0, a world object at 0x5C) is unknown.
