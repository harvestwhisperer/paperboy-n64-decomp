#include "common.h"
#include "types/particle_system.h"
#include "types/effect_database.h"
#include "types/effect_type4_record.h"
#include "types/model_effect_record.h"
#include "types/palette_cycle_record.h"
#include "types/particle_effect_record.h"
#include "types/effect_type2_record.h"
#include "types/trail_effect_record.h"
#include "types/effect_resources.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
#include "src/seg2/effect_database.h"
#include "src/seg2/effect_resources.h"
#include "src/seg2/track_obj_manager.h"
#include "types/unk_800CAA20.h"
#include "src/seg2/object_desc_db.h"
#include "types/object_desc_db.h"
#include "src/seg2/player.h"
#include "src/seg2/particle_system.h"

// The record's 8-character name (EffectRecord 0x14).
static inline char* recordName(EffectRecord* rec) {
    return (char*)&rec->unk14;
}

void EffectDatabase::releaseAll() {
    u32 i;

    for (i = 0; i < count; i++) {
        EffectRecord* rec = records[i];
        switch (rec->unk1C) {
            case 0x10000:
                releaseType1((EffectType1Record*)rec);
                break;
            case 0x20000:
                releaseType2((EffectType2Record*)rec);
                break;
            case 0x30000:
                releaseParticle((ParticleEffectRecord*)rec);
                break;
            case 0x70000:
                releaseTrail((TrailEffectRecord*)rec);
                break;
            case 0x40000:
                releaseType4((EffectType4Record*)rec);
                break;
            case 0x50000:
                releaseModel((ModelEffectRecord*)rec);
                break;
            case 0x60000:
                releasePaletteCycle((PaletteCycleRecord*)rec);
                break;
        }
    }
    while (count != 0) {
        delete records[--count];
    }
    if (capacity != 0) {
        if (records != NULL) {
            delete[] records;
        }
        records = NULL;
    }
}

// Deletes the records no effect was made from (unk4 clear), filling each gap from the end.
static inline void purgeUnused(EffectDatabase* db) {
    u32 i = 0;

    while (TRUE) {
        if (i >= db->count) {
            break;
        }
        if (db->records[i]->unk4 != 0) {
            i++;
        } else {
            db->count--;
            delete db->records[i];
            db->records[i] = db->records[db->count];
        }
    }
}

void EffectDatabase::loadUsed() {
    u32 i;

    ::purgeUnused(this);
    for (i = 0; i < count; i++) {
        EffectRecord* rec = records[i];
        switch (rec->unk1C) {
            case 0x10000:
                loadType1((EffectType1Record*)rec);
                break;
            case 0x20000:
                loadType2((EffectType2Record*)rec);
                break;
            case 0x30000:
                loadParticle((ParticleEffectRecord*)rec);
                break;
            case 0x70000:
                loadTrail((TrailEffectRecord*)rec);
                break;
            case 0x40000:
                loadType4((EffectType4Record*)rec);
                break;
            case 0x50000:
                loadModel((ModelEffectRecord*)rec);
                break;
            case 0x60000:
                loadPaletteCycle((PaletteCycleRecord*)rec);
                break;
        }
    }
}

#ifdef NON_MATCHING
// differs: gGameContextPtr loads and the 20s scheduled differently
void EffectDatabase::loadParticle(ParticleEffectRecord* rec) {
    TrackObjManager* res = gTrackObjManager;
    Unk_800CAA20* handle;

    rec->unk10 = (s32)res->acquireTextures(rec->unk6C);
    rec->unkC = (s32)gTrackObjManager->acquireMaterials(rec->unk6C);
    handle = (Unk_800CAA20*)res->makeTrackObj(NULL, 0, 0, 0x800, gGameContextPtr->unk10);
    ((ParticleSystem*)handle->unk3C)->init((Unk_80123340*)gGameContextPtr->unk48->unk6C, gGameContextPtr->unk48->unk78, 20, 20);
    gEffectResources->lists[2].add(handle);
    rec->unk8 = (s32)handle;
}
#else
INCLUDE_ASM("src/seg2/effect_database", loadParticle__14EffectDatabaseP20ParticleEffectRecord);
#endif

#ifdef NON_MATCHING
// differs: saved-register order; gGameContextPtr loads scheduled differently
void EffectDatabase::loadTrail(TrailEffectRecord* rec) {
    TrackObjManager* res = gTrackObjManager;
    u32 i;

    rec->unk10 = (s32)res->acquireTextures(rec->unk20);
    rec->unkC = (s32)gTrackObjManager->acquireMaterials(rec->unk20);
    rec->handles = new Unk_800CAA20*[rec->count];
    for (i = 0; i < rec->count; i++) {
        Unk_800CAA20* handle = (Unk_800CAA20*)res->makeTrackObj(NULL, 0, 0, 0x1000, gGameContextPtr->unk10);
        *handle->unk3C = gGameContextPtr->unk48->unk6C;
        gEffectResources->lists[5].add(handle);
        rec->handles[i] = handle;
    }
}
#else
INCLUDE_ASM("src/seg2/effect_database", loadTrail__14EffectDatabaseP17TrailEffectRecord);
#endif

void EffectDatabase::releaseModel(ModelEffectRecord* rec) {
    Unk_800CAA20* handle = (Unk_800CAA20*)rec->unk8;
    rec->unk8 = 0;
    gTrackObjManager->deleteTrackObj((TrackObj*)handle, gObjectDescDb->find(rec->unk20), 0, 0);
}

