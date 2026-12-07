# src/seg2/particle_effect — ParticleEffect, the effect of Master.EDB type 0x30000

## Summary
- Purpose: takes a resource from list 2 of `gEffectResources` (the record `ParticleEffectRecord` names it
  in `unk6C`), steps it (`update__14ParticleSysteml`) and moves it to the owner's position plus an offset
  (`steerTowards__14ParticleSystemlffP5Vec3f`); every record period while `enabled` it calls `emit__14ParticleEffectlP5Vec3fl(0, NULL, -1)`.
  `emitText__14ParticleEffectPCcl` lays out a string one character at a time along the owner's facing
  (`strlen`, owner slot 30, `getAdvance__12TextRendererSc` on `gTextRenderer`) through `emit__14ParticleEffectlP5Vec3fl`.
- Data owned: two literals (1.0, 32.0) in the asm functions, the vtable.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__14ParticleEffectl` | slot 3: update | vtable | NON_MATCHING tier 1: v0/v1 swapped in the offset add |  |
| `emitText__14ParticleEffectPCcl` | lay out a string |  | asm (not drafted) |  |
| `emit__14ParticleEffectlP5Vec3fl` | emit one character |  | asm (not drafted) |  |
| `releaseResource__14ParticleEffect`, `deactivate__14ParticleEffect`, `activate__14ParticleEffect`, `release__14ParticleEffect` | slots 12, 10, 9, 2 | vtable | matching |  |
| `takeResource__14ParticleEffectP12Unk_800CAA20` | slot 11: sets the handle, sets the resource up (`setShapeAndMaterial__14ParticleSystemP11GolMaterialfffffP5Vec3f`) | vtable | NON_MATCHING tier 2: argument load order |  |
| `draw__14ParticleEffect`, `setup__14ParticleEffectlP10GameObjectP12EffectRecord` | slot 4: draw (`draw__14ParticleSystemP15GolRenderDevice`); slot 6: copies the record | vtable | matching |  |
| destructor, constructor |  | factory | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._14ParticleEffect`, `__14ParticleEffect` |
| `disable__14ParticleEffect`..`setWidth__14ParticleEffectf` | slots 8/7, float accessors (unused) |  | matching |  |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
