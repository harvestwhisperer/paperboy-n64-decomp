#ifndef EFFECT_DATABASE_H
#define EFFECT_DATABASE_H

#pragma interface

#include "common.h"
#include "types/effect_record.h"

struct EffectType4Record;
struct ModelEffectRecord;
struct PaletteCycleRecord;
struct ParticleEffectRecord;
struct EffectType2Record;
struct EffectType1Record;
struct TrailEffectRecord;

// effect_database: the Master.EDB record database, the one instance gEffectDatabase (itself a record).
// The EDB reader (edb_reader) adds one record per entry by type (addType1..addType4);
// loadUsed loads what each record needs (resources into the lists of gEffectResources),
// releaseAll releases it and deletes the records.
struct EffectDatabase : EffectRecord {
    /* 0x20 */ EffectRecord** records;
    /* 0x24 */ u32 count;
    /* 0x28 */ u32 capacity;

    EffectDatabase();
    ~EffectDatabase();

    void releaseAll();
    void loadUsed();
    void loadParticle(ParticleEffectRecord* rec);
    void loadTrail(TrailEffectRecord* rec);
    void releaseModel(ModelEffectRecord* rec);
    void loadModel(ModelEffectRecord* rec);
    void releaseType4(EffectType4Record* rec);
    void loadType4(EffectType4Record* rec);
    void releaseTrail(TrailEffectRecord* rec);
    void releaseParticle(ParticleEffectRecord* rec);
    void releasePaletteCycle(PaletteCycleRecord* rec);
    void loadPaletteCycle(PaletteCycleRecord* rec);
    void releaseType2(EffectType2Record* rec);
    void loadType2(EffectType2Record* rec);
    void releaseType1(EffectType1Record* rec);
    void loadType1(EffectType1Record* rec);
    void purgeUnused();
    EffectType1Record* addType1(const char* name);
    EffectType2Record* addType2(const char* name);
    PaletteCycleRecord* addPaletteCycle(const char* name);
    TrailEffectRecord* addTrail(const char* name);
    ParticleEffectRecord* addParticle(const char* name);
    ModelEffectRecord* addModel(const char* name);
    EffectType4Record* addType4(const char* name);
    void add(EffectRecord* rec, const char* name);
    EffectRecord* findByName(const char* name);
    void grow();
    void init();
};
SIZE_ASSERT(EffectDatabase, 0x2C);

#endif
