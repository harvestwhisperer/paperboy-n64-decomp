# src/seg2/track_obj — TrackObj, a track object

## Summary
- Purpose: a track object: the resources one world object loads through the track-object
  manager (`gTrackObjManager`, track_obj_manager) — textures (TDB), materials (MDB), model (GDB), skeleton
  (SDB), animations (ADB), BDB, bounding volume (BVB), BBB data — chosen by a bit mask, and the
  entity of one kind it puts in the world (`flags & 0x1FF0000`: animated model, model entity,
  `GolBspModelEntity`, skeleton only, bounded entity). Names come from the object description
  (`ObjectDesc`, `names[variant][part]`).
- Proposed name: `TrackObj` (tentative: the manager pushes the heap tag "TrackObj" before
  loading the house sets, track_obj_manager; the class is what the manager makes).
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
| `load__8TrackObjP10ObjectDesclll` | loads the resources and makes the entity | track_obj_manager | NON_MATCHING tier 1 (saved registers permuted) | `load` |
| `unload__8TrackObjP10ObjectDescll` | releases them | track_obj_manager | matching | `unload` |
| `update__8TrackObjl` | advances the animated model, keeping place and orientation | world_object, anim_world_object, ui_manager | matching | `update` |
| `getRadius__8TrackObj` | bounding radius (length of the half extents), cached | game_object | matching | `getRadius` |
| `getExtents__8TrackObjP5Vec3f` | half extents (animation part or entity, scaled) | world_object, game_object, chase_motion | NON_MATCHING tier 2 (scaling tails cross-jumped) | `getExtents` |
| `getPos__8TrackObjP5Vec3f` | world position of the entity | world_object, game_object, text_renderer | matching | `getPos` |
| `getSkeletonPos__8TrackObjP5Vec3f` | skeleton root position | ui_manager, ui_model_item, text_renderer, seg3 | matching | |
| `getRotation__8TrackObjP5Mat3f` | rotation (skeleton root or entity) | same | matching | |
| `setAnimFrom__8TrackObjll`, `setAnim__8TrackObjl` | set the animation | ui_manager | matching | |
| `playAnim__8TrackObjll` | plays an animation (30-frame blend) or restarts it when ended | scripted_object | matching | |
| `getKind__8TrackObj` | `flags & 0x1FF0000` (inline) | | matching (mangled) | |
| `setBounded__8TrackObjP16GolBoundedEntity`..`setTextures__8TrackObjP13N64TextureSet` | setters (inline) | `load` | matching (mangled, aliases) | |
| `_._8TrackObj` | destructor | track_obj_manager | matching (alias) | `_._8TrackObj` |
| `__8TrackObj` | constructor | track_obj_manager | matching (alias) | `__8TrackObj` |

## Reported to the coordinator
- Renames (compiler names, auto): `_._8TrackObj -> _._8TrackObj`, `__8TrackObj ->
  __8TrackObj`, the setters to their mangled names (each row's notes); then the `.set`
  aliases at the end of the file go.
- `GolAnimatedEntity::playAnim__17GolAnimatedEntityllflll` takes the animation as `s32` (callers pass it unmasked).
