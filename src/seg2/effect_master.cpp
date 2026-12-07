#pragma implementation "effect_master.h"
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
    r->unk4 = 1;
    return r;
}

Effect* EffectMaster::create(const char* name, GameObject* owner) {
    EffectRecord* record;
    s32 type;
    Effect* effect = NULL;

    record = useRecord(name);
    type = record->unk1C;
    switch (type & 0xFFFF0000) {
        case 0x10000:
            effect = new EffectType1;
            break;
        case 0x20000:
            effect = new EffectType2;
            break;
        case 0x30000:
            effect = new ParticleEffect;
            break;
        case 0x40000:
            effect = new EffectType4;
            break;
        case 0x50000:
            effect = new ModelEffect;
            break;
        case 0x60000:
            effect = new PaletteCycleEffect;
            break;
        case 0x70000:
            effect = new TrailEffect;
            break;
    }
    effect->setup(type, owner, record);
    return effect;
}

void EffectMaster::onResourceReleased(Effect* effect) {
}

void EffectMaster::requestResource(Effect* effect) {
}

void EffectMaster::destroy(Effect* effect) {
    effect->release();
    delete effect;
}

Effect* EffectMaster::newTrailEffect() {
    return new TrailEffect;
}

Effect* EffectMaster::newModelEffect() {
    return new ModelEffect;
}

Effect* EffectMaster::newEffectType4() {
    return new EffectType4;
}

Effect* EffectMaster::newParticleEffect() {
    return new ParticleEffect;
}

Effect* EffectMaster::newPaletteCycleEffect() {
    return new PaletteCycleEffect;
}

Effect* EffectMaster::newEffectType2() {
    return new EffectType2;
}

Effect* EffectMaster::newEffectType1() {
    return new EffectType1;
}

void EffectMaster::update(void* arg) {
    lists->update(arg);
}


void EffectMaster::shutdown() {
    lists->clear();
    delete lists;
    lists = NULL;
    records->releaseAll();
    delete records;
    records = NULL;
}

// The out-of-class inline members, emitted after the ordinary functions in reverse order
// (#pragma implementation); their literals follow the definition order.
inline EffectMaster::EffectMaster() {
    lists = NULL;
    records = NULL;
    gEffectMaster = this;
}

inline EffectMaster::~EffectMaster() {
    gEffectMaster = NULL;
}

// Makes the record database and the resource lists and reads Master.EDB (directory "OBF").
inline void EffectMaster::init() {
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
inline void EffectMaster::loadResources() {
    DirectoryStack* dirs = gDirectoryStack;
    dirs->push("FX");
    lists->beginLoad();
    records->loadUsed();
    dirs->pop();
}

// The linker filled the rest of the word after the last literal ("FX") with junk.
RODATA_JUNK("0x00");
