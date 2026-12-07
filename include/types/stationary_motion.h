#ifndef STATIONARY_MOTION_H
#define STATIONARY_MOTION_H

#include "common.h"
#include "types/motion_state.h"

// stationary_motion's behaviour (kind 0x2A): stops its object; on start it also stands it upright (when
// its flags have bit 16), keeping its heading.
class StationaryMotion : public MotionState {
  public:
    virtual void begin();
    ~StationaryMotion();
    StationaryMotion();
    virtual void update(s32 dt);
};

#endif
