# Pass 21, worker E: effects, trails, track objects, cinema, world

Line numbers are of the tree while the coordinator was editing it. `Unk_800CAA20`, `Unk_80123340`, `Unk_800CA08C` were already unified by then.

## Decide first
- **`GameObject` flag 0x40 is "movable", not "on ground" or "no z"** (P's / U's header). It is set from `ObjectDesc::unk80` only.
  `Collision_PushApart` and `Collision_Separate` move an object only with it, `CollisionGrid::handleContact` gives an object without it no share of
  the push. `OCB` 0x4D Yes clears it for doors, houses, mail boxes. `GAMEOBJ_NO_Z`, bit `onGround`, `isOnGround`, `setOnGround`, `clearOnGround` ->
  `GAMEOBJ_MOVABLE`, `movable`, `isMovable`, `setMovable`, `clearMovable`.
- **`GameObject` flags 4 and 8 are "awake" and "always active", not sounds.** `ScriptedObject::activate`/`deactivate` (from `wake`/`sleep`) set and clear 4;
  `VAR_ALWAYSACTIVE` and `ObjectDesc::unk88` set 8; `GameObjectManager` advances an object only if `canPlaySounds()` (or it is frozen).
  `GAMEOBJ_SOUND_4/8` -> `GAMEOBJ_AWAKE`/`GAMEOBJ_ALWAYS_ACTIVE`; `canPlaySounds` -> e.g. `isRunning` (sounds are one use of it).

## Type changes
- `EffectRecord` 0x14: `u8 unk14; s32 pad18` -> `char name[8]` (`EffectDatabase::add`, `findByName`, `ModelEffect::update` use 8 characters); `recordName` and
  the `(char*)&..->unk14` casts then go.
- `ParticleEffectRecord` 0x20: `char unk20[8]` -> `s32 unk20; s32 unk24`: `Edb_Read` stores token 0x3C's operand at 0x24 through a cast; nothing else touches it.
- `TrackObj` 0x3C: `void* unk3C` -> `union { ParticleSystem* particles; Trail* trail; }` (`setParticles`/`setTrail`, `deleteParticles`/`deleteTrail`; every user casts).
  Not in the fields file: no one name fits both.
