#include "common.h"
#include "types/effect_type4_record.h"


EffectType4Record::~EffectType4Record() {
}

EffectType4Record::EffectType4Record() {
    unk40 = 0;
    unk20[0] = '\0';
    unk28.clear();
    unk34.clear();
    unk1C = 0x40000;
}
