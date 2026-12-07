# src/seg2/trail — a trail (Trail)

## Summary
- Purpose: `Trail` (0x134 bytes, no vtable; constructor `__5Trail`, built by
  track_obj_manager's `makeTrail__15TrackObjManager`, deleted by `deleteTrail__15TrackObjManagerPv`): a ribbon trail behind a moving
  owner, kept as the object at `Unk_800CAA20::unk3C` of the type-0x70000 effects
  (`TrailEffect`, trail_effect). `build__5TrailP11TrailParams` builds an `N64Model` model from the
  platform (`N64Platform::vfunc5`, given back with `vfunc18` in `release__5Trail`) sized for
  `sections * steps` rows of `width` points (`TrailParams`, `TrailEffect::params`);
  `start__5TrailP5Vec3fT1` starts it at a point and direction; `addLine__5TrailP5Vec3f` adds a straight segment,
  `addCurve__5TrailP5Vec3fl` a curved one (quadratic: `lerpPoint__5TrailP5Vec3fT1P9ColorRGBAT3fT1T3` interpolates point and colour; the
  control point is pushed sideways and up by `unk130`/`unk12C`); `writeRow__5TrailP5Vec3fP9ColorRGBAUl` writes a row of
  vertices (offsets per point, `jitter` while flag 2), `writeIndices__5Trail` the strip indices,
  `writeBatch__5Trail` the command words of a batch (load 0x0, strip 0x1, start 0x4, end 0x6);
  `end__5Trail` ends it (flag 1), `draw__5TrailP15GolRenderDevice` draws it once ended.
- Strings: none. Data: `.rodata` the floats of `build__5TrailP11TrailParams`, `{0, 0, 1}` (the up vector of
  `start__5TrailP5Vec3fT1`, a local aggregate), 0.5 (`addCurve__5TrailP5Vec3fl`), then junk.
- Types: `Trail`, `TrailParams` in `include/types/trail.h`;
  `TrailEffect::params` is an `TrailParams`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `build__5TrailP11TrailParams` | build from params | NON_MATCHING tier 1 |
| `start__5TrailP5Vec3fT1` | start | NON_MATCHING tier 2 |
| `writeRow__5TrailP5Vec3fP9ColorRGBAUl` | write a row | NON_MATCHING tier 2 |
| `writeBatch__5Trail` | close a batch | NON_MATCHING tier 2 |
| `addCurve__5TrailP5Vec3fl` | curved segment | NON_MATCHING tier 3 |
| `clearJitter__5Trail`, `setJitter__5TrailP5Vec3f` | clear / set the jitter table | matching |
| `lerpPoint__5TrailP5Vec3fT1P9ColorRGBAT3fT1T3` | interpolate point and colour | matching |
| `draw__5TrailP15GolRenderDevice` | draw | matching |
| `setColors__5TrailPC9ColorRGBAN21` | set the three colours | matching |
| `writeIndices__5Trail` | strip indices | NON_MATCHING tier 2 |
| `end__5Trail` | end | matching |
| `addLine__5TrailP5Vec3f` | straight segment | matching |
| `release__5Trail`, `clear__5Trail` | release / clear | matching |
| `_._5Trail` | destructor | matching (alias) |
| `__5Trail` | constructor | matching |

## Reported to the coordinator
- Renames: `_._5Trail -> _._5Trail`, `__5Trail -> __5Trail` (auto).
