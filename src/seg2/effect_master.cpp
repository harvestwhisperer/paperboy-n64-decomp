#include "common.h"
#include "types/effect_master.h"
#include "types/effect_resources.h"
#include "types/effect_database.h"
#include "types/effect_type4.h"
#include "types/model_effect.h"
#include "types/palette_cycle_effect.h"
#include "types/particle_effect.h"
#include "types/effect_type2.h"
#include "types/effect_type1.h"
#include "types/trail_effect.h"
#include "src/seg2/effect_master.h"
#include "src/seg2/effect_database.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/edb_reader.h"

// The effect master (made in game_session).
EffectMaster* gEffectMaster = NULL;

static inline EffectRecord* useRecord(const char* name) {
    EffectRecord* r = gEffectDatabase->findByName(name);
    r->used = 1;
    return r;
}

Effect* EffectMaster::create(const char* name, GameObject* owner) {
    EffectRecord* record;
    s32 type;
    Effect* effect = NULL;

    record = useRecord(name);
    type = record->type;
    switch (type & EFFECT_CLASS) {
        case EFFECT_TYPE1:
            effect = new EffectType1;
            break;
        case EFFECT_TYPE2:
            effect = new EffectType2;
            break;
        case EFFECT_PARTICLE:
            effect = new ParticleEffect;
            break;
        case EFFECT_TYPE4:
            effect = new EffectType4;
            break;
        case EFFECT_MODEL:
            effect = new ModelEffect;
            break;
        case EFFECT_PALETTE_CYCLE:
            effect = new PaletteCycleEffect;
            break;
        case EFFECT_TRAIL:
            effect = new TrailEffect;
            break;
    }
    effect->setup(type, owner, record);
    return effect;
}

EffectMaster::EffectMaster() {
    lists = NULL;
    records = NULL;
    gEffectMaster = this;
}

EffectMaster::~EffectMaster() {
    gEffectMaster = NULL;
}

// Makes the record database and the resource lists and reads Master.EDB (directory "OBF").
void EffectMaster::init() {
    records = new EffectDatabase;
    records->init();
    lists = new EffectResources;
    lists->initKinds();
    DirectoryStack* dirs = gDirectoryStack;
    dirs->push("OBF");
    Edb_Read("Master.EDB");
    dirs->pop();
}

// Loads what the used records need (directory "FX").
void EffectMaster::loadResources() {
    DirectoryStack* dirs = gDirectoryStack;
    dirs->push("FX");
    lists->beginLoad();
    records->loadUsed();
    dirs->pop();
}

void EffectMaster::shutdown() {
    lists->clear();
    delete lists;
    lists = NULL;
    records->releaseAll();
    delete records;
    records = NULL;
}

void EffectMaster::update(void* arg) {
    lists->update(arg);
}

Effect* EffectMaster::newEffectType1() {
    return new EffectType1;
}

Effect* EffectMaster::newEffectType2() {
    return new EffectType2;
}

Effect* EffectMaster::newPaletteCycleEffect() {
    return new PaletteCycleEffect;
}

Effect* EffectMaster::newParticleEffect() {
    return new ParticleEffect;
}

Effect* EffectMaster::newEffectType4() {
    return new EffectType4;
}

Effect* EffectMaster::newModelEffect() {
    return new ModelEffect;
}

Effect* EffectMaster::newTrailEffect() {
    return new TrailEffect;
}

void EffectMaster::destroy(Effect* effect) {
    effect->release();
    delete effect;
}

void EffectMaster::requestResource(Effect* effect) {
}

void EffectMaster::onResourceReleased(Effect* effect) {
}

// The linker filled the rest of the word after the last literal ("FX") with junk.
RODATA_JUNK("0x00");
