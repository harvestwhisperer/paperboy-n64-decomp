#ifndef EFFECT_TYPE2_RECORD_H
#define EFFECT_TYPE2_RECORD_H

#include "common.h"
#include "types/effect_type4_record.h"

// effect_type_records: a record of type 0x20000 (effect EffectType2); nothing to load.
struct EffectType2Record : EffectRecord {
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ char unk2C[8];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ EffectRecordVec3 unk38;

    EffectType2Record();
    ~EffectType2Record();
};
SIZE_ASSERT(EffectType2Record, 0x44);

// effect_type_records: a record of type 0x10000 (effect EffectType1); nothing to load.
struct EffectType1Record : EffectRecord {
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ char unk30[8];
    /* 0x38 */ EffectRecordVec3 unk38;

    EffectType1Record();
    ~EffectType1Record();
};
SIZE_ASSERT(EffectType1Record, 0x44);

#endif
