#ifndef EFFECT_TYPE4_RECORD_H
#define EFFECT_TYPE4_RECORD_H

#include "common.h"
#include "types/effect_record.h"
#include "types/vector.h"

// The Master.EDB records (effect_type4_record..trail_effect_record) derive from EffectRecord: `used` is set when an
// effect is made from the record; `handle`, `materials` and `textures` are what its type loads
// (EffectDatabase).

// effect_type4_record: a record of type 0x40000 (effect EffectType4).
struct EffectType4Record : EffectRecord {
    /* 0x20 */ char resource[8];
    /* 0x28 */ Vec3f unk28;
    /* 0x34 */ Vec3f unk34;
    /* 0x40 */ s32 unk40;

    EffectType4Record();
    ~EffectType4Record();
};
SIZE_ASSERT(EffectType4Record, 0x44);

#endif
