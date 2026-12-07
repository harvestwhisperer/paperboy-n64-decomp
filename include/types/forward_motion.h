#ifndef FORWARD_MOTION_H
#define FORWARD_MOTION_H

#include "common.h"
#include "types/motion_state.h"
#include "types/world_collision.h"

// forward_motion's behaviour (kind 0x3C): its object rolls along the ground at the speed it was given
// on start (key 0x32), standing on the ground's normal unless that is steeper than 60 degrees
// (then it steps back, up to five times its last step) or its flags say not to; in the air it
// falls.
class ForwardMotion : public MotionState {
  public:
    /* 0x0C */ GroundProbe probe;

    virtual void begin(); // first: the key function
    virtual void update(s32 dt);
    ~ForwardMotion();
    ForwardMotion();
};
SIZE_ASSERT(ForwardMotion, 0x78);

#endif
