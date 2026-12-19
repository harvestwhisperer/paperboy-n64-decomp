# src/seg2/effect_database — EffectDatabase, the Master.EDB record database

## Summary
- Purpose: the one instance `gEffectDatabase`, itself a record: a growable array (by 20) of
  records. The EDB reader (edb_reader) adds one per entry by type (`addType1__14EffectDatabasePCc`..
  `addType4__14EffectDatabasePCc`, named with `Name8_ToBaseName`); `findByName__14EffectDatabasePCc` finds one by name;
  `loadUsed__14EffectDatabase` deletes the unused ones (unk4 clear) and loads per type (0x30000: a texture
  set and a model handle into list 2; 0x50000: one handle into list 1; 0x70000: `count`
  handles into list 5; others nothing); `releaseAll__14EffectDatabase` releases them and deletes every record.
  The loaders use track_obj_manager's resource manager `gTrackObjManager` (`acquireTextures__15TrackObjManagerPCc`, `acquireMaterials__15TrackObjManagerPCc`,
  `makeTrackObj__15TrackObjManagerP10ObjectDescUcUcll`, ...).
- Data: `gEffectDatabase` (its `.data`, `NULL`), then a pad.
- The purge and grow loops are inlined into their callers and also emitted alone (`purgeUnused`, `grow`), by `-O3`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `releaseAll__14EffectDatabase` | release and delete all records | effect_master | matching |  |
| `loadUsed__14EffectDatabase` | purge unused, load per type | effect_master | matching |  |
| `loadParticle__14EffectDatabaseP20ParticleEffectRecord`, `loadTrail__14EffectDatabaseP17TrailEffectRecord`, `loadModel__14EffectDatabaseP17ModelEffectRecord` | load types 0x30000, 0x70000, 0x50000 |  | matching |  |
| `releaseModel__14EffectDatabaseP17ModelEffectRecord`, `releaseTrail__14EffectDatabaseP17TrailEffectRecord`, `releaseParticle__14EffectDatabaseP20ParticleEffectRecord` | release types 0x50000, 0x70000, 0x30000 |  | matching |  |
| `releaseType4__14EffectDatabaseP17EffectType4Record`..`loadType1__14EffectDatabaseP17EffectType1Record` | empty loaders/releasers of the other types |  | matching |  |
| `purgeUnused__14EffectDatabase` | purge unused records (unused) |  | matching |  |
| `addType1__14EffectDatabasePCc`..`addType4__14EffectDatabasePCc`, `add__14EffectDatabaseP12EffectRecordPCc` | add a record of each type / an existing one | edb_reader | matching |  |
| `findByName__14EffectDatabasePCc` | find by name | effect_master, obb_loader, track_obj_manager | matching |  |
| `grow__14EffectDatabase`, `init__14EffectDatabase` | grow (unused); empty | effect_master | matching |  |
| `_._14EffectDatabase` | destructor | effect_master | matching | `_._14EffectDatabase` |
| `__14EffectDatabase` | constructor | effect_master | matching | `__14EffectDatabase` |

## Structure
Built `-O3`, the whole TU matches. Source order: constructor, destructor, `init`, `grow`, `findByName`, `add`, `addType4` ..
`addType1`, `purgeUnused`, `releaseAll`, `loadUsed`, then each type's load and release: types 1, 2, the palette cycle,
particle, trail, 4, model. `loadParticle` and `loadTrail` are in place (over the limit of 80) because they read the globals
and write the record through accessors; the accessors of the globals also give their load order.
