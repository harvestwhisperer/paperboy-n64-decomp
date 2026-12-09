# Models, skeletons, animations, object databases, collision (assets pass 1, worker G)

Formats GDB, SDB, ADB, ODB, BVB, BBB, BDB: all token files (`docs/resources.md`). Readers that
replay the game's parsers: `tools/assets/_model.py`; converters: kinds `models` and `volumes`;
glTF writer and checker: `tools/assets/_glb.py`; keyword tables
`tools/assets/keywords/{GDB,SDB,ADB,ODB,BVB,BBB,BDB}.tsv`. Every file of the seven extensions
parses, converts and round-trips (`gol_bin.py check`) with the names.

Common facts (each section below relies on them):
- **Axes.** The game's world is z up: `TrackObj::load` sets entities to forward (1, 0, 0), up
  (0, 0, 1); `GolOrientedEntity::setOrientation` builds rows forward, up x forward, up (right
  handed); track bounds and ODB parts have small z and large x/y. The converters keep the
  game's numbers under a root node rotated -90 degrees about x (glTF is y up).
- **Matrices are row-vector** (`GolTransform`: row 3 is the translation, `transformPoint` is
  v * M, world = local * parent). `GolTransform::setRotation` fills M with the standard
  column-vector matrix of q (normalised by 2/|q|^2), so a point is rotated by the *conjugate*
  of the stored quaternion. A glTF rotation is therefore (-x, -y, -z, w). Checked on the data:
  with the conjugate, skinned meshes close their seams between bones (AAEYE 13 coincident
  cross-bone vertex pairs vs 0, ACBOSS 50 vs 12, ASTELE 18 vs 12).
- **Model sets.** `TrackObj::load` (src/seg2/track_obj.cpp) loads one stem through
  `TrackObjManager` (`acquireTextures` TDB, `acquireMaterials` MDB, `acquireSkeleton` SDB (+BBB
  with description flag 0x400), `acquireAnims` ADB (the description's first part name with
  flag 0x2000), `acquireBdb` BDB, `acquireModel` GDB, `acquireBoundingVolume` BVB), per the
  part bits 0x4/0x2/0x10/0x20/0x40/0x1/0x200; the directory is `TrackObj\<first letter>`
  (`GameObjectManager::makeObject`). Cinema worlds load the same formats by name through
  `N64Scene::loadResources` (`.gdf/.sdf/.adf/.bdf` names; the binary parser swaps the
  extension), the font renderer its glyph quads from `FONTS/` (`TextRenderer`, material tables
  replaced per glyph), the effects their models from `FX/` (`EffectMaster::loadResources`).
- **Stems** (archive): 217 GDB+SDB+ADB+ODB, 151 the same with MDB+TDB, 79 GDB+SDB+ADB, 58 GDB
  only, 35 GDB+MDB+TDB, 23 with a BBB, 21 SDB+ADB without a GDB, 17 track worlds
  GDB+BDB+MDB+TDB, 17 BVB+MDB+TDB, 16 GDB+ODB, 15 BVB+GDB+MDB+ODB+TDB, and 4 rarer mixes: 636
  model sets.

## GDB: model (615 files)

