# src/main/gol_camera_base — GolCameraBase

## Summary
- Purpose: `GolCameraBase` (Lego Racers name, tentative; paperboy-n64
  `src/gol_camera_base.cpp`), the camera: a transform node, field of view, aspect, near/far
  clip, a tracked `SceneTarget`, viewport, and a view frustum (`FrustumData`: eye, near and far
  corners, six planes) that `buildFrustum__13GolCameraBasePf`/`buildWindowFrustum__13GolCameraBasePf` build; `vfunc10` (`testSphere__13GolCameraBasePffT1`)
  tests a sphere against it (`Frustum_TestSphere`); look-at and projection setters.
- Data owned: `.rodata` `0.008726646f` (π/360, degrees → half-angle radians), the vtable,
  then four literals (`40.0f`, `1.3333334f`, `2.0f`, `200.0f`: the constructor's defaults),
  all `literal`; then junk (`pad/main_80001138`).
- Types: `GolCameraBase`, `SceneTarget`, `WorldNode`, `Viewport`, `FrustumNearData`,
  `FrustumData` in `include/types/gol_camera_base.h`. The header's `extern "C"`
  `Frustum_TestSphere` moved to `src/main/gdb_vertex_array.h` (one signature for its three callers).
- Uses `__sinf`/`__cosf` (declared in `include/ultra_gu.h`) and `vec3_normalize` (normalize).
- Versions: identical.
- Emission: paperboy-n64's arrangement (ten ordinary bodies, the destructor, then `inline`
  definitions in reverse ROM order) matches the whole TU.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `buildFrustum__13GolCameraBasePf`, `buildWindowFrustum__13GolCameraBasePf` | build the frustum corners and planes (two projection variants) | | matching | |
| `testSphere__13GolCameraBasePffT1` | `vfunc10`: sphere-vs-frustum test | vtable | matching | |
| `snapToTarget__13GolCameraBase` | recomputes the projection from the flags | | matching | |
| `clearTarget__13GolCameraBase`…`lookAt__13GolCameraBasePfN21` | setters: target, fov, projection parameters, look-at | | matching | |
| `worldToScreen__13GolCameraBasePfT1` | `vfunc9`: transforms a point by the node | vtable | matching | |
| `_._13GolCameraBase`, `__13GolCameraBase` | destructor, constructor | | matching | |
| `getTargetNode__13GolCameraBase`…`transformPoint__13GolCameraBasePfT1` | accessors | | matching | |
