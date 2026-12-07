#ifndef EFFECT_TYPE4_RECORD_H
#define EFFECT_TYPE4_RECORD_H

#include "common.h"
#include "types/effect_record.h"

// A vector several Master.EDB record types hold (an offset in ParticleEffect), cleared last
// component first.
struct EffectRecordVec3 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;

    void clear() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
    }
};

// The Master.EDB records (effect_type4_record..trail_effect_record) derive from EffectRecord: unk4 is set when an
// effect is made from the record, unk8/unkC/unk10 hold what its type loads (EffectDatabase),
// the 8-character name is at 0x14 (EffectRecord::unk14) and the type word at 0x1C.

// effect_type4_record: a record of type 0x40000 (effect EffectType4).
struct EffectType4Record : EffectRecord {
    /* 0x20 */ char unk20[8];
    /* 0x28 */ EffectRecordVec3 unk28;
    /* 0x34 */ EffectRecordVec3 unk34;
    /* 0x40 */ s32 unk40;

    EffectType4Record();
    ~EffectType4Record();
};
SIZE_ASSERT(EffectType4Record, 0x44);

#endif
