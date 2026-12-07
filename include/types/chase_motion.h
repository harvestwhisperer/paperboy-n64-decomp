#ifndef CHASE_MOTION_H
#define CHASE_MOTION_H

#pragma interface

#include "common.h"
#include "types/motion_state.h"
#include "types/world_collision.h"

// chase_motion's behaviour (kind 0x32): steers its object toward its target (away from it for kind
// 0x31), around the nearest other object in the way (not for kind 0x33), and keeps it on the
// ground found by its probe, `height` (key 0x28) above it.
class ChaseMotion : public MotionState {
  public:
    /* 0x0C */ void* unkC;
    /* 0x10 */ GroundProbe probe;
    /* 0x7C */ f32 height;

    virtual void setParam(MotionState_Arg arg);
    virtual void begin();
    virtual void update(s32 dt);
    ~ChaseMotion();
    ChaseMotion();
};
SIZE_ASSERT(ChaseMotion, 0x80);

// chase_motion's ChaseMotion of kind 0x33 (no virtuals of its own: it stores its base's vtable).
class ChaseDumbMotion : public ChaseMotion {
  public:
    ~ChaseDumbMotion();
    ChaseDumbMotion();
};

#endif
