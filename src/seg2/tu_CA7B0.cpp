#include "common.h"
#include "types/unk_800B9AE0.h"

INCLUDE_RODATA("src/seg2/tu_CA7B0", _vt.12Unk_800B9AE0);

Unk_800B9AE0::~Unk_800B9AE0() {
}

Unk_800B9AE0::Unk_800B9AE0() {
}

void Unk_800B9AE0::release() {
    ScriptedObject::release();
}

void Unk_800B9AE0::advance(s32 steps) {
    ScriptedObject::advance(steps);
}

void Unk_800B9AE0::reset() {
    ScriptedObject::reset();
}
