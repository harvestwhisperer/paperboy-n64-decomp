#include "common.h"
#include "types/effect.h"
#include "src/seg2/effect_master.h"

void Effect::enable() {
}

void Effect::disable() {
}

EffectRecord* Effect::getRecord() {
    return record;
}

void Effect::setNext(Effect* next) {
    this->next = next;
}

Effect* Effect::getNext() {
    return next;
}

s32 Effect::isActive() {
    return unk1C;
}

s32 Effect::hasResource() {
    return obj != 0;
}

s32 Effect::isRunning() {
    return unk1C != 0 && obj != 0;
}

s8 Effect::getPriority() {
    return priority;
}

Effect::Effect() {
    next = NULL;
    record = NULL;
    type = 0;
    priority = 0;
    unk1C = 0;
}

Effect::~Effect() {
}

void Effect::setup(s32 type, GameObject* owner, EffectRecord* record) {
    this->type = type;
    this->owner = owner;
    this->record = record;
    Visual::init();
}

void Effect::release() {
    Visual::release();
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

s32 Effect::draw() {
    if (next != NULL) {
        next->draw();
    }
    return 0;
}

void Effect::activate() {
    unk1C = 1;
}

void Effect::deactivate() {
    unk1C = 0;
}

void Effect::takeResource(Unk_800CAA20* handle) {
    obj = (TrackObj*)handle;
    if (unk1C == 0) {
        releaseResource();
    }
}

void Effect::releaseResource() {
    gEffectMaster->onResourceReleased(this);
    obj = 0;
}
