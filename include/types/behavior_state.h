#ifndef BEHAVIOR_STATE_H
#define BEHAVIOR_STATE_H

#include "common.h"

// behavior_state: a 12-byte element of an ObjectBehavior's states: two words the `.OBB` loader
// sets (set), the second 0x27 (none) when built.
class BehaviorState {
  public:
    /* 0x0 */ s32 motionState;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 animState;

    BehaviorState();
    ~BehaviorState();

    void release();
    void set(s32 a, s32 b);
};
SIZE_ASSERT(BehaviorState, 0xC);

#endif
