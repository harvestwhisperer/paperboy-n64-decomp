#include "common.h"
#include "types/effect_type1.h"

void EffectType1::releaseResource() {
    Effect::releaseResource();
}

void EffectType1::takeResource(Unk_800CAA20* handle) {
    Effect::takeResource(handle);
}

void EffectType1::deactivate() {
    Effect::deactivate();
}

void EffectType1::activate() {
    Effect::activate();
}

s32 EffectType1::draw() {
    Effect::draw();
    return 0;
}

s32 EffectType1::update(s32 dt) {
    return Effect::update(dt);
}

void EffectType1::release() {
    Effect::release();
}

void EffectType1::setup(s32 type, GameObject* owner, EffectRecord* record) {
    Effect::setup(type, owner, record);
}

INCLUDE_RODATA("src/seg2/effect_type1", _vt.11EffectType1);


EffectType1::~EffectType1() {
}


EffectType1::EffectType1() {
}
