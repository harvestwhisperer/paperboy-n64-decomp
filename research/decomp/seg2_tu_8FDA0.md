# src/seg2/tu_8FDA0 — Unk_800C87D8, a track object

## Summary
- Purpose: a track object: the resources one world object loads through the track-object
  manager (`D_801272D0`, tu_90C10) — textures (TDB), materials (MDB), model (GDB), skeleton
  (SDB), animations (ADB), BDB, bounding volume (BVB), BBB data — chosen by a bit mask, and the
  entity of one kind it puts in the world (`flags & 0x1FF0000`: animated model, model entity,
  `Unk_800316E4`, skeleton only, bounded entity). Names come from the object description
  (`Unk_800C79C0`, `names[variant][part]`).
- Proposed name: `TrackObj` (tentative: the manager pushes the heap tag "TrackObj" before
  loading the house sets, tu_90C10; the class is what the manager makes).
- Data owned: `.rodata` two `1.0f` literals of `load` (`D_800B4610`, `D_800B4614`, then junk).
- Types: `Unk_800C87D8`, `Unk_800C79C0` (`include/types/unk_800C87D8.h`).
- Emission: the setters, constructor and destructor are `inline` in the `.cpp` (between
  `getRadius` and `getExtents`, so `load` calls them and `func_800C867C` is inlined into the
  later functions); `#pragma implementation` emits them at the end in reverse order of
  definition. They carry mangled names: `.set` aliases give `load`'s asm their atlas names.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800C79C0` | loads the resources and makes the entity | tu_90C10 | NON_MATCHING tier 1 (saved registers permuted) | `load` |
| `func_800C7DD0` | releases them | tu_90C10 | matching | `unload` |
| `func_800C8040` | advances the animated model, keeping place and orientation | tu_DE960, tu_DE2B0, tu_A2C70 | matching | `update` |
| `func_800C8144` | bounding radius (length of the half extents), cached | tu_BFF50 | matching | `getRadius` |
| `func_800C8270` | half extents (animation part or entity, scaled) | tu_DE960, tu_BFF50, tu_D0BF0 | NON_MATCHING tier 2 (scaling tails cross-jumped) | `getExtents` |
| `func_800C8390` | world position of the entity | tu_DE960, tu_BFF50, tu_DBE20 | matching | `getPos` |
| `func_800C8420` | skeleton root position | tu_A2C70, tu_B1680, tu_DBE20, seg3 | matching | |
| `func_800C84C8` | rotation (skeleton root or entity) | same | matching | |
| `func_800C858C`, `func_800C85AC` | set the animation | tu_A2C70 | matching | |
| `func_800C85CC` | plays an animation (30-frame blend) or restarts it when ended | tu_C2F00 | matching | |
| `func_800C867C` | `flags & 0x1FF0000` (inline) | | matching (mangled) | |
| `func_800C868C`..`func_800C87AC` | setters (inline) | `load` | matching (mangled, aliases) | |
| `_._12Unk_800C87D8` | destructor | tu_90C10 | matching (alias) | `_._12Unk_800C87D8` |
| `__12Unk_800C87D8` | constructor | tu_90C10 | matching (alias) | `__12Unk_800C87D8` |

## Reported to the coordinator
- Renames (compiler names, auto): `_._12Unk_800C87D8 -> _._12Unk_800C87D8`, `__12Unk_800C87D8 ->
  __12Unk_800C87D8`, the setters to their mangled names (each row's notes); then the `.set`
  aliases at the end of the file go.
- `Unk_80001820::func_8001F038` takes the animation as `s32` (callers pass it unmasked).
