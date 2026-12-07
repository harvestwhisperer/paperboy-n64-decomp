#ifndef SLIDE_MOTION_H
#define SLIDE_MOTION_H

#include "common.h"
#include "types/motion_state.h"
#include "types/world_collision.h"

// slide_motion's behaviour (kind 0x35): its object falls (gravity 16) and bounces on the ground its probe
// finds, losing the velocity into the ground and 5% a frame; landing on ground flatter than
// about 63 degrees sends key 0x88 (and 0x87 when falling fast). Each update it also drives the
// player's effect `effect` (key 0x42) on it.
class SlideMotion : public MotionState {
  public:
    /* 0x0C */ GroundProbe probe;
    /* 0x78 */ s8 effect;

    virtual void begin(); // first: the key function
    virtual void update(s32 dt);
    ~SlideMotion();
    SlideMotion();
};
SIZE_ASSERT(SlideMotion, 0x7C);

#endif
