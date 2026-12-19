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
    return active;
}

s32 Effect::hasResource() {
    return obj != 0;
}

s32 Effect::isRunning() {
    return active != 0 && obj != 0;
}

s8 Effect::getPriority() {
    return priority;
}

Effect::Effect() {
    next = NULL;
    record = NULL;
    type = 0;
    priority = 0;
    active = 0;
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
    if (obj != 0 && active == 0) {
        releaseResource();
    } else if (active != 0 && obj == 0) {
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
    active = 1;
}

void Effect::deactivate() {
    active = 0;
}

void Effect::takeResource(TrackObj* handle) {
    obj = handle;
    if (active == 0) {
        releaseResource();
    }
}

void Effect::releaseResource() {
    gEffectMaster->onResourceReleased(this);
    obj = 0;
}
