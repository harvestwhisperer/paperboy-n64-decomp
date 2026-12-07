#include "common.h"
#include "types/effect_type2_record.h"


EffectType2Record::~EffectType2Record() {
}

EffectType2Record::EffectType2Record() {
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk34 = 0;
    unk2C[0] = '\0';
    unk38.clear();
    unk1C = 0x20000;
}


EffectType1Record::~EffectType1Record() {
}

EffectType1Record::EffectType1Record() {
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30[0] = '\0';
    unk38.clear();
    unk1C = 0x10000;
}
