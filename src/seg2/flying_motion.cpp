#include "common.h"
#include "types/flying_motion.h"

FlyingMotion::~FlyingMotion() {
}

FlyingMotion::FlyingMotion() {
    kind = 0x38;
    obj = NULL;
}

void FlyingMotion::update(s32 dt) {
}
