# src/seg2/track_obj_manager — TrackObjManager, the track-object manager

## Summary
- Purpose: the track-object manager (`gTrackObjManager`), a seg2 name table (`LongNameTable`,
  long_name_table): each resource file (`.TDB` texture tables, `.MDB` material sets, `.GDB` models,
  `.SDB` skeletons, `.BBB` part bounds, `.ADB` animation sets, `.BDB`, `.BVB` bounding volumes;
  the `.xDF` text forms when not `binary`) is loaded once through the platform factory and
  counted (`refs`/`items`, 1500 slots, indexed by the name table's value - 1). It makes and
  deletes track objects (`makeTrackObj__15TrackObjManagerP10ObjectDescUcUcll`, `deleteTrackObj__15TrackObjManagerP8TrackObjP10ObjectDescUcUc`) and the entities of the one being
  loaded (`cur`). It keeps the house sets "ssnons", "sssubs", "ssdelv" (non-subscribers,
  subscribers, delivered) and "generic" for the whole track, with a material table each.
- Strings: "TrackObj", "S" (heap tags pushed on `gDirectoryStack` while the house sets load),
  "GAMEDATA\\TRACKS\\" + track name + ".WDF", "GAMEDATA" (current directory), "BG" (in the
  frame function `drawWorld__15TrackObjManager`).
- Data owned: `.rodata` "NULL" (unreferenced, stays a stub), the literals (scope `literal`),
  the vtable `_vt.15TrackObjManager` (INCLUDE_RODATA: `#pragma interface` keeps the compiler from emitting
  it; it sits between the literals of the functions before and after), two literals after it.
  `.data` `D_801272B0`..`gTrackObjManager` (stays asm while stubs remain).
- Types: `TrackObjManager` (`include/types/track_obj_manager.h`); `LongNameTable` and `BspTree`
  minimal definitions for their owners (S2, S1).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `loadHouseSets__15TrackObjManager` | loads the house sets, makes their material tables | NON_MATCHING tier 1 (two instructions swapped) |
| `enterTrackDir__15TrackObjManager` | sets the track directory | NON_MATCHING tier 1 (register) |
| `releaseHouseSets__15TrackObjManager` | releases the house sets | matching code, kept asm with the two above (their literals' order) |
| `acquireTextures__15TrackObjManagerPCc`/`releaseTextures__15TrackObjManagerPCcP13N64TextureSet` | TDB acquire/release | matching |
| `acquireMaterials__15TrackObjManagerPCc`/`releaseMaterials__15TrackObjManagerPCcP14N64MaterialSet` | MDB acquire/release | matching |
| `acquireSkeleton__15TrackObjManagerPCcPPv`/`releaseSkeleton__15TrackObjManagerPCcP15GolSkeletonBasePPv` | SDB (+ BBB data) acquire/release | matching |
| `acquireAnims__15TrackObjManagerPCcl`/`releaseAnims__15TrackObjManagerPCcP17GolAnimationTable` | ADB acquire (0.8 scale unless full size)/release | matching |
| `acquireBdb__15TrackObjManagerPCc`/`releaseBdb__15TrackObjManagerPCcP7BspTree` | BDB acquire/release | matching |
| `acquireModel__15TrackObjManagerPCcl`/`releaseModel__15TrackObjManagerPCclP8N64Model` | GDB acquire (shared or own)/release | matching |
| `drawWorld__15TrackObjManager` | the frame: begin scene, the game state's world when it loads level data and no UI screen covers it (backdrop, else "BG" through the rig's fixed camera without z-buffer; the cheat's `vfunc50` pass; the collision world object if `D_801272C4`; the round's objects if `D_801272C0`), the state's and the UI's drawing, end scene, swap | NON_MATCHING tier 1 (`this`/object manager swap s4/s5) |
| `acquireBoundingVolume__15TrackObjManagerPCc`/`releaseBoundingVolume__15TrackObjManagerPCcP17GolBoundingVolume` | BVB acquire/release | matching |
| `makeBillboard__15TrackObjManagerPCc` | makes the billboard (`GolBillboard`) of a Master.EDB record (`Unk_800CA08C`: its size at 0x24/0x28; the record is marked used at 4 before the NULL test, a game bug) | matching (pass 8) |
| `deleteTrail__15TrackObjManagerPv`..`makeParticles__15TrackObjManager` | delete/make the `unk3C` objects (trail's trail `Trail`, `ParticleSystem`) | matching (pass 4) |
| `deleteBillboard__15TrackObjManagerP12GolBillboard`..`makeMaterialTable__15TrackObjManager` | delete/make the entities and material tables | matching, `makeCulledEntity__15TrackObjManager` too (pass 4) |
| `findResource__15TrackObjManagerPCc` | index of a file name | matching |
| `deleteTrackObj__15TrackObjManagerP8TrackObjP10ObjectDescUcUc`, `makeTrackObj__15TrackObjManagerP10ObjectDescUcUcll` | delete / make and load a track object | matching |
| `setClearColor__15TrackObjManagerG9ColorRGBA` | sets the clear colour | matching |
| `_._15TrackObjManager` | destructor | NON_MATCHING (matches; base destructor still `_._13LongNameTable`) |
| `__15TrackObjManager` | constructor | matching (asm label) |
| `getHouseTable__15TrackObjManagerl`..`getInstance__15TrackObjManager` | accessors | matching |

## Reported to the coordinator
- Renames: `_vt.15TrackObjManager -> _vt.15TrackObjManager`, `_._15TrackObjManager -> _._15TrackObjManager`,
  `__15TrackObjManager -> __15TrackObjManager` (auto); S2's `_._13LongNameTable -> _._13LongNameTable`.
- Signatures changed (ROM call sites): `GolPlatform`/`N64Platform::vfunc3/4/5/7` return the
  texture table (`N64TextureSet`), material set (`N64MaterialSet`), model (`N64Model`) and
  `BspTree`; `vfunc16/17/18/20` take them (the factory's slot 1 is its destructor, so
  `vfuncN` is slot N+1); `GolMaterialDatabase::vfunc8()` -> `(GolRenderDevice*, const char*, s32)`;
  `GolSkeletonBase::vfunc5()` -> `(const char*, s32)`.
- Field types (not changed): `GolApp::unk78` is the `GolRenderDevice*` (cast here);
  `GolModelEntity::overrideAnim[0]` holds a `GolModelMaterialTable*` (track_obj, world_object);
  `GolModelBase::vfunc8`'s third argument is the binary flag (`s32`), not a parser.

## Pass 8
- `Unk_800CA08C` (`include/types/track_obj_manager.h`): the EffectRecord kind `makeBillboard` reads
  (f32 size at 0x24/0x28, a vector at 0x38 copied to the stack and unused). Its layout fits
  `EffectType1Record`/`EffectType2Record` (s32 `unk24`/`unk28` there; f32 here): which kind it is
  is open (edb_reader).
- `setImage(..., 1e37f)` goes through a `static inline` helper: the ROM has the 1e37 literal once
  per call; the default size is a float local (`lwc1`/`mfc1`, not `lui`).
- With `makeBillboard` compiled the `.rodata` object ends before the vtable stub: an `.align 3`
  before the stub gives the zero word.
- `D_801272B0`..`D_801272C4` (`.data`) declared in `track_obj_manager.h`: debug switches
  `drawWorld` reads (`C0`: draw the round's objects, `C4`: draw the collision world object).
