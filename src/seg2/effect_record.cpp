#include "common.h"
#include "types/effect_record.h"

EffectRecord::EffectRecord() {
    mode = 0x27;
    used = 0;
    handle = 0;
    materials = 0;
    textures = 0;
    type = 0;
    name[0] = 0;
}

EffectRecord::~EffectRecord() {
}
