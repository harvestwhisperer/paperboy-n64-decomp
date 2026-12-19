# src/seg2/world_collision — ground and ray queries against the world's collision geometry

## Summary
- Purpose: `WorldCollision`, the base of the session's collision manager `CollisionManager`
  (collision_manager; one instance, also at `gWorldCollision` and `gCollisionManager`): it holds the world object
  (`Unk_800F252C`, what `makeObject__17GameObjectManagerP12ObjectRecordl` of game_object_manager returns; set by `setWorld__14WorldCollisionP13CollideObject` from
  game_session's session setup) and casts rays against its collision geometry,
  `world->unk14C[0]->bounded` (a `GolBoundedEntity`). `GroundProbe` is a point that follows
  the ground (made by the player, player, and the effect objects of chase_motion..homing_motion).
- Strings: none. Literals: ray offsets 8/128 (`followGround__14WorldCollisionP11GroundProbe`), 4/64 or 512 (`snapToGround__14WorldCollisionP5Vec3fP11GolTriangleT1ll`),
  4/96 (`liftToGround__14WorldCollisionP5Vec3f`), and 1.0 (a degenerate normal becomes +z).
- Data owned: `.rodata` float literals `D_800B8640`..`D_800B866C` (scope `literal` where their
  function is C); `.data` `gWorldCollision` (the instance pointer, set by the constructor and cleared
  by the destructor).
- Types: `include/types/world_collision.h` (`WorldCollision`, `GroundProbe`).
- The ray ends go through a block-local vector cleared by `memset`, filled and copied out (`SET_VEC3`): probably a macro of the
  original, since written as a constructor or an inline function it compiles differently. The same `memset(.., 0, 12)` is in
  route_map, ui_model_item, player, stationary_motion, sound_menu_slider, level_sign and collision_grid.
- Built `-O3`: from `rayCastLocal` on the functions stand in reverse order, `liftToGround` (76 RTL instructions, limit 80) included.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `followGround__14WorldCollisionP11GroundProbe` | move a ground point (`GroundProbe`) under its position: stays on its triangle if still above it, else ray from 8 above to 128 below; sets ground, triangle, world normal, material index | player, chase_motion, driving_motion, forward_motion, goto_motion, slide_motion, wander_motion, animation_motion, homing_motion | matching | |
| `snapToGround__14WorldCollisionP5Vec3fP11GolTriangleT1ll` | put `out` on the ground under `pos` (same, without the state) | none found (vtable-less, maybe unused) | matching | |
| `rayCast__14WorldCollisionP5Vec3fT1P11GolTriangleT1T1Pl` | ray cast a→b: hit, triangle, world normal, material index | driving_motion, falling_motion, animation_motion | matching | |
| `rayCastLocal__14WorldCollisionP5Vec3fT1P11GolTriangleT1` | ray cast a→b in the geometry's space | chase_camera, driving_motion | matching | |
| `setWorld__14WorldCollisionP13CollideObject` | set the world object | game_session, driving_motion | matching | |
| `onFrame__14WorldCollision`, `onReset__14WorldCollision` | empty (called by `CollisionManager`'s per-frame and reset methods) | collision_manager | matching | |
| `liftToGround__14WorldCollisionP5Vec3f` | lift a point onto the ground if the ground is above it | collision_grid | matching | |
| `reset__11GroundProbe` | reset a ground point (normal +z) | chase_motion..homing_motion | matching | |
| `__11GroundProbe` | `GroundProbe` constructor | chase_camera, player, chase_motion.. | matching | |
| `_._14WorldCollision` | destructor: clears `gWorldCollision` | collision_manager | matching | `_._14WorldCollision` |
| `__14WorldCollision` | constructor: `gWorldCollision = this` | collision_manager | matching | |

## Open questions
- `GolBoundedEntity::rayTest__16GolBoundedEntityP5Vec3fT1P11GolTriangleT1Pl` returns the bounding volume's hit result (every caller
  here tests `$v0`); its `hitIndex` out-parameter receives a `GolMaterial*` (the hit
  triangle's material: callers read `->unk10`), not an index.
- `Unk_800F252C::unk14C` is an `TrackObj**`; `Unk_800F252C` looks like a game object
  (flags at 0x94 like `GameObject`).

## Reported to the coordinator
- Renames: `_._14WorldCollision _._14WorldCollision` (auto: destructor of the class whose constructor
  stores `gWorldCollision`).
- `GolBoundedEntity::rayTest__16GolBoundedEntityP5Vec3fT1P11GolTriangleT1Pl void -> s32` (header and bsp_tree's definition, which still
  matches): callers in world_collision, chase_camera, driving_motion use its result.
