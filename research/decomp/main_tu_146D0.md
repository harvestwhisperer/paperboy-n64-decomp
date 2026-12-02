# src/main/tu_146D0 — GolCameraBase

## Summary
- Purpose: `GolCameraBase` (Lego Racers name, tentative; paperboy-n64
  `src/gol_camera_base.cpp`), the camera: a transform node, field of view, aspect, near/far
  clip, a tracked `SceneTarget`, viewport, and a view frustum (`FrustumData`: eye, near and far
  corners, six planes) that `func_80013AD0`/`func_800141D8` build; `vfunc10` (`func_800148C4`)
  tests a sphere against it (`func_80029480`); look-at and projection setters.
- Data owned: `.rodata` `0.008726646f` (π/360, degrees → half-angle radians), the vtable,
  then four literals (`40.0f`, `1.3333334f`, `2.0f`, `200.0f`: the constructor's defaults),
  all `literal`; then junk (`pad/main_80001138`).
- Types: `GolCameraBase`, `SceneTarget`, `WorldNode`, `Viewport`, `FrustumNearData`,
  `FrustumData` in `include/types/gol_camera_base.h`. The header's `extern "C"`
  `func_80029480` moved to `src/main/tu_29ED0.h` (one signature for its three callers).
- Uses `__sinf`/`__cosf` (declared in `include/ultra_gu.h`) and `vec3_normalize` (normalize).
- Versions: identical.
- Emission: paperboy-n64's arrangement (ten ordinary bodies, the destructor, then `inline`
  definitions in reverse ROM order) matches the whole TU.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80013AD0`, `func_800141D8` | build the frustum corners and planes (two projection variants) | | matching | |
| `func_800148C4` | `vfunc10`: sphere-vs-frustum test | vtable | matching | |
| `func_80014BF0` | recomputes the projection from the flags | | matching | |
| `func_80014E40`…`func_80014ED0` | setters: target, fov, projection parameters, look-at | | matching | |
| `func_80014E58` | `vfunc9`: transforms a point by the node | vtable | matching | |
| `_._13GolCameraBase`, `__13GolCameraBase` | destructor, constructor | | matching | |
| `func_80015038`…`func_800154D4` | accessors | | matching | |
