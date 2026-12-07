# src/seg3/directional_light — a directional light (Unk_801476D4)

## Summary
- Purpose: a light of a colour (`PackedColor`, opaque white by default) and a unit direction
  ((0, 0, -1) by default); `setDirection__12Unk_801476D4P5Vec3f` sets the direction (normalised). Held by the movie's
  light events (MovieLightEvent) and the world (world's `allocObjects__5World`/`build__5World`).
  Its layout is GolRenderDevice's `DirectionalLight` (what `vfunc13` adds), which the movie passes
  it as (cast).
- Data owned: `.rodata` -1.0f (literal); the 12 junk bytes after it are `pad/` now.
- Types: `Unk_801476D4` (`include/types/unk_801476D4.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status |
|---|---|---|---|
| `setDirection__12Unk_801476D4P5Vec3f` | sets the direction | movie_light_event, world | matching |
| `__12Unk_801476D4` | constructor | movie, world | matching (`asm` label) |

## Reported to the coordinator
- `DirectionalLight` (render device light: `ColorRGBA color; Vec3f dir`) is this class: its
  constructor is `__12Unk_801476D4` (`__12Unk_801476D4`), its colour an `PackedColor`. Merge
  (rename `DirectionalLight -> Unk_801476D4`), then the casts in movie go.
- Renames: `__12Unk_801476D4 -> __12Unk_801476D4` (auto).
