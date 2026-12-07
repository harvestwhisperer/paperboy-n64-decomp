#include "common.h"
#include "types/unk_800B9720.h"
#include "types/world_object.h"
#include "types/effect.h"

// Draws the object and its effects list when it is shown (flag 1).
s32 Unk_800B9720::render() {
    if (!(flags & 1)) {
        return 0;
    }
    s32 drawn = obj->draw();
    if (effects != NULL) {
        effects->draw();
    }
    return drawn;
}

INCLUDE_RODATA("src/seg2/tu_CA5E0", _vt.12Unk_800B9720);

Unk_800B9720::~Unk_800B9720() {
}

Unk_800B9720::Unk_800B9720() {
}

void Unk_800B9720::release() {
    ScriptedObject::release();
}

void Unk_800B9720::advance(s32 steps) {
    ScriptedObject::advance(steps);
}

void Unk_800B9720::reset() {
    flags |= 0x400;
    ScriptedObject::reset();
}
