#ifndef RISING_MOTION_H
#define RISING_MOTION_H

#pragma interface

#include "common.h"
#include "types/motion_state.h"

// rising_motion's behaviour (kind 0x3B): moves its object's target (or the object itself) up at
// `speed` (key 0x32).
class RisingMotion : public MotionState {
  public:
    /* 0xC */ f32 speed;

    ~RisingMotion();
    RisingMotion();
    virtual void update(s32 dt);
    virtual void begin();
};
SIZE_ASSERT(RisingMotion, 0x10);

#endif