- `ParticleEffect::takeResource`: `(GolTextureSet*)record->unkC` ... `getTexture(0)` is the record's `N64MaterialSet` and `getMaterial(0)`, as `TrailEffect::setup` has it
  (both are the eighth slot after `GolNameTable`'s, so the code stays).
- `ParticleEffect::emit` / `emitText`: the first parameter is a `GameObject*` (`emit` casts it, every caller casts to `s32`). Changes the mangled names.
- `ParticleSystem::init`: `arg2` is the `GolRenderDevice*`, `arg3` the material count. `setShapeAndColors(c4, c0, bc, ...)`: `MaterialAnimTrack*`, `MaterialKey*`, key count;
  the same for the fields 0xC4, 0xC0, 0xBC. The first two change the mangled names.
- `TrailEffect` 0x84: `void* unk84` -> `Vec3f*` (12 bytes per section); allocated and freed, never filled.
- `TrailEffectRecord` 0x68/0x6C and `TrailParams` 0x4C/0x50 are copied as one pair, `TrailParams::offsets[6][2]` as six pairs: the pair type
  `TrailEffectRecord_Item` in all three places would remove the casts in `TrailEffect::setup`.

## Unifications
- `CinemaColorRamp_Arg` = `VertexColorAdjust` (`gdb_vertex_array.h`, R2's): `CinemaColorRamp::apply` -> `GolWorldEntity::adjustColors` -> `GolModelEntity::adjustColors` casts to it ->
  `N64VertexArray::adjustColors`: `(c >> unk0/4/8/C) + unk10/14/18/1C`, at most 255. Use R2's struct (`shiftR`..`shiftA`, `addR`..`addA`),
  drop this one and its four rows in the fields file, and type the `void*` parameter.
- `EffectRecordVec3` is `Vec3f` with an inline `clear()`; often cast to it. Could be one type; not checked against the code it gives.

## Wrong names (not `unkNN`)
- `ParticleSystem::maxVerts`: triangles (in the fields file).
- `GolModelBase::writeTriangleCmd` writes the vertex-load command (GDB `LoadVertices`, word 0x0), `writeStripCmd` the face command (GDB `Faces`, 0x1): `writeVerticesCmd`, `writeFacesCmd`.
- `TRACKOBJ_UNK24` -> `TRACKOBJ_BSP`; flags without a macro: 0x80000 billboard, 0x800000 particles, 0x1000000 trail (`setBillboard`, `setParticles`, `setTrail`).
- `setCulledEntity`/`makeCulledEntity`/`deleteCulledEntity` -> `...BspEntity`, `setBdb`/`acquireBdb`/`releaseBdb` -> `...BspTree`, to go with the fields.
- `UNK_80129ED0_SLOTS` (`particle_effect_set.h`) -> `EMITTER_SLOT_COUNT`.
- `TrackObjManager::acquireModel`/`releaseModel`: the header calls the flag `shared`, the source `own`; `own` is right (set: not from the cache).

## Keywords (`tools/assets/keywords/`, then `keyword_headers.py`)
- OCB: 0x55 `Mass`, 0x2F `BumpSpeed`, 0x6D `SlamSpeed`, 0x28 `AlwaysActive`, 0x4D `Fixed` (Yes clears `movable`), 0x61 `FacePath`, 0x7A `OwnModel`.
  0x3A's evidence is wrong: nothing tests `ObjectDesc::flags` 0x800.
- EDB 0x38 (Type1 only) is the billboard's width; 0x39, there its height, is named `Scale` after the trails.
- CEB 0x2C `Constants` -> `Shift`; 0x2D `StartValues` are the amounts first added to the colour.
- The evidence columns name fields by their old `unkNN` (OCB: `unk8`, `unk10`, `unk64`, `unk84`, `unk94`, `unk9A`, `unk9E`; EDB: most rows).

## Wrong or stale comments
- `src/seg2/scripted_object.cpp:501`: "variables from desc->unk80 when set": they come from the object's `values`; `unk80` is read in `makeMotionStates`.
- `src/seg2/collide_object.cpp:24`: "while its description has a count": while it is the track's description.
- `src/seg2/trail_effect.cpp:147-150`: the comment stands twice.
- `include/types/effect_resources.h:9`: list 5 takes type 0x70000 (trails), not 0x60000.
- `include/types/trail.h:43,46`: 0xA8 is a limit, not "vertices left"; 0xB4 counts triangles.
- `include/types/particle_system.h:13,24`: `Particle`'s fields are named now (`next`, `age`, `lifetime`, `material`); "two per particle" are triangles.
- `include/types/effect.h:13`: "`active` (the base's unk0)": the base's 0x00 is `Visual::obj`; `active` is 0x1C.
- `include/types/strict_path_motion.h:20`: VAR_FACEPATH, else `obj->desc->facePath`; the field itself (P's) can be `facePath`.
- `include/types/object_desc_db.h:28`: the parameter `unk64` is `objectClass`.
- Old slot names and addresses in comments: `world.h:110,149`, `cinema_element.h:15-20`, `cinema_effect.h:31`, `cinema_screen_element.h:14`, `visual.h:17`, `world.cpp:248`; `odb_file.h:7` (`OdbFile::unk8` is `animStates`).
- Comments that will need the new names: `effect_type4_record.h:21-23`, `model_effect_record.h:7`, `particle_effect_record.h:7`, `particle_effect.h:10`, `cinema_color_ramp.h:19`, `cinema_text.h:11-18`, `world.h:57-59,153`, `world.cpp:803,1300,1627`.

## Left unnamed
- `ParticleEffectRecord::unk3C`, `ParticleEffect::unk34`, `EffectType1Record::unk2C`: EDB 0x2F, copied but never read. The values (125..10000) look like a lifetime in ms, but `emit` passes 1000 to `spawn`.
- `EffectType2Record::unk20/24/34`: EDB 0x3B, 0x3C, 0x3E, read by `Edb_Read` only, and no file has such a record. `unk28`: only zeroed.
- `EffectType4Record::unk28/34`: EDB 0x40, 0x41, two vectors, `Edb_Read` only; `unk40`: only zeroed. `EffectType1Record::unk20`: not used.
- `ModelEffectRecord::unk28`: EDB 0x3E (1.0 in the file), never read; `unk2C`: only zeroed.
- `EffectType2::unk20/24`, `ParticleEffect::unk44/4C`, `Trail::unk134`: not used.
- `TrailEffect::unk20` (50), `unk24` (0): set, never read. `unk84`: above. `jitter` is never allocated, and nothing calls `refillJitter`.
- `ObjectDesc::unk18/1C`: an array of `s32` and its count; nothing fills or reads it, and `func_800F491C`, which allocates it, has no caller.
- `ObjectDesc::unk24/68/6C`: constructor only. `unk60` (OCB 0x78, 1..10), `unk7C` (0x52), `unk7D` (0x53): stored, never read.
- `TrackObjManager::unk14`: 0 in the constructor; its getter `func_800CAB70` has no caller.
- `World::unk90`: `load`'s last argument (the movie sets pass 1.0), never read.
- `D_801272B0`, `D_801272B4`: zeroed every frame by `drawWorld`, never read. `B8`, `BC`, `C8`, `CC`: not referenced.
- `func_8011D410` (empty), `func_800C6318`..`func_800C6338`, `func_800C6F70` (return their argument): no callers. `func_800F4D48`: its body was compiled out; `Ldb` calls it after linking.
- `func_80131400`, `func_801357B0`, `func_80147398`, `D_80129940`, `D_80129E20`, `D_8012CE90`: the compiler's local copies.
- `D_800BC7B0/B4/C0`, `D_8012C9A0`, `D_8012CA40/44`: literals the C writes; the atlas rows lack the `literal` scope.
- No unnamed fields: `effect_database`, `effect_master`, `effect_resource*`, `cinema_effect`, `cinema_fade`, `cinema_image`, `cinema_particles`, `cinema_positional_sound`, `cinema_sound`, `particle_effect_set`, `particle_emitter`, `world_collision`, `world_object*`.
