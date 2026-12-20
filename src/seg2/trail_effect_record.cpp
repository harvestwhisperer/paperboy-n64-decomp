#include "common.h"
#include "types/trail_effect_record.h"

TrailEffectRecord::TrailEffectRecord() {
    u32 i;

    sections = 3;
    width = 3;
    steps = 1;
    count = 16;
    handles = NULL;
    scale = 1.0f;
    for (i = 0; i < 6; i++) {
        offsets[i].y = 1.0f;
        offsets[i].z = 0;
    }
    type = EFFECT_TRAIL;
    curveBulge = 0;
    resource[0] = '\0';
    curveLift = 1.0f;
    offset.clear();
}

TrailEffectRecord::~TrailEffectRecord() {
}
