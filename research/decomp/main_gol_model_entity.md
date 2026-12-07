# src/main/gol_model_entity — GolModelEntity, a world entity drawn with a model

## Summary
- Purpose: `GolModelEntity` (Lego Racers name, tentative): a `GolOrientedEntity` with a scale,
  flags, yaw/pitch spin (rates as u16 angles, velocities as 16.16-ish ints), a model
  (`GolModelBase`) and an override model, and the model's switch distance. Draws itself through
  the render device (`vfunc8` picks the plain, rotated or yaw/pitch draw), keeps its bounding
  sphere from the model's, tests it against the camera frustum (`Frustum_TestSphere`). Ported from
  paperboy-n64 `src/gol_model_entity.cpp`.
- Data owned: `.rodata` `_vt.14GolModelEntity` (still asm: it lies before the literals, and the
  compiler would emit it after them), then the float literals (scope `literal`).
- Types: `GolModelEntity` (new, `include/types/gol_model_entity.h`, `#pragma interface` so the
  compiler leaves the vtable to the asm). paperboy-n64's `AnimData` is `GolModelBase` (same
  fields at 0x04/0x08/0x24/0x30/0x40, vptr at 0x48, slots 16/17) and `AnimEntry` is
  `GolMaterial`; its `SceneRenderer` is `GolRenderDevice` (vptr at 0x12C, slots 35/41/43).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `isTranslucent__14GolModelEntity` | `vfunc9`: any material with flags 0x1100 (transparent) | vtable | matching | |
| `setPitchSpeed__14GolModelEntityf`…`getYaw__14GolModelEntity` | set/get yaw and pitch velocity and angle | | matching | |
| `restoreColors__14GolModelEntity`, `adjustColors__14GolModelEntityPv` | `vfunc11`/`vfunc10`: forward to the model | vtable | matching | |
| `draw__14GolModelEntityP15GolRenderDevice` | `vfunc8`: draw through the render device | vtable | matching | |
| `getLodBounds__14GolModelEntitylP5Vec3fPf` | bounding sphere of model i | | matching | |
| `update__14GolModelEntityl` | `vfunc4`: move by velocity, spin | vtable | matching | |
| `updateBounds__14GolModelEntityl` | `vfunc20`: update the bounding sphere from model i | vtable | matching | |
| `computeBounds__14GolModelEntity` | `vfunc1` | vtable | matching | |
| `getLodMatrix__14GolModelEntityP5Mat4fl` | matrix scaled by the model's scale | | matching | |
| `poseSkeleton__14GolModelEntityl`, `getSkeleton__14GolModelEntityl` | `vfunc24`, `vfunc23`: empty, 0 | vtable | matching | |
| `testFrustum__14GolModelEntityP11FrustumDataP28GolWorldEntity_FrustumResult`, `selectLod__14GolModelEntityP5Vec3fP28GolWorldEntity_FrustumResult` | `vfunc6`: frustum test; model-level choice | vtable | matching | |
| `addLodModel__14GolModelEntityP12GolModelBasef`, `reset__14GolModelEntity`, `setModel__14GolModelEntityP12GolModelBasef` | add model by distance, `vfunc22` reset, `vfunc21` set model | | matching | |
| `__14GolModelEntity` | constructor | | matching | |
| `getMatrix34Scaled__14GolModelEntityPf` | 3x4 scaled transform | | matching | |
| `func_800248BC`…`hasModel__14GolModelEntity` | flag and field accessors | | matching | |

## Reported to the coordinator
- `GolWorldEntity::vfunc8`'s `SceneRenderer*` is a `GolRenderDevice*` (W5's header); the
  render device's `vfunc35`/`vfunc41`/`vfunc43` take the entity (`GolModelEntity*`/
  `GolWorldEntity*`), not `UNK`/`Mover*` (W3's header). Cast locally in `vfunc8`.
- `GolWorldEntity::vfunc6`'s first parameter is a `FrustumData*` (it goes to `Frustum_TestSphere`;
  its first three floats, the eye position, give the distance). Cast locally.
