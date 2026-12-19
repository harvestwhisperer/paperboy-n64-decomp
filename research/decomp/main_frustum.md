# src/main/frustum — the frustum tests

## Summary
- Purpose: a box and a sphere against the six planes of a camera's `FrustumData`: 0 outside, 1 crossing, 2 inside. Ported from
  paperboy-n64 `src/29ED0.cpp`.
- TU boundary (pass 19): cut from `gdb_vertex_array` without a pad, at a 16-aligned address: `GdbVertexArray::read` stands in place behind
  `Frustum_TestSphere`, which is small enough for an `-O3` tail. Its place among the TUs is all that supports the file's name.
- Data owned: none. Types: `FrustumData` (`include/types/gol_camera_base.h`). Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Frustum_TestBox` | box (min, max) vs frustum planes | | matching | |
| `Frustum_TestSphere` | sphere vs frustum planes | camera, world entity, billboard, model entity | matching | |
