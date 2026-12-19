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
| `build__5TrailP11TrailParams` | build from params | NON_MATCHING tier 1: 2 of 126, see below |
| `start__5TrailP5Vec3fT1` | start | matching |
| `writeRow__5TrailP5Vec3fP9ColorRGBAUl` | write a row | matching |
| `writeBatch__5Trail` | close a batch | matching |
| `addCurve__5TrailP5Vec3fl` | curved segment | matching |
| `clearJitter__5Trail`, `setJitter__5TrailP5Vec3f` | clear / set the jitter table | matching |
| `lerpPoint__5TrailP5Vec3fT1P9ColorRGBAT3fT1T3` | interpolate point and colour | matching |
| `draw__5TrailP15GolRenderDevice` | draw | matching |
| `setColors__5TrailPC9ColorRGBAN21` | set the three colours | matching |
| `writeIndices__5Trail` | strip indices | matching |
| `end__5Trail` | end | matching |
| `addLine__5TrailP5Vec3f` | straight segment | matching |
| `release__5Trail`, `clear__5Trail` | release / clear | matching |
| `_._5Trail` | destructor | matching |
| `__5Trail` | constructor | matching |

## Structure
Built `-O3`. The constructor stands first in the source, then `clear`, `release`, `addLine`, `end`, `writeIndices`,
`setColors`, `draw`, `lerpPoint`, `setJitter`, `clearJitter` (the tail, reversed), with the large functions between them:
`build` before `release` (it calls it), `addCurve` after `addLine` and `writeIndices` (it has both inlined) and before
`lerpPoint` (which it calls). The command words are written by `GolModelBase`'s inline writers (`writeTriangleCmd`, ...).

## Open
- `build__5TrailP11TrailParams`: `sections * steps + 1` is in `$v1`, the ROM has it in `$a0`, with the product by `width`. About 150
  wordings tried. In the ROM the two are one value that gets its register after the second `sections`; written so (`n = sections *
  steps + 1; n *= width;`) local-alloc gives that value the higher priority (6 references over 11 instructions against 2
  over 2) and it takes `$v1` (`diff` 9). The draft's form, `rows` set for both products, is the nearest.
- `writeBatch__5Trail` matches with the vertex command in a `do { } while (0)` macro (one more reference to `count`).
