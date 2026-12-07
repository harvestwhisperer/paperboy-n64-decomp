#ifndef ANIMATION_MOTION_H
#define ANIMATION_MOTION_H

#include "common.h"
#include "types/motion_state.h"
#include "types/world_collision.h"

// animation_motion's behaviour (kind 0x28), with a ground probe.
class AnimationMotion : public MotionState {
  public:
    /* 0x0C */ GroundProbe probe;
    /* 0x78 */ u8 pad78[0x8C - 0x78];

    virtual void begin();
    virtual void update(s32 dt);
    ~AnimationMotion();
    AnimationMotion();
};
SIZE_ASSERT(AnimationMotion, 0x8C);

#endif
