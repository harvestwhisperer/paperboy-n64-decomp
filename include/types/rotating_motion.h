#ifndef ROTATING_MOTION_H
#define ROTATING_MOTION_H

#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/motion_state.h"

// rotating_motion's behaviour (kind 0x2B): spins its object about the vertical axis at `rate` radians
// a second (key 0x33 in sixteenths of pi, else 2 pi) from the direction it had on start.
class RotatingMotion : public MotionState {
  public:
    /* 0x0C */ f32 rate;
    /* 0x10 */ f32 angle;
    /* 0x14 */ Vec3f dir0;

    ~RotatingMotion();
    RotatingMotion();
    virtual void update(s32 dt);
    virtual void begin();
    void setRotSpeed(f32 rate);
};
SIZE_ASSERT(RotatingMotion, 0x20);

#endif
