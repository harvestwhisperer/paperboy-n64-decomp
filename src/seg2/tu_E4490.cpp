#include "common.h"
#include "types/model_effect_record.h"


ModelEffectRecord::~ModelEffectRecord() {
}

ModelEffectRecord::ModelEffectRecord() {
    unk28 = 0;
    unk2C = 0;
    unk20[0] = '\0';
    unk30.clear();
    unk1C = 0x50000;
}
