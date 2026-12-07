#include "common.h"
#include "types/wander_motion.h"
#include "types/scripted_object.h"
#include "types/region.h"

#ifdef NON_MATCHING
// Takes the orientation, speed (key 0x32), height (key 0x28), rate (key 0x33) and the centre:
// the object's sphere `unk10C` (0 for -1) and its radius, else its home position, radius 20.
void WanderMotion::begin() {  // differs: unverified draft
    Vec3f dir;
    Region* sphere;
    s32 index;

    obj->getOrientation(&dir, &up);
    speed = obj->getVar(0x32);
    unk1C = 0;
    if (!obj->hasVar(0x28)) {
        height = 0.0f;
    } else {
        height = obj->getVar(0x28);
    }
    if (obj->hasVar(0x33)) {
        rate = obj->getVar(0x33) * 0.19634955f;
    } else {
        rate = 6.2831855f;
    }
    if (obj->getRegionCount()) {
        index = obj->unk10C;
        if (index == -1) {
            index = 0;
        }
        obj->getRegion(index)->getWorldPos(&center);
        radius = obj->getRegion(index)->radius;
    } else {
        center = obj->offset;
        radius = 20.0f;
    }
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    unk2C = 0;
    probe.reset();
}
#else
INCLUDE_ASM("src/seg2/wander_motion", begin__12WanderMotion);
#endif

INCLUDE_RODATA("src/seg2/wander_motion", sWanderMotionUp);

INCLUDE_ASM("src/seg2/wander_motion", update__12WanderMotionl);

// The vtable stays asm while its key function (vfunc3) is.
#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg2/wander_motion", _vt.12WanderMotion);
#endif

WanderMotion::~WanderMotion() {
}

WanderMotion::WanderMotion() {
    kind = 0x30;
    obj = NULL;
}
