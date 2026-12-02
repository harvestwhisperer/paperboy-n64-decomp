# src/seg2/tu_DE960 — Unk_800BC580, a world object of track objects

## Summary
- Purpose: the world object most of seg2's objects are: up to two track objects (`objs`, one
  shown: `obj`), the object description and variant it was loaded from. Collision: bounding
  spheres (entity vfunc7), then oriented boxes (`func_80117844` builds one, `func_80116CD8`
  tests two: the separating-axis test, depth and normal of the smallest face overlap), then
  for objects with a BBB file one box per skeleton part (`func_80116838`).
- Types: `Unk_800BC580`, `Unk_80117844` (box) (`include/types/unk_800BC580.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80116580` | vfunc8: collision with another object | matching |
| `func_80116838` | vfunc9: per-part boxes | NON_MATCHING tier 3 |
| `func_80116CD8` | box-box test | NON_MATCHING tier 3 |
| `func_80117844` | builds a box | matching |
| `func_801178C0` | vfunc7: bounding-sphere test | matching |
| `func_801178F4` | sets every object's material table | matching |
| `func_80117948` | vfunc11: shows objs[i] in place | matching |
| `func_80117A10`..`func_80117A88` | vfunc4, 3, 2, 6 | matching |
| `_._12Unk_800BC580`, `__12Unk_800BC580` | destructor, constructor | matching |
| `func_80117B20` | vfunc10: 0 | matching |

## Reported to the coordinator
- Renames: `_vt.12Unk_800BC580 -> _vt.12Unk_800BC580`, `_._12Unk_800BC580 -> _._12Unk_800BC580`,
  `__12Unk_800BC580 -> __12Unk_800BC580`.
