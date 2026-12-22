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
#include "types/track_obj.h"
#include "src/seg2/object_desc_db.h"
#include "types/object_desc_db.h"
#include "src/seg2/player.h"
#include "src/seg2/particle_system.h"

EffectDatabase* gEffectDatabase = NULL;

static inline void setTextures(EffectRecord* rec, N64TextureSet* v) {
    rec->textures = v;
}

static inline void setMaterials(EffectRecord* rec, N64MaterialSet* v) {
    rec->materials = v;
}

static inline void setHandle(EffectRecord* rec, TrackObj* v) {
    rec->handle = v;
}

static inline TrackObjManager* trackObjs() {
    return gTrackObjManager;
}

static inline GameContext* context() {
    return gGameContextPtr;
}

static inline N64Platform* platform() {
    return context()->app->platform;
}

static inline GolRenderDevice* device() {
    return context()->app->renderDevice;
}

static inline EffectResources* resources() {
    return gEffectResources;
}

static inline ParticleSystem* systemOf(TrackObj* handle) {
    return handle->particles;
}

static inline s32 contextId() {
    return context()->binaryFiles;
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
        if (Name8_ICompare(name, records[i]->name) == 0) {
            return records[i];
        }
    }
    return NULL;
}

// Names a new record and appends it.
void EffectDatabase::add(EffectRecord* rec, const char* name) {
    Name8_ToBaseName(rec->name, name);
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

// Deletes the records no effect was made from (used clear), filling each gap from the end.
void EffectDatabase::purgeUnused() {
    u32 i = 0;

    while (TRUE) {
        if (i >= count) {
            break;
        }
        if (records[i]->used != 0) {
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
        switch (rec->type) {
            case EFFECT_TYPE1:
                releaseType1((EffectType1Record*)rec);
                break;
            case EFFECT_TYPE2:
                releaseType2((EffectType2Record*)rec);
                break;
            case EFFECT_PARTICLE:
                releaseParticle((ParticleEffectRecord*)rec);
                break;
            case EFFECT_TRAIL:
                releaseTrail((TrailEffectRecord*)rec);
                break;
            case EFFECT_TYPE4:
                releaseType4((EffectType4Record*)rec);
                break;
            case EFFECT_MODEL:
                releaseModel((ModelEffectRecord*)rec);
                break;
            case EFFECT_PALETTE_CYCLE:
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
        switch (rec->type) {
            case EFFECT_TYPE1:
                loadType1((EffectType1Record*)rec);
                break;
            case EFFECT_TYPE2:
                loadType2((EffectType2Record*)rec);
                break;
            case EFFECT_PARTICLE:
                loadParticle((ParticleEffectRecord*)rec);
                break;
            case EFFECT_TRAIL:
                loadTrail((TrailEffectRecord*)rec);
                break;
            case EFFECT_TYPE4:
                loadType4((EffectType4Record*)rec);
                break;
            case EFFECT_MODEL:
                loadModel((ModelEffectRecord*)rec);
                break;
            case EFFECT_PALETTE_CYCLE:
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
    TrackObj* handle;

    setTextures(rec, res->acquireTextures(rec->resource));
    setMaterials(rec, trackObjs()->acquireMaterials(rec->resource));
    handle = res->makeTrackObj(NULL, 0, 0, TRACKRES_PARTICLES, contextId());
    systemOf(handle)->init(platform(), device(), 20, 20);
    resources()->lists[2].add(handle);
    setHandle(rec, handle);
}

void EffectDatabase::releaseParticle(ParticleEffectRecord* rec) {
    TrackObj* handle = rec->handle;
    TrackObjManager* res = gTrackObjManager;

    rec->handle = 0;
    res->releaseTextures(rec->resource, rec->textures);
    res->releaseMaterials(rec->resource, rec->materials);
    res->deleteTrackObj(handle, NULL, 0, 0);
}

void EffectDatabase::loadTrail(TrailEffectRecord* rec) {
    TrackObjManager* res = trackObjs();
    u32 i;

    setTextures(rec, res->acquireTextures(rec->resource));
    setMaterials(rec, trackObjs()->acquireMaterials(rec->resource));
    rec->handles = new TrackObj*[rec->count];
    for (i = 0; i < rec->count; i++) {
        TrackObj* handle = res->makeTrackObj(NULL, 0, 0, TRACKRES_TRAIL, contextId());
        handle->trail->platform = platform();
        resources()->lists[5].add(handle);
        rec->handles[i] = handle;
    }
}

void EffectDatabase::releaseTrail(TrailEffectRecord* rec) {
    TrackObjManager* res = gTrackObjManager;
    u32 i;

    res->releaseTextures(rec->resource, rec->textures);
    res->releaseMaterials(rec->resource, rec->materials);
    for (i = 0; i < rec->count; i++) {
        res->deleteTrackObj(rec->handles[i], NULL, 0, 0);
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
    TrackObj* handle;

    handle = res->makeTrackObj(gObjectDescDb->find(rec->model), 0, 0,
                               TRACKRES_MODEL | TRACKRES_MATERIALS | TRACKRES_TEXTURES | TRACKRES_ENTITY, contextId());
    resources()->lists[1].addNamed(rec->name, handle);
    rec->handle = handle;
}

void EffectDatabase::releaseModel(ModelEffectRecord* rec) {
    TrackObj* handle = rec->handle;
    rec->handle = 0;
    gTrackObjManager->deleteTrackObj(handle, gObjectDescDb->find(rec->model), 0, 0);
}
