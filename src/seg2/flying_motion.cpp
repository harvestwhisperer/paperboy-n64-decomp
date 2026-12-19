#include "common.h"
#include "types/flying_motion.h"

void FlyingMotion::update(s32 dt) {
}

FlyingMotion::FlyingMotion() {
    kind = 0x38;
    obj = NULL;
}

FlyingMotion::~FlyingMotion() {
}
