# src/seg2/tu_D9920 — Unk_80113180, a path (polyline or cardinal spline)

## Summary
- Purpose: not a world-object base (pass 4's map guessed so) but a path: `count` points with a
  byte each (`flags`), segment lengths (`segLen`) and lengths up to each point (`cumLen`),
  rebuilt by `func_80111688` after every change. `type` 1 interpolates linearly, 2 with a
  cardinal spline of tension `tension` (-0.25 by default); a `closed` path wraps. A `relative`
  path's points move with its object (`func_80113068`, turned by `func_80111540`). Queries:
  the point at a distance (`func_80111838`), the nearest point (`func_80112818`), a hill climb to
  the nearest point (`func_8011293C`, recursive), the position projected on the path with
  blended direction and flag (`func_80112260`). Edits: grow (`func_80111DE8`), insert
  (`func_80111F74`), remove (`func_80112110`), copy (`func_80112E90`, `func_80112F78`: the same
  code twice). tu_BFF50's class holds an array of them (`Unk_800B8BC8::paths`, 0x30 each);
  tu_D71A0's behaviour follows one; tu_8BA90 (`func_800C3F28`) builds them.
- Data owned: `.rodata` `D_800BBA20` (-1.5, 1, -0.25: no user found) and `D_800BBA2C` (the
  vertical) stay stubs (declared in `tu_D9920.h`); the literals; `pad/` after the last.
- Types: `Unk_80113180` (`include/types/unk_80113180.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80111540` | turns a relative path about the vertical through a point | matching |
| `func_80111688` | rebuilds segment and cumulative lengths | NON_MATCHING tier 3 |
| `func_80111838` | point at a distance, from a segment hint | NON_MATCHING tier 3 |
| `func_80111A50` | point at t of a segment (linear / cardinal) | NON_MATCHING tier 3 |
| `func_80111DE8` | adds n points (copies of the last; reads past the old array: game bug) | NON_MATCHING tier 3 |
| `func_80111F74` | inserts a midpoint after index | NON_MATCHING tier 2 |
| `func_80112110` | removes n points | NON_MATCHING tier 2 |
| `func_80112260` | projects a position on the path | NON_MATCHING tier 3 |
| `func_80112654` | direction at a point (mean of its segments) | NON_MATCHING tier 3 |
| `func_80112818` | nearest point (inlines `func_80112BE0`) | NON_MATCHING tier 3 |
| `func_8011293C` | nearest point by hill climbing | NON_MATCHING tier 3 |
| `func_80112AE4` | direction of a segment | NON_MATCHING tier 2 |
| `func_80112B78`, `func_80112B88` | set / get a point's flag | matching |
| `func_80112B9C` | sets a point | matching |
| `func_80112BE0` | gets a point (clamped) | NON_MATCHING tier 2 |
| `func_80112C74` | length up to a point | NON_MATCHING tier 2 |
| `func_80112CA4` | grows by n if n | matching |
| `func_80112CC4`, `func_80112CD0` | tension get / set | matching |
| `func_80112CEC` | makes points relative to an origin (or absolute) | matching |
| `func_80112DA0` | total length | matching |
| `func_80112DE8` | point at a distance into a segment | matching |
| `func_80112E90`, `func_80112F78` | copy from another path | matching |
| `func_80113060` | nothing | matching |
| `func_80113068` | moves a relative path | matching |
| `_._12Unk_80113180` | destructor | matching (`.set` alias) |
| `__12Unk_80113180` | constructor | matching (asm label) |

## Open questions
- `func_80111DE8` reads `points[count - 1]` after `count` has grown past the old array.
- tu_D71A0's flag loop passes the current segment, not the passed one (game bug).

## Reported to the coordinator
- Renames (auto): `_._12Unk_80113180 -> _._12Unk_80113180`, `__12Unk_80113180 -> __12Unk_80113180`.
- Pass map: tu_D9920 is the path class, not the world-object base.
