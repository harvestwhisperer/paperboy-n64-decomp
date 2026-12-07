#include "common.h"
#include "types/effect.h"
#include "src/seg2/effect_master.h"

void Effect::releaseResource() {
    gEffectMaster->onResourceReleased(this);
    obj = 0;
}

void Effect::takeResource(Unk_800CAA20* handle) {
    obj = (TrackObj*)handle;
    if (unk1C == 0) {
        releaseResource();
    }
}

void Effect::deactivate() {
    unk1C = 0;
}

void Effect::activate() {
    unk1C = 1;
}

s32 Effect::draw() {
    if (next != NULL) {
        next->draw();
    }
    return 0;
}

s32 Effect::update(s32 dt) {
    if (next != NULL) {
        next->update(dt);
    }
    if (obj != 0 && unk1C == 0) {
        releaseResource();
    } else if (unk1C != 0 && obj == 0) {
        gEffectMaster->requestResource(this);
    }
    return 0;
}

void Effect::release() {
    Visual::release();
}

void Effect::setup(s32 type, GameObject* owner, EffectRecord* record) {
    this->type = type;
    this->owner = owner;
    this->record = record;
    Visual::init();
}

INCLUDE_RODATA("src/seg2/effect", _vt.6Effect);


Effect::~Effect() {
}


Effect::Effect() {
    next = NULL;
    record = NULL;
    type = 0;
    priority = 0;
    unk1C = 0;
}

s8 Effect::getPriority() {
    return priority;
}

s32 Effect::isRunning() {
    return unk1C != 0 && obj != 0;
}

s32 Effect::hasResource() {
    return obj != 0;
}

s32 Effect::isActive() {
    return unk1C;
}

Effect* Effect::getNext() {
    return next;
}

void Effect::setNext(Effect* next) {
    this->next = next;
}

EffectRecord* Effect::getRecord() {
    return record;
}

void Effect::disable() {
}

void Effect::enable() {
}
