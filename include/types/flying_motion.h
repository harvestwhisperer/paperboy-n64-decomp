#ifndef FLYING_MOTION_H
#define FLYING_MOTION_H

#include "common.h"
#include "types/motion_state.h"

// flying_motion's behaviour (kind 0x38): does nothing.
class FlyingMotion : public MotionState {
  public:
    ~FlyingMotion();
    FlyingMotion();
    virtual void update(s32 dt);
};

#endif
