# src/seg2/tu_E3450 — EffectDatabase, the Master.EDB record database

## Summary
- Purpose: the one instance `gEffectDatabase`, itself a record: a growable array (by 20) of
  records. The EDB reader (tu_8AF90) adds one per entry by type (`addType1__14EffectDatabasePCc`..
  `addType4__14EffectDatabasePCc`, named with `Name8_ToBaseName`); `findByName__14EffectDatabasePCc` finds one by name;
  `loadUsed__14EffectDatabase` deletes the unused ones (unk4 clear) and loads per type (0x30000: a texture
  set and a model handle into list 2; 0x50000: one handle into list 1; 0x70000: `count`
  handles into list 5; others nothing); `releaseAll__14EffectDatabase` releases them and deletes every record.
  The loaders use tu_90C10's resource manager `gTrackObjManager` (`acquireTextures__15TrackObjManagerPCc`, `acquireMaterials__15TrackObjManagerPCc`,
  `makeTrackObj__15TrackObjManagerP10ObjectDescUcUcll`, ...).
- Data: `gEffectDatabase` (its `.data`, `NULL`; `extern` while stubs remain).
- The purge and grow loops are inlined into their callers and also emitted alone
  (`purgeUnused__14EffectDatabase`, `grow__14EffectDatabase`): `static inline` helpers here.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `releaseAll__14EffectDatabase` | release and delete all records | tu_E1810 | matching |  |
| `loadUsed__14EffectDatabase` | purge unused, load per type | tu_E1810 | matching |  |
| `loadParticle__14EffectDatabaseP20ParticleEffectRecord`, `loadTrail__14EffectDatabaseP17TrailEffectRecord`, `loadModel__14EffectDatabaseP17ModelEffectRecord` | load types 0x30000, 0x70000, 0x50000 |  | NON_MATCHING tier 1: load scheduling |  |
| `releaseModel__14EffectDatabaseP17ModelEffectRecord`, `releaseTrail__14EffectDatabaseP17TrailEffectRecord`, `releaseParticle__14EffectDatabaseP20ParticleEffectRecord` | release types 0x50000, 0x70000, 0x30000 |  | matching |  |
| `releaseType4__14EffectDatabaseP17EffectType4Record`..`loadType1__14EffectDatabaseP17EffectType1Record` | empty loaders/releasers of the other types |  | matching |  |
| `purgeUnused__14EffectDatabase` | purge unused records (unused) |  | matching |  |
| `addType1__14EffectDatabasePCc`..`addType4__14EffectDatabasePCc`, `add__14EffectDatabaseP12EffectRecordPCc` | add a record of each type / an existing one | tu_8AF90 | matching |  |
| `findByName__14EffectDatabasePCc` | find by name | tu_E1810, tu_8D9F0, tu_90C10 | matching |  |
| `grow__14EffectDatabase`, `init__14EffectDatabase` | grow (unused); empty | tu_E1810 | matching |  |
| `_._14EffectDatabase` | destructor | tu_E1810 | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._14EffectDatabase` |
| `__14EffectDatabase` | constructor | tu_E1810 | matching | `__14EffectDatabase` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
