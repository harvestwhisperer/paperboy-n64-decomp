# src/seg2/collision_grid — the collision grid of the game objects

## Summary
- Purpose: `CollisionGrid`, the broad phase of object collisions (the member at 4 of the
  session's collision manager `CollisionManager`, collision_manager; one instance at `gCollisionManager`): 32
  bands of 64 units along y over -1024..1024 (`BAND(y) = (s32)(2y + 2048) >> 7`), each band
  (`CollisionBand`) a list of the game objects whose y range starts or ends in it, sorted by
  their low x (`getLeft__10GameObject`) through the object's grid link (`CollisionGridLink` at 0x38 of
  `GameObject`, collision_grid_link: one node for even and one for odd bands). An object covering more
  than two bands leaves the grid, one outside it is removed (vfunc38).
- The narrow phase: `collideNeighbors__13CollisionBandP10GameObject` tests a moved object against its band neighbours whose x
  ranges can overlap (`collidesWith__10GameObjectP10GameObjectPfP5Vec3fT3` → game_object's `testCollision__10GameObjectP10GameObjectPfP5Vec3fT3`, sphere/shape contact with
  depth, normal and point); `handleContact__13CollisionGridP10GameObjectT1PfP5Vec3fT4` handles a contact: records both objects' state in
  the grid's two stand-ins (`entries`, which the grid's getters return while the contact is
  handled), works out each object's share of the push from vfunc29 (a mass) and the
  pushable flag (0x40), lets a falling object rebound (z speed below -10 → ×-0.8), sends hit
  messages 0x2C..0x2F through the dispatcher (`gMessageDispatcher`) at most once per pair every 333
  ticks of the grid's clock (`unk4`, advanced by `tick__13CollisionGridl`), scores a delivery
  ("GIcon", the house flags and `gGameSubContext`), and separates the pair (`Collision_Separate` /
  `Collision_SeparateSpheres`), putting pushed objects back on the ground (world_collision, chase_camera).
- Strings: "GIcon" (`D_800B860C`): the icon an object shows when a delivery scores.
- Data owned: `.rodata` `kMaxContactDepth` (a `const s32` 5, the deepest nesting of `collideNeighbors`, which reads it as
  a constant), literals (the icon offset {0, 20, 0} among them); `.data` `sSeparateDepth` (the nesting depth of
  `Collision_Separate`, reset to 0 at the outermost level).
