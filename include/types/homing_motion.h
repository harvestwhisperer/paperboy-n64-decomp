#ifndef HOMING_MOTION_H
#define HOMING_MOTION_H

#include "common.h"
#include "types/motion_state.h"
#include "types/world_collision.h"

// homing_motion's behaviour (kind 0x34): sets off along its object's direction at `speed` (key
// 0x32) and moves it with a ground probe at 0x14 (the update is still asm).
class HomingMotion : public MotionState {
  public:
    /* 0x0C */ void* unkC;   // vfunc2's argument
    /* 0x10 */ f32 speed;    // key 0x32, or setSpeed's
    /* 0x14 */ GroundProbe probe;

    virtual void setParam(MotionState_Arg arg); // first: the key function
    virtual void begin();
    virtual void update(s32 dt);
    ~HomingMotion();
    HomingMotion();
    void setSpeed(f32 speed);
};
SIZE_ASSERT(HomingMotion, 0x80);

#endif
