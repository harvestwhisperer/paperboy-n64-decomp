#include "common.h"
#include "types/behavior_state.h"

BehaviorState::~BehaviorState() {
}

BehaviorState::BehaviorState() {
    unk4 = 0;
    unk8 = 0x27;
}

void BehaviorState::release() {
}

void BehaviorState::set(s32 a, s32 b) {
    unk0 = a;
    unk8 = b;
}
