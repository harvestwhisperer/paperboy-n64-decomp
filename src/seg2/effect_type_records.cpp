#include "common.h"
#include "types/effect_type2_record.h"

EffectType1Record::EffectType1Record() {
    width = 0;
    height = 0;
    unk2C = 0;
    resource[0] = '\0';
    offset.clear();
    type = EFFECT_TYPE1;
}

EffectType1Record::~EffectType1Record() {
}

EffectType2Record::EffectType2Record() {
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk34 = 0;
    resource[0] = '\0';
    offset.clear();
    type = EFFECT_TYPE2;
}

EffectType2Record::~EffectType2Record() {
}
