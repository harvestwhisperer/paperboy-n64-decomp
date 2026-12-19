#include "common.h"
#include "types/effect_type2.h"

EffectType2::EffectType2() {
}

EffectType2::~EffectType2() {
}

void EffectType2::setup(s32 type, GameObject* owner, EffectRecord* record) {
    Effect::setup(type, owner, record);
}

void EffectType2::release() {
    Effect::release();
}

s32 EffectType2::update(s32 dt) {
    return Effect::update(dt);
}

s32 EffectType2::draw() {
    Effect::draw();
    return 0;
}

void EffectType2::activate() {
    Effect::activate();
}

void EffectType2::deactivate() {
    Effect::deactivate();
}

void EffectType2::takeResource(Unk_800CAA20* handle) {
    Effect::takeResource(handle);
}

void EffectType2::releaseResource() {
    Effect::releaseResource();
}
