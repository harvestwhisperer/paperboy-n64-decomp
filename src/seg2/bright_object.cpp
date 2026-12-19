#include "common.h"
#include "types/bright_object.h"

void BrightObject::reset() {
    ScriptedObject::reset();
}

void BrightObject::advance(s32 steps) {
    ScriptedObject::advance(steps);
}

void BrightObject::release() {
    ScriptedObject::release();
}

BrightObject::BrightObject() {
}

BrightObject::~BrightObject() {
}
