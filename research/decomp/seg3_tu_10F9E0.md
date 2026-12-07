# src/seg3/tu_10F9E0 — a directional light (Unk_801476D4)

## Summary
- Purpose: a light of a colour (`Unk_801215CC`, opaque white by default) and a unit direction
  ((0, 0, -1) by default); `func_801476B0` sets the direction (normalised). Held by the movie's
  light events (Unk_8012C920) and the world (tu_10B520's `func_801452C0`/`func_801455C8`).
  Its layout is GolRenderDevice's `Unk_800263C0` (what `vfunc13` adds), which the movie passes
  it as (cast).
- Data owned: `.rodata` -1.0f (literal); the 12 junk bytes after it are `pad/` now.
- Types: `Unk_801476D4` (`include/types/unk_801476D4.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status |
|---|---|---|---|
| `func_801476B0` | sets the direction | tu_108580, tu_10B520 | matching |
| `__12Unk_801476D4` | constructor | tu_108B60, tu_10B520 | matching (`asm` label) |

## Reported to the coordinator
- `Unk_800263C0` (render device light: `ColorRGBA color; Vec3f dir`) is this class: its
  constructor is `__12Unk_801476D4` (`__12Unk_801476D4`), its colour an `Unk_801215CC`. Merge
  (rename `Unk_800263C0 -> Unk_801476D4`), then the casts in tu_108B60 go.
- Renames: `__12Unk_801476D4 -> __12Unk_801476D4` (auto).
