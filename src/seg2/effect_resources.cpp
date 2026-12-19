#include "common.h"
#include "types/effect_resources.h"
#include "src/seg2/effect_resources.h"

EffectResources* gEffectResources = NULL;

EffectResources::EffectResources() {
    gEffectResources = this;
}

EffectResources::~EffectResources() {
    gEffectResources = NULL;
}

void EffectResources::initKinds() {
    u32 i;

    for (i = 0; i < 6; i++) {
        lists[i].setKind(i);
    }
}

void EffectResources::clear() {
    u32 i;

    for (i = 0; i < 6; i++) {
        lists[i].clear();
    }
}

void EffectResources::beginLoad() {
}

void EffectResources::update(void* arg) {
    u32 i;

    for (i = 0; i < 6; i++) {
        lists[i].update(arg);
    }
}
