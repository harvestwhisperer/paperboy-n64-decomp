#ifndef ATTACHED_MOTION_H
#define ATTACHED_MOTION_H

#include "common.h"
#include "types/motion_state.h"

// attached_motion's behaviour (kind 0x29): its object copies its leader's (`obj->leader`) position,
// orientation, state byte 0xD4, 0x144 and animation speed each update.
class AttachedMotion : public MotionState {
  public:
    /* 0xC */ void* unkC; // set by vfunc2, unused here

    virtual void setParam(MotionState_Arg arg); // first: the key function
    virtual void begin();
    virtual void update(s32 dt);
    ~AttachedMotion();
    AttachedMotion();
};
SIZE_ASSERT(AttachedMotion, 0x10);

#endif
