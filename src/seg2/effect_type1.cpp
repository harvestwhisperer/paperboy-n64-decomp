#include "common.h"
#include "types/effect_type1.h"

EffectType1::EffectType1() {
}

EffectType1::~EffectType1() {
}

void EffectType1::setup(s32 type, GameObject* owner, EffectRecord* record) {
    Effect::setup(type, owner, record);
}

void EffectType1::release() {
    Effect::release();
}

s32 EffectType1::update(s32 dt) {
    return Effect::update(dt);
}

s32 EffectType1::draw() {
    Effect::draw();
    return 0;
}

void EffectType1::activate() {
    Effect::activate();
}

void EffectType1::deactivate() {
    Effect::deactivate();
}

void EffectType1::takeResource(Unk_800CAA20* handle) {
    Effect::takeResource(handle);
}

void EffectType1::releaseResource() {
    Effect::releaseResource();
}
