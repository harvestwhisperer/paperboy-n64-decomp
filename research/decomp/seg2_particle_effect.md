# src/seg2/particle_effect — ParticleEffect, the effect of Master.EDB type 0x30000

## Summary
- Purpose: takes a resource from list 2 of `gEffectResources` (the record `ParticleEffectRecord` names it
  in `unk6C`), steps it (`update__14ParticleSysteml`) and moves it to the owner's position plus an offset
  (`steerTowards__14ParticleSystemlffP5Vec3f`); every record period while `enabled` it calls `emit__14ParticleEffectP10GameObjectP5Vec3fl(0, NULL, -1)`.
  `emitText__14ParticleEffectPCcP10GameObject` lays out a string one character at a time along the owner's facing
  (`strlen`, owner slot 30, `getAdvance__12TextRendererc` on `gTextRenderer`) through `emit__14ParticleEffectP10GameObjectP5Vec3fl`.
- Data owned: two literals (1.0, 32.0) (`emitText`, `emit`), the vtable.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__14ParticleEffectl` | slot 3: update | vtable | matching |  |
| `emitText__14ParticleEffectPCcP10GameObject` | writes a string in particles, centred and running along the camera's right (cross of its facing and up), one `emit` per character, advanced by the glyph widths | player, scripted_object | matching |  |
| `emit__14ParticleEffectP10GameObjectP5Vec3fl` | emits the record's count (0x44) of particles from an object (arg; NULL: the owner): its position plus the record's offset 0x74 in its frame (forward, side, up) plus `pos`, velocity 0x54 spread by 0x60 at random in that frame; size from unk20/unk28 * 32; a character other than -1 takes the glyph's material, a space emits none | update, emitText | matching |  |
| `releaseResource__14ParticleEffect`, `deactivate__14ParticleEffect`, `activate__14ParticleEffect`, `release__14ParticleEffect` | slots 12, 10, 9, 2 | vtable | matching |  |
| `takeResource__14ParticleEffectP8TrackObj` | slot 11: sets the handle, sets the resource up (`setShapeAndMaterial__14ParticleSystemP11GolMaterialfffffP5Vec3f`) | vtable | matching |  |
| `draw__14ParticleEffect`, `setup__14ParticleEffectlP10GameObjectP12EffectRecord` | slot 4: draw (`draw__14ParticleSystemP15GolRenderDevice`); slot 6: copies the record | vtable | matching |  |
| destructor, constructor |  | factory | matching | `_._14ParticleEffect`, `__14ParticleEffect` |
| `disable__14ParticleEffect`..`setWidth__14ParticleEffectf` | slots 8/7, float accessors (unused) |  | matching |  |

## Structure
Built `-O3`, the whole TU matches. Source order: `setWidth`, `setHeight`, `getWidth`, `getHeight`, `enable`, `disable`,
constructor, destructor, `setup` .. `releaseResource` (the tail, reversed), then `update`, `emitText`, `emit`.

## Reported to the coordinator
- The glyph image `getGlyphImage` returns is a struct whose word at 8 points to the material (written through a cast in `emit`).
