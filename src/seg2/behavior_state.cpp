#include "common.h"
#include "types/behavior_state.h"

void BehaviorState::set(s32 a, s32 b) {
    motionState = a;
    animState = b;
}

void BehaviorState::release() {
}

BehaviorState::BehaviorState() {
    unk4 = 0;
    animState = 0x27;
}

BehaviorState::~BehaviorState() {
}
