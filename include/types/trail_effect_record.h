#ifndef TRAIL_EFFECT_RECORD_H
#define TRAIL_EFFECT_RECORD_H

#include "common.h"
#include "types/effect_type4_record.h"

class TrackObj;

struct TrailEffectRecord_Item {
    /* 0x00 */ f32 y;
    /* 0x04 */ f32 z;
};

// trail_effect_record: a record of type 0x70000 (effect TrailEffect): `resource` names a resource of which
// `count` handles load into list 5 of gEffectResources (EffectDatabase::loadTrail).
struct TrailEffectRecord : EffectRecord {
    /* 0x20 */ char resource[8];
    /* 0x28 */ s32 sections;
    /* 0x2C */ s32 width;
    /* 0x30 */ s32 steps;
    /* 0x34 */ f32 scale;
    /* 0x38 */ TrailEffectRecord_Item offsets[6];
    /* 0x68 */ f32 curveLift;
    /* 0x6C */ f32 curveBulge;
    /* 0x70 */ Vec3f offset;
    /* 0x7C */ u32 count;
    /* 0x80 */ TrackObj** handles;

    TrailEffectRecord();
    ~TrailEffectRecord();
};
SIZE_ASSERT(TrailEffectRecord, 0x84);

#endif
