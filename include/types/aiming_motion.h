#ifndef AIMING_MOTION_H
#define AIMING_MOTION_H

#include "common.h"
#include "types/motion_state.h"

struct GolWorldEntity;

// aiming_motion's behaviour (kind 0x2C): turns its object toward `target` each update, keeping the
// direction within 30 degrees of level.
class AimingMotion : public MotionState {
  public:
    /* 0xC */ GolWorldEntity* target;

    virtual void update(s32 dt);
    ~AimingMotion();
    AimingMotion();
    virtual void begin();
    virtual void setParam(MotionState_Arg target); // sets `target`
};
SIZE_ASSERT(AimingMotion, 0x10);

#endif
