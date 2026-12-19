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
- Data owned: `.rodata` `D_800BBA20` (-1.5, 1, -0.25: nothing refers to it), an initialiser in an unused inline function; then the literals, the first
  one `rotateAbout`'s axis (0, 0, 1), an initialiser; `pad/` after the last.
- Types: `Path` (`include/types/path.h`).
- Versions: identical.

## Structure
Built `-O3` (pass 14), all 29 match: the large functions (`rotateAbout` to `climbToNearestNode`) in place, then the tail
reversed, the constructor written first. `getNodeDirection` inlines `getSegmentDirection`, `findNearestNode` `getNode`,
`copy` `assign`. Vector helpers inlined from pointers give the addresses in registers.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `rotateAbout__4PathP5Vec3ff` | turns a relative path about the vertical through a point | matching |
| `updateLengths__4Path` | rebuilds segment and cumulative lengths | matching |
| `getPointAt__4PathfP5Vec3fUl` | point at a distance, from a segment hint | matching |
| `interpolate__4PathUlfP5Vec3f` | point at t of a segment (linear / cardinal) | matching |
| `addNodes__4PathUl` | adds n points (copies of the last; reads past the old array: game bug) | matching |
| `insertNode__4PathUl` | inserts a midpoint after index | matching |
| `removeNodes__4PathUlUl` | removes n points | matching |
| `project__4PathPUcG5Vec3fP5Vec3fT3Pf` | projects a position on the path | matching |
| `getNodeDirection__4PathUcP5Vec3f` | direction at a point (mean of its segments) | matching |
| `findNearestNode__4PathP5Vec3f` | nearest point (inlines `getNode__4PathUlP5Vec3f`) | matching |
| `climbToNearestNode__4PathUcP5Vec3f` | nearest point by hill climbing | matching |
| `getSegmentDirection__4PathUcP5Vec3f` | direction of a segment | matching |
| `setNodeFlag__4PathUlUc`, `getNodeFlag__4PathUl` | set / get a point's flag | matching |
| `setNode__4PathUlP5Vec3f` | sets a point | matching |
| `getNode__4PathUlP5Vec3f` | gets a point (clamped) | matching |
| `getNodeDistance__4PathUlPf` | length up to a point, 0 past the end | matching |
| `grow__4PathUl` | grows by n if n | matching |
| `getTension__4Path`, `setTension__4Pathf` | tension get / set | matching |
| `setRelative__4PathP5Vec3fl` | makes points relative to an origin (or absolute) | matching |
| `getLength__4Path` | total length | matching |
| `getPointInSegment__4PathUlfP5Vec3f` | point at a distance into a segment | matching |
| `copy__4PathP4Path`, `assign__4PathP4Path` | copy from another path | matching |
| `func_80113060` | nothing | matching |
| `translate__4PathP5Vec3f` | moves a relative path | matching |
| `_._4Path` | destructor | matching |
| `__4Path` | constructor | matching |

## Open questions
- `addNodes__4PathUl` reads `points[count - 1]` after `count` has grown past the old array.
- strict_path_motion's flag loop passes the current segment, not the passed one (game bug).

## Reported to the coordinator
- Renames (auto): `_._4Path -> _._4Path`, `__4Path -> __4Path`.
- Pass map: path is the path class, not the world-object base.
