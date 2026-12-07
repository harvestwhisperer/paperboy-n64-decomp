#include "common.h"
#include "types/unk_800B9900.h"

Unk_800B9900::~Unk_800B9900() {
}

Unk_800B9900::Unk_800B9900() {
}

void Unk_800B9900::release() {
    ScriptedObject::release();
}

void Unk_800B9900::advance(s32 steps) {
    ScriptedObject::advance(steps);
}

void Unk_800B9900::reset() {
    ScriptedObject::reset();
}
