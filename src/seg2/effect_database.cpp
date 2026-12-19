#include "common.h"
#include "types/particle_system.h"
#include "types/trail.h"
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

EffectDatabase* gEffectDatabase = NULL;

static inline void setTextures(EffectRecord* rec, s32 v) {
    rec->unk10 = v;
}

static inline void setMaterials(EffectRecord* rec, s32 v) {
    rec->unkC = v;
}

static inline void setHandle(EffectRecord* rec, s32 v) {
    rec->unk8 = v;
}

static inline TrackObjManager* trackObjs() {
    return gTrackObjManager;
}

static inline GameContext* context() {
    return gGameContextPtr;
}

static inline N64Platform* platform() {
    return context()->unk48->unk6C;
}

static inline s32 device() {
    return context()->unk48->unk78;
}

static inline EffectResources* resources() {
    return gEffectResources;
}

static inline ParticleSystem* systemOf(Unk_800CAA20* handle) {
    return (ParticleSystem*)handle->unk3C;
}

static inline s32 contextId() {
    return context()->unk10;
}

// The record's 8-character name (EffectRecord 0x14).
static inline char* recordName(EffectRecord* rec) {
    return (char*)&rec->unk14;
}

EffectDatabase::EffectDatabase() {
    records = NULL;
    count = 0;
    capacity = 0;
    gEffectDatabase = this;
}

EffectDatabase::~EffectDatabase() {
    gEffectDatabase = NULL;
}

void EffectDatabase::init() {
}

// Grows the record array by 20.
void EffectDatabase::grow() {
    EffectRecord** old = records;

    records = new EffectRecord*[capacity + 20];
    if (capacity != 0) {
        memcpy(records, old, capacity * sizeof(EffectRecord*));
        if (old != NULL) {
            delete[] old;
        }
    }
    capacity += 20;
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

// Names a new record and appends it.
void EffectDatabase::add(EffectRecord* rec, const char* name) {
    Name8_ToBaseName(recordName(rec), name);
    if (count == capacity) {
        grow();
    }
    records[count] = rec;
    count++;
}

EffectType4Record* EffectDatabase::addType4(const char* name) {
    EffectType4Record* rec = new EffectType4Record;
    add(rec, name);
    return rec;
}

ModelEffectRecord* EffectDatabase::addModel(const char* name) {
    ModelEffectRecord* rec = new ModelEffectRecord;
    add(rec, name);
    return rec;
}

ParticleEffectRecord* EffectDatabase::addParticle(const char* name) {
    ParticleEffectRecord* rec = new ParticleEffectRecord;
    add(rec, name);
    return rec;
}

TrailEffectRecord* EffectDatabase::addTrail(const char* name) {
    TrailEffectRecord* rec = new TrailEffectRecord;
    add(rec, name);
    return rec;
}

PaletteCycleRecord* EffectDatabase::addPaletteCycle(const char* name) {
    PaletteCycleRecord* rec = new PaletteCycleRecord;
    add(rec, name);
    return rec;
}

EffectType2Record* EffectDatabase::addType2(const char* name) {
    EffectType2Record* rec = new EffectType2Record;
    add(rec, name);
    return rec;
}

EffectType1Record* EffectDatabase::addType1(const char* name) {
    EffectType1Record* rec = new EffectType1Record;
    add(rec, name);
    return rec;
}

// Deletes the records no effect was made from (unk4 clear), filling each gap from the end.
void EffectDatabase::purgeUnused() {
    u32 i = 0;

    while (TRUE) {
        if (i >= count) {
            break;
        }
        if (records[i]->unk4 != 0) {
            i++;
        } else {
            count--;
            delete records[i];
            records[i] = records[count];
        }
    }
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

void EffectDatabase::loadUsed() {
    u32 i;

    purgeUnused();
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

void EffectDatabase::loadType1(EffectType1Record* rec) {
}

void EffectDatabase::releaseType1(EffectType1Record* rec) {
}

void EffectDatabase::loadType2(EffectType2Record* rec) {
}

void EffectDatabase::releaseType2(EffectType2Record* rec) {
}

void EffectDatabase::loadPaletteCycle(PaletteCycleRecord* rec) {
}

void EffectDatabase::releasePaletteCycle(PaletteCycleRecord* rec) {
}

void EffectDatabase::loadParticle(ParticleEffectRecord* rec) {
    TrackObjManager* res = trackObjs();
    Unk_800CAA20* handle;

    setTextures(rec, (s32)res->acquireTextures(rec->unk6C));
    setMaterials(rec, (s32)trackObjs()->acquireMaterials(rec->unk6C));
    handle = (Unk_800CAA20*)res->makeTrackObj(NULL, 0, 0, 0x800, contextId());
    systemOf(handle)->init((Unk_80123340*)platform(), device(), 20, 20);
    resources()->lists[2].add(handle);
    setHandle(rec, (s32)handle);
}

void EffectDatabase::releaseParticle(ParticleEffectRecord* rec) {
    Unk_800CAA20* handle = (Unk_800CAA20*)rec->unk8;
    TrackObjManager* res = gTrackObjManager;

    rec->unk8 = 0;
    res->releaseTextures(rec->unk6C, (N64TextureSet*)rec->unk10);
    res->releaseMaterials(rec->unk6C, (N64MaterialSet*)rec->unkC);
    res->deleteTrackObj((TrackObj*)handle, NULL, 0, 0);
}

void EffectDatabase::loadTrail(TrailEffectRecord* rec) {
    TrackObjManager* res = trackObjs();
    u32 i;

    setTextures(rec, (s32)res->acquireTextures(rec->unk20));
    setMaterials(rec, (s32)trackObjs()->acquireMaterials(rec->unk20));
    rec->handles = new Unk_800CAA20*[rec->count];
    for (i = 0; i < rec->count; i++) {
        Unk_800CAA20* handle = (Unk_800CAA20*)res->makeTrackObj(NULL, 0, 0, 0x1000, contextId());
        ((Trail*)handle->unk3C)->platform = platform();
        resources()->lists[5].add(handle);
        rec->handles[i] = handle;
    }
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

void EffectDatabase::loadType4(EffectType4Record* rec) {
}

void EffectDatabase::releaseType4(EffectType4Record* rec) {
}

void EffectDatabase::loadModel(ModelEffectRecord* rec) {
    TrackObjManager* res = gTrackObjManager;
    Unk_800CAA20* handle;

    handle = (Unk_800CAA20*)res->makeTrackObj(gObjectDescDb->find(rec->unk20), 0, 0, 15, contextId());
    resources()->lists[1].addNamed(recordName(rec), handle);
    rec->unk8 = (s32)handle;
}

void EffectDatabase::releaseModel(ModelEffectRecord* rec) {
    Unk_800CAA20* handle = (Unk_800CAA20*)rec->unk8;
    rec->unk8 = 0;
    gTrackObjManager->deleteTrackObj((TrackObj*)handle, gObjectDescDb->find(rec->unk20), 0, 0);
}
