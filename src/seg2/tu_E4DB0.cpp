#include "common.h"
#include "types/effect_resources.h"
#include "src/seg2/tu_E4DB0.h"

EffectResources* gEffectResources = NULL;

void EffectResources::update(void* arg) {
    u32 i;

    for (i = 0; i < 6; i++) {
        lists[i].update(arg);
    }
}

void EffectResources::beginLoad() {
}

void EffectResources::clear() {
    u32 i;

    for (i = 0; i < 6; i++) {
        lists[i].clear();
    }
}

void EffectResources::initKinds() {
    u32 i;

    for (i = 0; i < 6; i++) {
        lists[i].setKind(i);
    }
}


EffectResources::~EffectResources() {
    gEffectResources = NULL;
}

EffectResources::EffectResources() {
    gEffectResources = this;
}
