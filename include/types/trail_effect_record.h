#ifndef TRAIL_EFFECT_RECORD_H
#define TRAIL_EFFECT_RECORD_H

#include "common.h"
#include "types/effect_type4_record.h"

struct Unk_800CAA20;

struct TrailEffectRecord_Item {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s32 unk4;
};

// trail_effect_record: a record of type 0x70000 (effect TrailEffect): `unk20` names a resource of which
// `count` handles load into list 5 of gEffectResources (EffectDatabase::loadTrail).
struct TrailEffectRecord : EffectRecord {
    /* 0x20 */ char unk20[8];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ TrailEffectRecord_Item unk38[6];
    /* 0x68 */ f32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ EffectRecordVec3 unk70;
    /* 0x7C */ u32 count;
    /* 0x80 */ Unk_800CAA20** handles;

    TrailEffectRecord();
    ~TrailEffectRecord();
};
SIZE_ASSERT(TrailEffectRecord, 0x84);

#endif
