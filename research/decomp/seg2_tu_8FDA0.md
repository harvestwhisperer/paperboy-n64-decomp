# src/seg2/tu_8FDA0 — TrackObj, a track object

## Summary
- Purpose: a track object: the resources one world object loads through the track-object
  manager (`gTrackObjManager`, tu_90C10) — textures (TDB), materials (MDB), model (GDB), skeleton
  (SDB), animations (ADB), BDB, bounding volume (BVB), BBB data — chosen by a bit mask, and the
  entity of one kind it puts in the world (`flags & 0x1FF0000`: animated model, model entity,
  `GolBspModelEntity`, skeleton only, bounded entity). Names come from the object description
  (`ObjectDesc`, `names[variant][part]`).
- Proposed name: `TrackObj` (tentative: the manager pushes the heap tag "TrackObj" before
  loading the house sets, tu_90C10; the class is what the manager makes).
- Data owned: `.rodata` two `1.0f` literals of `load` (`D_800B4610`, `D_800B4614`, then junk).
- Types: `TrackObj`, `ObjectDesc` (`include/types/track_obj.h`).
- Emission: the setters, constructor and destructor are `inline` in the `.cpp` (between
  `getRadius` and `getExtents`, so `load` calls them and `getKind__8TrackObj` is inlined into the
  later functions); `#pragma implementation` emits them at the end in reverse order of
  definition. They carry mangled names: `.set` aliases give `load`'s asm their atlas names.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__8TrackObjP10ObjectDesclll` | loads the resources and makes the entity | tu_90C10 | NON_MATCHING tier 1 (saved registers permuted) | `load` |
| `unload__8TrackObjP10ObjectDescll` | releases them | tu_90C10 | matching | `unload` |
| `update__8TrackObjl` | advances the animated model, keeping place and orientation | tu_DE960, tu_DE2B0, tu_A2C70 | matching | `update` |
| `getRadius__8TrackObj` | bounding radius (length of the half extents), cached | tu_BFF50 | matching | `getRadius` |
| `getExtents__8TrackObjP5Vec3f` | half extents (animation part or entity, scaled) | tu_DE960, tu_BFF50, tu_D0BF0 | NON_MATCHING tier 2 (scaling tails cross-jumped) | `getExtents` |
| `getPos__8TrackObjP5Vec3f` | world position of the entity | tu_DE960, tu_BFF50, tu_DBE20 | matching | `getPos` |
| `getSkeletonPos__8TrackObjP5Vec3f` | skeleton root position | tu_A2C70, tu_B1680, tu_DBE20, seg3 | matching | |
| `getRotation__8TrackObjP5Mat3f` | rotation (skeleton root or entity) | same | matching | |
| `setAnimFrom__8TrackObjll`, `setAnim__8TrackObjl` | set the animation | tu_A2C70 | matching | |
| `playAnim__8TrackObjll` | plays an animation (30-frame blend) or restarts it when ended | tu_C2F00 | matching | |
| `getKind__8TrackObj` | `flags & 0x1FF0000` (inline) | | matching (mangled) | |
| `setBounded__8TrackObjP16GolBoundedEntity`..`setTextures__8TrackObjP13N64TextureSet` | setters (inline) | `load` | matching (mangled, aliases) | |
| `_._8TrackObj` | destructor | tu_90C10 | matching (alias) | `_._8TrackObj` |
| `__8TrackObj` | constructor | tu_90C10 | matching (alias) | `__8TrackObj` |

## Reported to the coordinator
- Renames (compiler names, auto): `_._8TrackObj -> _._8TrackObj`, `__8TrackObj ->
  __8TrackObj`, the setters to their mangled names (each row's notes); then the `.set`
  aliases at the end of the file go.
- `GolAnimatedEntity::playAnim__17GolAnimatedEntityllflll` takes the animation as `s32` (callers pass it unmasked).
