# src/seg2/path — Path, a path (polyline or cardinal spline)

## Summary
- Purpose: not a world-object base (pass 4's map guessed so) but a path: `count` points with a
  byte each (`flags`), segment lengths (`segLen`) and lengths up to each point (`cumLen`),
  rebuilt by `updateLengths__4Path` after every change. `type` 1 interpolates linearly, 2 with a
  cardinal spline of tension `tension` (-0.25 by default); a `closed` path wraps. A `relative`
  path's points move with its object (`translate__4PathP5Vec3f`, turned by `rotateAbout__4PathP5Vec3ff`). Queries:
  the point at a distance (`getPointAt__4PathfP5Vec3fUl`), the nearest point (`findNearestNode__4PathP5Vec3f`), a hill climb to
  the nearest point (`climbToNearestNode__4PathUcP5Vec3f`, recursive), the position projected on the path with
  blended direction and flag (`project__4PathPUcG5Vec3fP5Vec3fT3Pf`). Edits: grow (`addNodes__4PathUl`), insert
  (`insertNode__4PathUl`), remove (`removeNodes__4PathUlUl`), copy (`copy__4PathP4Path`, `assign__4PathP4Path`: the same
  code twice). game_object's class holds an array of them (`GameObject::paths`, 0x30 each);
  strict_path_motion's behaviour follows one; ldb_reader (`Ldb_ReadPaths`) builds them.
- Data owned: `.rodata` `D_800BBA20` (-1.5, 1, -0.25: no user found) and `gPathUp` (the
  vertical) stay stubs (declared in `path.h`); the literals; `pad/` after the last.
- Types: `Path` (`include/types/path.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `rotateAbout__4PathP5Vec3ff` | turns a relative path about the vertical through a point | matching |
| `updateLengths__4Path` | rebuilds segment and cumulative lengths | NON_MATCHING tier 3 |
| `getPointAt__4PathfP5Vec3fUl` | point at a distance, from a segment hint | NON_MATCHING tier 3 |
| `interpolate__4PathUlfP5Vec3f` | point at t of a segment (linear / cardinal) | NON_MATCHING tier 3 |
| `addNodes__4PathUl` | adds n points (copies of the last; reads past the old array: game bug) | NON_MATCHING tier 3 |
| `insertNode__4PathUl` | inserts a midpoint after index | NON_MATCHING tier 2 |
| `removeNodes__4PathUlUl` | removes n points | NON_MATCHING tier 2 |
| `project__4PathPUcG5Vec3fP5Vec3fT3Pf` | projects a position on the path | NON_MATCHING tier 3 |
| `getNodeDirection__4PathUcP5Vec3f` | direction at a point (mean of its segments) | NON_MATCHING tier 3 |
| `findNearestNode__4PathP5Vec3f` | nearest point (inlines `getNode__4PathUlP5Vec3f`) | NON_MATCHING tier 3 |
| `climbToNearestNode__4PathUcP5Vec3f` | nearest point by hill climbing | NON_MATCHING tier 3 |
| `getSegmentDirection__4PathUcP5Vec3f` | direction of a segment | NON_MATCHING tier 2 |
| `setNodeFlag__4PathUlUc`, `getNodeFlag__4PathUl` | set / get a point's flag | matching |
| `setNode__4PathUlP5Vec3f` | sets a point | matching |
| `getNode__4PathUlP5Vec3f` | gets a point (clamped) | NON_MATCHING tier 2 |
| `getNodeDistance__4PathUlPf` | length up to a point | NON_MATCHING tier 2 |
| `grow__4PathUl` | grows by n if n | matching |
| `getTension__4Path`, `setTension__4Pathf` | tension get / set | matching |
| `setRelative__4PathP5Vec3fl` | makes points relative to an origin (or absolute) | matching |
| `getLength__4Path` | total length | matching |
| `getPointInSegment__4PathUlfP5Vec3f` | point at a distance into a segment | matching |
| `copy__4PathP4Path`, `assign__4PathP4Path` | copy from another path | matching |
| `func_80113060` | nothing | matching |
| `translate__4PathP5Vec3f` | moves a relative path | matching |
| `_._4Path` | destructor | matching (`.set` alias) |
| `__4Path` | constructor | matching (asm label) |

## Open questions
- `addNodes__4PathUl` reads `points[count - 1]` after `count` has grown past the old array.
- strict_path_motion's flag loop passes the current segment, not the passed one (game bug).

## Reported to the coordinator
- Renames (auto): `_._4Path -> _._4Path`, `__4Path -> __4Path`.
- Pass map: path is the path class, not the world-object base.
