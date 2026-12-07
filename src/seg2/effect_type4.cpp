#include "common.h"
#include "types/effect_type4.h"

void EffectType4::releaseResource() {
    Effect::releaseResource();
}

void EffectType4::takeResource(Unk_800CAA20* handle) {
    Effect::takeResource(handle);
}

void EffectType4::deactivate() {
    Effect::deactivate();
}

void EffectType4::activate() {
    Effect::activate();
}

s32 EffectType4::draw() {
    Effect::draw();
    return 0;
}

s32 EffectType4::update(s32 dt) {
    return Effect::update(dt);
}

void EffectType4::release() {
    Effect::release();
}

void EffectType4::setup(s32 type, GameObject* owner, EffectRecord* record) {
    Effect::setup(type, owner, record);
}

INCLUDE_RODATA("src/seg2/effect_type4", _vt.11EffectType4);


EffectType4::~EffectType4() {
}


EffectType4::EffectType4() {
}
