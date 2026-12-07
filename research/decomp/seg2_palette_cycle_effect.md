# src/seg2/palette_cycle_effect — PaletteCycleEffect, the palette-cycling effect (Master.EDB type 0x60000)

## Summary
- Purpose: every `period` (1000 / record rate) time units while `enabled`, moves palette
  entries first+1..last of one of the owner's textures down one place and the first to the end
  (`cycle__18PaletteCycleEffect`: `GolPaletteBase::vfunc1`/`vfunc2` through a 256-colour buffer). The
  texture comes from the owner's texture table (`GolTextureSet::vfunc11`, its first word).
- Data owned: `.rodata` vtable `_vt.18PaletteCycleEffect`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `cycle__18PaletteCycleEffect` | cycle the palette once | slot 3 | matching |  |
| `releaseResource__18PaletteCycleEffect`..`draw__18PaletteCycleEffect` | slots 12, 11, 10, 9, 4 | vtable | matching |  |
| `update__18PaletteCycleEffectl` | slot 3: timer | vtable | matching |  |
| `release__18PaletteCycleEffect`, `setup__18PaletteCycleEffectlP10GameObjectP12EffectRecord` | slot 2; slot 6 (reads the record) | vtable | matching |  |
| destructor, constructor |  | factory | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._18PaletteCycleEffect`, `__18PaletteCycleEffect` |
| `disable__18PaletteCycleEffect`, `enable__18PaletteCycleEffect` | slots 8/7: disable/enable | vtable | matching |  |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
