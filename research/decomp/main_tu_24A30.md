# src/main/tu_24A30 — GolModelEntity, a world entity drawn with a model

## Summary
- Purpose: `GolModelEntity` (Lego Racers name, tentative): a `GolOrientedEntity` with a scale,
  flags, yaw/pitch spin (rates as u16 angles, velocities as 16.16-ish ints), a model
  (`GolModelBase`) and an override model, and the model's switch distance. Draws itself through
  the render device (`vfunc8` picks the plain, rotated or yaw/pitch draw), keeps its bounding
  sphere from the model's, tests it against the camera frustum (`func_80029480`). Ported from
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
| `func_80023E30` | `vfunc9`: any material with flags 0x1100 (transparent) | vtable | matching | |
| `func_80023EA8`…`func_80023FB0` | set/get yaw and pitch velocity and angle | | matching | |
| `func_80023FD0`, `func_80024028` | `vfunc11`/`vfunc10`: forward to the model | vtable | matching | |
| `func_80024090` | `vfunc8`: draw through the render device | vtable | matching | |
| `func_8002414C` | bounding sphere of model i | | matching | |
| `func_800241D4` | `vfunc4`: move by velocity, spin | vtable | matching | |
| `func_800242D4` | `vfunc20`: update the bounding sphere from model i | vtable | matching | |
| `func_800243A4` | `vfunc1` | vtable | matching | |
| `func_800243D0` | matrix scaled by the model's scale | | matching | |
| `func_80024408`, `func_80024410` | `vfunc24`, `vfunc23`: empty, 0 | vtable | matching | |
| `func_80024418`, `func_8002453C` | `vfunc6`: frustum test; model-level choice | vtable | matching | |
| `func_80024648`, `func_80024664`, `func_800246C8` | add model by distance, `vfunc22` reset, `vfunc21` set model | | matching | |
| `__14GolModelEntity` | constructor | | matching | |
| `func_800247DC` | 3x4 scaled transform | | matching | |
| `func_800248BC`…`func_80024A78` | flag and field accessors | | matching | |

## Reported to the coordinator
- `GolWorldEntity::vfunc8`'s `SceneRenderer*` is a `GolRenderDevice*` (W5's header); the
  render device's `vfunc35`/`vfunc41`/`vfunc43` take the entity (`GolModelEntity*`/
  `GolWorldEntity*`), not `UNK`/`Mover*` (W3's header). Cast locally in `vfunc8`.
- `GolWorldEntity::vfunc6`'s first parameter is a `FrustumData*` (it goes to `func_80029480`;
  its first three floats, the eye position, give the distance). Cast locally.
