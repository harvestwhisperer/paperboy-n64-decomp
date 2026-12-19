#ifndef MODEL_EFFECT_RECORD_H
#define MODEL_EFFECT_RECORD_H

#include "common.h"
#include "types/effect_type4_record.h"

// model_effect_record: a record of type 0x50000 (effect ModelEffect): `unk20` names a resource that
// loads into list 1 of gEffectResources (EffectDatabase::loadModel).
struct ModelEffectRecord : EffectRecord {
    /* 0x20 */ char unk20[8];
    /* 0x28 */ f32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ EffectRecordVec3 unk30;

    ModelEffectRecord();
    ~ModelEffectRecord();
};
SIZE_ASSERT(ModelEffectRecord, 0x3C);

#endif