Read by `GolModelBase::load` (src/main/gol_model_base.cpp) with `N64Model`'s vertex readers
(src/main/n64_model.cpp, n64_*vertex_array.cpp); `N64Model::load` then computes the bounds and
the display-list size. Callers: `TrackObjManager::acquireModel` (`<name>.GDB`, shared or own
copy by `desc->unk20`), `N64Scene::loadResources`; `GolModelMaterialTable::load` reads only the
material table of a `.gdb` (`N64Scene`'s material tables).

| Keyword | Name | Layout | Field |
|---|---|---|---|
| 0x27 | Material | `[n] { "name" ... }` | material table: `GolModelMaterialTable::read`, each name (8 chars) looked up on the device (`findMaterial`; asserts when missing) |
| 0x2A | ColorVertices | `[n] { x y z s t r g b a ... }` | `N64ColorVertexArray`: x y z as (s16), s t as (s16)(f * 127 * 32) (s10.5), RGBA bytes. Every GDB |
| 0x28 | TexVertices | `[n] { x y z s t ... }` | `N64TexVertexArray`, colour 255. Unused |
| 0x29 | LitVertices | `[n] { x y z s t nx ny nz ... }` | `N64LitVertexArray`, normal (s8)(f * 127). Unused |
| 0x34 | Vertices | `[n] { x y z ... }` | `GdbVertexArray` floats. Unused in GDB (BVB's form) |
| 0x2D | Faces | `[n] { a b c ... }` | `GdbModelIndexArray`: vertex-*buffer slots* (0..31), not vertex indices |
| 0x2E | Commands | `[n] { ... }` | `readCommands`, below |
| 0x33 | Scale | float | `unk40`: the entity matrix is scaled by it (`getLodMatrix`, `getMatrix34Scaled`, bounds). All but `TRACKS/SBBASIC/SBBASIC.GDB` |

Commands (`readCommands`, one 32-bit word each, top nibble the opcode):

| Keyword | Name | Args | Word | Drawn by `buildDisplayList` |
|---|---|---|---|---|
| 0x31 | LoadVertices | slot start count | 0x0: slot<<22, (count-1)<<16, start (slot < 32, slot+count <= 32) | `gSPVertex` vertices start.. into the buffer at slot |
| 0x2D | Faces | start count | 0x1: count<<16, start (count < 256) | faces start.. as G_TRI1/G_TRI2 |
| 0x27 | Material | index | 0x4 | `emitMaterial(materialTable[index])` |
| 0x32 | Bone | index | 0x5 | skinned lists: `gSPMatrix(bones[index])` if index < bone count |
| 0x2F / 0x30 | PushBone / PopBone | index / - | 0x5 (a 10-deep stack) | unused in the archive |
| (none) | | | 0x6 | end (`GolModelBase_AllocFacesAndCommands` writes it) |

A bone word is held until the next other command (consecutive ones overwrite). In the archive:
27,216 words (10,310 loads, 9,522 face runs, 4,107 bones, 3,277 materials); up to 3,860
vertices and 2,521 faces per model. 340 GDBs have bone words (all with an SDB of the same stem,
every bone index in range, the first bone before the first load); 133 more have an SDB but no
bone words (rigid mesh, the skeleton only animates); 142 have no SDB.

Skinning: vertices are stored in the space of the bone selected when they are loaded, and the
bone matrices are the bones' world matrices without an inverse bind
(`N64Skeleton::buildBoneMatrices`), so the bind pose is the SDB pose. Texture coordinates: the
material sets `gSPTexture` scale = width << 9 (width/128), so texel = st/32 * width/128 and
UV = st / 4096 (1.0 spans the texture, t = 0 is the surface's row 0). Culling: back faces
(`G_CULL_BACK`, n64_render_context.cpp).

**Converter** (`models`): a glb per model set, `<dir>/<STEM>.glb` + `.json`: one primitive
per material run, positions in model units under `<STEM>.model` (scale = Scale), COLOR_0,
TEXCOORD_0 = st/4096, a skin when the GDB has bone words (JOINTS_0 = the loading bone,
positions moved to the bind pose, inverse bind matrices from the SDB; joint 0 is the model
root for vertices loaded before any bone word; none are). Materials: named after the GDB
table, resolved in an MDB (the set's own, then the directory's, then TRACKOBJ/S's house and
generic sets, then any: 383 own, 319 same directory, 124 GENERIC, 17 SSSUBS, 7 MFONTS for the
FONTS quads; the device's real search order is the load order, so a name defined in two sets
may resolve differently in game), textured through `_texture.py` (341 of 850 materials have a
texture), alpha from the MDB flags (0x40 MASK at alpha_ref/255, 0x100 BLEND, 0x1000 BLEND with
dst_blend/255: tentative), NEAREST sampling for flag 0x800.

## SDB: skeleton (494 files)

Read by `GolSkeletonBase::load` / `readBlock` (src/seg2/gol_skeleton_base.cpp) into
`N64Skeleton` (src/main/n64_skeleton.cpp); callers `TrackObjManager::acquireSkeleton`,
`N64Scene::loadResources`.

```
Bone [n] {
  Bone "name" { Position x y z  Rotation x y z w  Parent "name" }   # each optional
  ...
}
```

| Keyword | Name | Field |
|---|---|---|
| 0x27 | Bone | the list (top level) and each entry; a later top-level block would replace the skeleton |
| 0x28 | Position | local translation (`setPosition`, row 3) |
| 0x29 | Rotation | quaternion x y z w (`setRotation`; not unit in some files, e.g. SACAT's root has |q| = 0.5: normalised) |
| 0x2A | Parent | the parent's name; must be an earlier bone (parseError 0xE) |

1 to 59 bones. Bone order is the index the GDB's Bone words and the ADB's tracks use. Names
are 8 characters (GolNameTable).

**Converter**: bones as glTF nodes (translation, conjugated rotation) under `<STEM>.model`; JSON
`skeleton` with the stored values. 21 SDB+ADB sets have no GDB (skeleton and animations only).

## ADB: animations (492 files)

Read by `GolAnimationTable::load` (src/main/gol_animation_table.cpp), `CmbModelPartTrackData::
read` (cmb_model_part_track_data.cpp), `CmbModelPartData::read` (cmb_model_part_data.cpp);
callers `TrackObjManager::acquireAnims` (scales each Position by 0.8 unless the description
has flag 0x8000), `N64Scene::loadResources`. Played by `GolAnimatedEntity`
(src/main/gol_animated_entity.cpp: `poseSkeleton`, `update`, `playAnim`).

```
TrackData {
  Offsets [n] { x y z ... }          # Vec3f
  Rotations [n] { x y z w ... }      # Quat4b: (s8)(f * 127) each (the files use n8 bytes)
  Times [n] { t ... }                # u16 key frames
}
Tracks [n] { rotStart rotTimeBase rotCount offsetStart offsetTimeBase offsetCount ... }
Anim [n] {
  Anim "name" { Frames n LoopFrames n Speed n Velocity x y z Position x y z Bounds x y z r Tracks base }
}
```

| Keyword | Name | Field |
|---|---|---|
| 0x27 | TrackData | the key arrays |
| 0x28/0x29/0x2A | Offsets / Rotations / Times | keys; a track's keys are a run of each |
| 0x2B | Tracks | top level: the tracks; in an Anim: `field20`, its first track (track base + bone index) |
| 0x2C | Anim | the list and each entry (name, 8 chars; `GolNameTable`) |
| 0x2D | Frames | `field24`: a non-looping play stops at Frames - 1 |
| 0x2E | LoopFrames | `field26`: the loop length (`wrapValue`); Frames + 1 in all 1,696 |
| 0x2F | Speed | speed = n * 0.001: key frames per millisecond (`update` adds dt * speed; dt is in ms, cf. `RoundClock::update`); 30 in 1,695, 15 in one |
| 0x30 | Velocity | the entity's velocity while it plays (`setAnim`) |
| 0x31 | Bounds | centre, radius (`updateBounds`) |
| 0x32 | Position | the entity's target point (`setAnim`) |

Sampling (`sampleOffset`/`sampleRotation`): the first key later than the time; linear offsets,
`quat_nlerp` rotations (shortest way, not normalised; `setRotation` normalises); before the
first key and after the last the value runs from the last key to the first over
LoopFrames - (last - first) frames. A track with no keys of a kind leaves the bone's current
value (the previous animation's pose, not the SDB's). 35 tracks have equal key times (the inner
keys of such a run are never sampled). 152 animations have no keys at all (UI placeholders
named `noname`/`a0`).

**Converter**: a glTF animation per animation with keys (1,544), channels per bone, times =
key / Speed seconds, wrap keys added at 0 and LoopFrames, quaternions conjugated and sign
aligned; equal-time runs keep their first key and their last 1/1000 frame later. The JSON has
every animation with its raw keys per bone and the fields above.

## ODB: object database (425 files)

Read by `Odb_Read` (src/seg2/odb_reader.cpp) into `OdbFile` (include/types/odb_file.h), through
`GameObjectManager::getOdb` (shared by name), called by `GameObjectManager::makeObject` (a
scripted object's parts) and `AnimWorldObject::load` (each part's table).

```
AnimStates [n] { AS_xxx ... }        # 425 files
Parts [n] { { Name "desc" Value 0 Position x y z Forward x y z Up x y z } ... }   # 19 files
```

| Keyword | Name | Field |
|---|---|---|
| 0x2C | AnimStates | entry i: the animation-state keyword of ADB animation i (`TokenList::setAt(token, i)`); the game finds an animation with `data->indexOf(state)` (`ui_model_item`, `ui_command_item`, `game_settings`; scripts set states) |
| 0x2D | Parts | child objects: `makeObject` makes one per record (`gObjectDescDb->find(name)`, position, orientation) and attaches it |
| 0x2E | Name | the child's object description (8 chars) |
| 0x2F | Value | `OdbRecord::unk8`, 0 in every file; use unknown |
| 0x30 / 0x31 / 0x32 | Position / Forward / Up | the child's place (world units, relative to the object) |
| 0x2B | Ignored | an empty case in the reader; unused |

The table's keywords are the OBB animation-state values (`gObbKeywords`' `AS_` names, context
`AnimState` in ODB.tsv: 144 confirmed): the ADB animation at the same index has the matching
name in every set (AS_MOVE "move" 101, AS_IDLE "idle" 184, AS_HIT1 "hit1" 118, AS_A0 "a0" 133
...). Values 0xB7-0xCC are UI states not in `gObbKeywords`; named after their ADB animations
(tentative: AS_PRESS, AS_NORMAL, AS_GETFOCUS, AS_INFOCUS, AS_UNFOCUS, AS_RTOUT ... used by
`ui_command_item` 0xC1-0xC4, `ui_model_item` 0xB7/0xBD/0xBF). 0xBC never appears. Seven UI
ODBs have a string `"noname"` as the only entry: `nextToken` then returns the token type
(2), so the table holds 2. In the generic dump the table's entries print as raw `kNN` (the
structural names take the empty context; 0x2C-0x32 would collide).

**Converter**: in the model set's JSON (`odb.animStates` with names, `odb.records`), and the
records as empty nodes `<STEM>.odb/<name>` (world units, orientation from forward/up). The
names come from OBB.tsv's context `AS` (worker S: `GameObject::enterBehavior` plays the
animation whose table entry is the behaviour state's AnimationState), then ODB.tsv's
`AnimState` rows for the UI states; the glTF animations are named `<state>/<name>`
(`AS_MOVE/move`) and the JSON animations carry `state`.

## BVB: bounding volume (32 files)

Read by `GolBoundingVolume::load` (src/seg2/gol_bounding_volume.cpp) via
`TrackObjManager::acquireBoundingVolume` (part bit 0x200): 15 TRACKOBJ objects (roofs, ramps,
tents) and every track's `COLLIDE.BVB` (17).

| Keyword | Name | Field |
|---|---|---|
| 0x27 | Materials | `GolModelMaterialTable::read`: MDB names (grass, sand, water, reset, dirtroad ...): a ray hit reports the face's material |
| 0x34 | Vertices | `GdbVertexArray` floats |
| 0x2D | Faces | v0 v1 v2 material |
| 0x8E | FixedNodes | front back (-1 solid, -2 empty, else a node) nx ny nz (ints / 2^30) faceStart faceCount; all 32 files |
| 0x8B | Nodes | the float form: front back (int, 0x8C Solid, 0x8D Empty) nx ny nz d faceStart faceCount; d is read and dropped; unused |

A node's plane passes through its first face's first vertex (`rayTest`, `containsPoint`).
**Converter** (`volumes`): JSON (all fields) and a glb of the mesh, one coloured primitive
per material.

## BBB: per-bone boxes (23 files)

`Bbb_Read` (src/seg2/bbb_reader.cpp) via `TrackObjManager::acquireSkeleton` when the object
description has flag 0x400: `Boxes [n] { minx miny minz maxx maxy maxz ... }`, one box per
skeleton bone in the bone's space and model units (`WorldObject::collideParts`,
`GameObject::showDebugBoxes`). Every file has as many boxes as its SDB has bones.
**Converter**: JSON and a glb of the bind-pose skeleton with a box under each bone.

## BDB: BSP tree (17 files, one per track)

`BspTree::load` (src/seg2/bsp_tree.cpp) via `TrackObjManager::acquireBdb` and
`N64Scene::loadResources`; the track's world model is drawn leaf by leaf
(`GolBspModelEntity`, `N64Model::buildNodeDisplayList`).

| Keyword | Name | Field |
|---|---|---|
| 0x27 | Nodes | the node list |
| 0x28 | Split | parent front back (negative: none) nx ny nz d; front when n.p + d >= 0 |
| 0x29 | Leaf | parent first count bound visStart visCount: commands first..first+count of the GDB, bounds index (-1 none), run of VisibleLeaves |
| 0x2A | LeafBounds | min xyz, max xyz (`Frustum_TestBox`) |
| 0x2B | VisibleLeaves | node indices (`cullFrustumVis`) |

In every file the leaves' runs cover the GDB's command list exactly once.
**Converter**: JSON (nodes, bounds, visible lists, coverage) and a glb with the GDB cut into
one mesh per leaf (`leaf<i>.mesh`, the material in effect carried over) and each leaf's box as
lines.

## Outputs

| Kind | Writes | Count |
|---|---|---|
| `models` | `models/GAMEDATA/.../<STEM>.glb` + `.json`, `index.tsv` | 636 sets: 615 meshes (340 skinned), 494 skeletons, 1,544 glTF animations, 341 textured materials (43 MB) |
| `volumes` | `volumes/GAMEDATA/.../<FILE>.glb` + `.json`, `index.tsv` | 72 files (32 BVB, 23 BBB, 17 BDB) |

Every glb passes `_glb.check` (chunks, views, accessor sizes and min/max, index and joint
ranges, increasing animation times, unit rotations).

## Proposals (not made)

Field names (src/include), from the readers above:
- `GolModelBase` (include/types/gol_model_base.h): `unkC`/`unk10` -> `positions`/`vertexArray`,
  `unk14` -> `faces`, `unk18` -> `facePlanes`, `unk1C` -> `commandCount`, `unk20` -> `commands`,
  `unk24` -> `boundCenter`, `unk30` -> `boundRadius`, `unk34` -> `halfExtent`, `unk40` ->
  `scale`, `unk44` -> `dirtyFlags`.
- `N64VertexArray_Vertex`: `unk0/2/4` -> `x/y/z`, `unk6` -> `flag`, `unk8/A` -> `s/t`,
  `unkC..F` -> `r g b a` (or nx ny nz for lit arrays): the `Vtx` layout.
- `GdbModelIndexArray::Indices`: `unk1..3` -> `a b c` (vertex-buffer slots).
- `CmbModelPartData`: `field20` -> `trackBase`, `field24` -> `frames`, `field26` ->
  `loopFrames`; comment that `speed` is key frames per millisecond.
- `OdbFile::unk8` -> `animStates`; `OdbRecord::unkC/unk18/unk24` -> `pos/forward/up`.
- `BbbRecord::unk0/unkC` -> `min/max`; `BspTree_Leaf::unk0/unk4` -> `first/count` (as
  `SortedTreeNode` already calls them).
- Comment on `GolTransform::setRotation`: points are rotated by the conjugate of the quaternion
  (row-vector matrices).

Shared files:
- `docs/resources.md`: the sections above can be lifted; `docs/assets.md`: rows for the
  `models` and `volumes` kinds.
- `tools/assets/keywords/OBB.tsv` (context `AS`): could take the UI states 0xB7-0xCC from
  ODB.tsv; note that `gObbKeywords` gives 0x45 to both AS_ENTER and AS_EXPLODE and 0x27 to AS_A0, AS_NONE and
  AS_NONAME (ODB.tsv uses the first).
- `gol_bin.py` (optional): a way for a keyword to switch the context of the tokens inside its
  block (ODB AnimStates), so the generic dump could name the table entries.

## Open questions

- Handedness: taken as right handed (setOrientation's cross product, N64 conventions); not
  checked against a rendered frame.
- The material search order across loaded sets (see GDB); the 0x1000 opacity mapping.
- `N64Skeleton::buildScaledBoneMatrices` (scales only bone translations) has no known caller.
- 133 models have an SDB/ADB but no bone words: their skeleton animates without moving the mesh
  (attachments?); which code uses those poses is not traced.
- `OdbRecord::unk8` (always 0) and AS value 0xBC.
