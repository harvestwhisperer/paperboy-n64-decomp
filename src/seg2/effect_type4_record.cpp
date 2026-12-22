#include "common.h"
#include "types/effect_type4_record.h"

EffectType4Record::EffectType4Record() {
    unk40 = 0;
    resource[0] = '\0';
    unk28.clear();
    unk34.clear();
    type = EFFECT_TYPE4;
}

EffectType4Record::~EffectType4Record() {
}