- Types: `include/types/collision_grid.h` (`CollisionGrid`, the band `CollisionBand`; a
  `#pragma interface` header, this TU its implementation), `collision_grid_entry.h` (the stand-in
  `CollisionGrid_Entry`, kept out of the interface header: its in-class members are not in the ROM); stand-ins of other workers' classes: `collision_grid_link.h` (collision_grid_link's
  grid link, E), `collision_manager.h` (collision_manager's manager, E), fields and slots of
  `GameObject` (game_object, R1).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `collideNeighbors__13CollisionBandP10GameObject` | band: collide an object with its neighbours (depth ≤ 6) | `updateObject__13CollisionGridP10GameObjectl` | matching | |
| `findTouching__13CollisionBandP5Vec3ffP10GameObject` | band: first object touching a sphere | `findTouching__13CollisionGridP5Vec3ffP10GameObject` | matching | |
| `resortObject__13CollisionBandP10GameObjectl` | band: re-sort an object (2nd argument passed, unused) | `updateObject__13CollisionGridP10GameObjectl`, `resort__13CollisionBandP10GameObjectl` | matching | |
| `insertSorted__13CollisionBandP10GameObject` | band: insert sorted | `updateObject__13CollisionGridP10GameObjectl`, `insert__13CollisionGridP10GameObject` | matching | |
| `unlink__13CollisionBandP10GameObject` | band: unlink | `updateObject__13CollisionGridP10GameObjectl`, `remove__13CollisionGridP10GameObject` | matching | |
| `findNearest__13CollisionBandP10GameObjectPFP10GameObject_lf` | band: nearest object accept() takes within range | `findNearestAround__13CollisionGridP10GameObjectPFP10GameObject_lf` | matching | |
| `Collision_PushApart` | push two objects apart along a normal | `Collision_Separate` | tier 2 | |
| `Collision_Separate` | separate after a contact, then ground the pushed objects | `handleContact__13CollisionGridP10GameObjectT1PfP5Vec3fT4`, `testAndSeparate__14WorldCollisionP10GameObjectT1` | matching | |
| `Collision_SeparateSpheres` | separate two touching spheres; kinds 6/20 against 24 move a target point | `handleContact__13CollisionGridP10GameObjectT1PfP5Vec3fT4` | matching | |
| `handleContact__13CollisionGridP10GameObjectT1PfP5Vec3fT4` | handle a contact (see above) | `reportContact__13CollisionBandP10GameObjectT1PfP5Vec3fT4` | matching | |
| `updateObject__13CollisionGridP10GameObjectl` | update an object's bands after it moved; collide if moved | game_object (`vfunc32`), scripted_object | matching | |
| `findNearestAround__13CollisionGridP10GameObjectPFP10GameObject_lf` | nearest object accept() takes around an object (searches band lo twice: a bug, the second search was meant for hi) | player | matching | |
| `findTouching__13CollisionGridP5Vec3ffP10GameObject` | first object touching a sphere, skipping one | chase_motion | matching | |
| `getSphere__13CollisionGridP10GameObjectP5Vec3fPf`, `getOrientation__13CollisionGridP10GameObjectP5Vec3fT2`, `getPosition__13CollisionGridP10GameObjectP5Vec3f` | an object's vfunc33 / vfunc30 / position, or its stand-in's | scripted_object, newspaper | matching | |
| `findEntry__13CollisionGridP10GameObject` | an object's stand-in | none | matching | |
| `remove__13CollisionGridP10GameObject` | take an object out of the grid | game_object | matching | |
| `insert__13CollisionGridP10GameObject` | put an object into the grid | game_object | matching | |
| `updateBands__13CollisionGrid`, `tick__13CollisionGridl` | per-band empty calls; the latter advances the clock | collision_manager | matching | |
| `reset__13CollisionGrid` | reset the bands | collision_manager | matching | |
| `_._13CollisionGrid` | destructor | collision_manager | matching | `_._13CollisionGrid` |
| `__13CollisionGrid` | constructor | collision_manager | matching | |
| `Collision_DistanceToSphere` | distance from a point to an object's sphere | none | matching | |
| `resort__13CollisionBandP10GameObjectl` | band: re-sort (wrapper) | none | matching | |
| `testContact__13CollisionBandP10GameObjectT1PfP5Vec3fT4` | band: contact test (a pair that last hit each other both ways is skipped when nested) | `collideNeighbors__13CollisionBandP10GameObject` | matching | |
| `reportContact__13CollisionBandP10GameObjectT1PfP5Vec3fT4` | band: hand a contact to the grid | `collideNeighbors__13CollisionBandP10GameObject` | matching | |
| `testAndSeparate__14WorldCollisionP10GameObjectT1` | `WorldCollision`: test and separate a pair (this unused) | chase_camera | matching | |
| `func_800EF490__13CollisionBand`..`__13CollisionBand` | the band's in-class members, out of line (two empty, set, destructor, constructor) | none | matching (pass 8: `#pragma interface` in `collision_grid.h`, `#pragma implementation` here) | |

## Build flag
- Built `-O3`: the small functions stand in reverse order from `getSphere` to the band's in-class members; `resort` is
  inlined into `updateObject`, `findEntry` into the three getters, `Collision_DistanceToSphere` into `findNearestAround`.
- `unlink` (35 instructions) is over the limit (96 RTL instructions, limit 80): every access goes through an inline
  `bandNode(this, obj)`. `Collision_Separate` is over it (120) by its accessors.

## `Collision_PushApart` (one difference left)
- The original compared something from `va` here, with the same statements in both arms: the arms were merged and the comparison
  deleted with everything that computed it, after register allocation. What it left: `$s2 = &va` (one use besides the first
  `getMotion`), `depth` reloaded into `$f18` (the comparison used `$f14` and `$f16`: some nine float temporaries at once), and an unused
  12-byte local after the two speeds.
- Confirmed by trial: with `Vec3f* v = &va; a->getMotion(v, ...)` and any comparison of one component of `v` around the two copies or one of the
  `moveTo` calls (`if (v->z < 0.0f) { X } else { X }`), only the two instructions with `depth`'s register differ. With a larger expression the
  function matches: `if (push.x * posA.x + push.y * posA.y + push.z * posA.z > (diff.x - va.x) * posA.x + (diff.y - v->y) * posA.y +
  (diff.z - va.z) * posA.z)` around the last `a->moveTo(&posA, 1)`. That one came out of a random search and means nothing, so it is not
  in the source: the code cannot tell which comparison it was.
- Pass 17 tried some 550 plain comparisons (a dot product of `va` with any of the function's vectors against 0, another dot product or a squared
  length), by component and through `vec3_dot`, around the copies, `b`'s block, `b->moveTo` and the last `a->moveTo`: none matches, the best
  leaves 8 instructions as now. By component around the last `a->moveTo` they all leave 16: `&va` is kept, but `b` and it swap `$s1`/`$s2`,
  and `depth` stays in `$f14`.

## Open questions
- `GameObject::flags` (0x94) is a bitfield: its accessors read `GameObjectFlags` bits. A branch on such an accessor with two equal
  arms leaves the load and the shift behind (`handleContact`), one on `(flags >> 9) & 1` does not.
- `ObjectDesc` 0x74/0x78 are hit limits, compared with the speed of the contact. The "hit" limit of `b`'s side is worked out from
  `b`'s own description, as in the other side (a slip of the original: the others use `a`'s).
- `Collision_SeparateSpheres`: class 24 is `ChaseCamera` (its `unk270` is moved out of the other's sphere), 6 and 20 the collide objects.
- `testAndSeparate__14WorldCollisionP10GameObjectT1` ignores `this`; it is called on `gCollisionManager` (so on `CollisionManager`), maybe
  its own method.

## Reported to the coordinator
- Renames: `_._13CollisionGrid _._13CollisionGrid`.
- Pass 8: the inline tail is compiled: `CollisionGrid_Entry` moved to its own header and
  `CollisionBand::node` became the `static inline bandNode` (neither has an out-of-line copy in
  the ROM), so `#pragma implementation` emits exactly the band's five members.