#ifdef NON_MATCHING
// differs: gGameContextPtr->unk10 loaded after the 15
void EffectDatabase::loadModel(ModelEffectRecord* rec) {
    TrackObjManager* res = gTrackObjManager;
    Unk_800CAA20* handle;

    handle = (Unk_800CAA20*)res->makeTrackObj(gObjectDescDb->find(rec->unk20), 0, 0, 15, gGameContextPtr->unk10);
    gEffectResources->lists[1].addNamed(recordName(rec), handle);
    rec->unk8 = (s32)handle;
}
#else
INCLUDE_ASM("src/seg2/effect_database", loadModel__14EffectDatabaseP17ModelEffectRecord);
#endif

void EffectDatabase::releaseType4(EffectType4Record* rec) {
}

void EffectDatabase::loadType4(EffectType4Record* rec) {
}

void EffectDatabase::releaseTrail(TrailEffectRecord* rec) {
    TrackObjManager* res = gTrackObjManager;
    u32 i;

    res->releaseTextures(rec->unk20, (N64TextureSet*)rec->unk10);
    res->releaseMaterials(rec->unk20, (N64MaterialSet*)rec->unkC);
    for (i = 0; i < rec->count; i++) {
        res->deleteTrackObj((TrackObj*)rec->handles[i], NULL, 0, 0);
        rec->handles[i] = NULL;
    }
    if (rec->handles != NULL) {
        delete[] rec->handles;
    }
    rec->handles = NULL;
}

void EffectDatabase::releaseParticle(ParticleEffectRecord* rec) {
    Unk_800CAA20* handle = (Unk_800CAA20*)rec->unk8;
    TrackObjManager* res = gTrackObjManager;

    rec->unk8 = 0;
    res->releaseTextures(rec->unk6C, (N64TextureSet*)rec->unk10);
    res->releaseMaterials(rec->unk6C, (N64MaterialSet*)rec->unkC);
    res->deleteTrackObj((TrackObj*)handle, NULL, 0, 0);
}

void EffectDatabase::releasePaletteCycle(PaletteCycleRecord* rec) {
}

void EffectDatabase::loadPaletteCycle(PaletteCycleRecord* rec) {
}

void EffectDatabase::releaseType2(EffectType2Record* rec) {
}

void EffectDatabase::loadType2(EffectType2Record* rec) {
}

void EffectDatabase::releaseType1(EffectType1Record* rec) {
}

void EffectDatabase::loadType1(EffectType1Record* rec) {
}

void EffectDatabase::purgeUnused() {
    ::purgeUnused(this);
}

// Grows the record array by 20.
static inline void growRecords(EffectDatabase* db) {
    EffectRecord** old = db->records;

    db->records = new EffectRecord*[db->capacity + 20];
    if (db->capacity != 0) {
        memcpy(db->records, old, db->capacity * sizeof(EffectRecord*));
        if (old != NULL) {
            delete[] old;
        }
    }
    db->capacity += 20;
}

// Names a new record and appends it.
static inline void addRecord(EffectDatabase* db, EffectRecord* rec, const char* name) {
    Name8_ToBaseName(recordName(rec), name);
    if (db->count == db->capacity) {
        growRecords(db);
    }
    db->records[db->count] = rec;
    db->count++;
}

EffectType1Record* EffectDatabase::addType1(const char* name) {
    EffectType1Record* rec = new EffectType1Record;
    addRecord(this, rec, name);
    return rec;
}

EffectType2Record* EffectDatabase::addType2(const char* name) {
    EffectType2Record* rec = new EffectType2Record;
    addRecord(this, rec, name);
    return rec;
}

PaletteCycleRecord* EffectDatabase::addPaletteCycle(const char* name) {
    PaletteCycleRecord* rec = new PaletteCycleRecord;
    addRecord(this, rec, name);
    return rec;
}

TrailEffectRecord* EffectDatabase::addTrail(const char* name) {
    TrailEffectRecord* rec = new TrailEffectRecord;
    addRecord(this, rec, name);
    return rec;
}

ParticleEffectRecord* EffectDatabase::addParticle(const char* name) {
    ParticleEffectRecord* rec = new ParticleEffectRecord;
    addRecord(this, rec, name);
    return rec;
}

ModelEffectRecord* EffectDatabase::addModel(const char* name) {
    ModelEffectRecord* rec = new ModelEffectRecord;
    addRecord(this, rec, name);
    return rec;
}

EffectType4Record* EffectDatabase::addType4(const char* name) {
    EffectType4Record* rec = new EffectType4Record;
    addRecord(this, rec, name);
    return rec;
}

void EffectDatabase::add(EffectRecord* rec, const char* name) {
    addRecord(this, rec, name);
}

EffectRecord* EffectDatabase::findByName(const char* name) {
    u32 i;

    for (i = 0; i < count; i++) {
        if (Name8_ICompare(name, (char*)&records[i]->unk14) == 0) {
            return records[i];
        }
    }
    return NULL;
}

void EffectDatabase::grow() {
    growRecords(this);
}

void EffectDatabase::init() {
}


EffectDatabase::~EffectDatabase() {
    gEffectDatabase = NULL;
}

EffectDatabase::EffectDatabase() {
    records = NULL;
    count = 0;
    capacity = 0;
    gEffectDatabase = this;
}
