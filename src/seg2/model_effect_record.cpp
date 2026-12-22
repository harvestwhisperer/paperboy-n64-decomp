#include "common.h"
#include "types/model_effect_record.h"

ModelEffectRecord::ModelEffectRecord() {
    unk28 = 0;
    unk2C = 0;
    model[0] = '\0';
    offset.clear();
    type = EFFECT_MODEL;
}

ModelEffectRecord::~ModelEffectRecord() {
}
