#ifndef BEHAVIOR_STATE_H
#define BEHAVIOR_STATE_H

#include "common.h"

// behavior_state: a 12-byte element of the `.OBB` holders' unk8 array: two words the `.OBB` loader
// sets (set), the second 0x27 (none) when built.
class BehaviorState {
  public:
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;

    BehaviorState();
    ~BehaviorState();

    void release();
    void set(s32 a, s32 b);
};
SIZE_ASSERT(BehaviorState, 0xC);

#endif
