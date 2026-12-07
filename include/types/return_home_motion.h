#ifndef RETURN_HOME_MOTION_H
#define RETURN_HOME_MOTION_H

#include "common.h"
#include "types/motion_state.h"

// return_home_motion's behaviour (kind 0x37): on start it puts its object back at its home position and
// orientation, at rest; it does nothing on update.
class ReturnHomeMotion : public MotionState {
  public:
    ~ReturnHomeMotion();
    ReturnHomeMotion();
    virtual void update(s32 dt);
    virtual void begin();
};

#endif
