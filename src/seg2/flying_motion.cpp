#include "common.h"
#include "types/flying_motion.h"
#include "ids/tokens/obb.h"

void FlyingMotion::update(s32 dt) {
}

FlyingMotion::FlyingMotion() {
    kind = OBB_MS_Flying;
    obj = NULL;
}

FlyingMotion::~FlyingMotion() {
}
