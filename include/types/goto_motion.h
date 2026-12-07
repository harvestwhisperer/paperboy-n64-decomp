#ifndef GOTO_MOTION_H
#define GOTO_MOTION_H

#include "common.h"
#include "types/motion_state.h"
#include "types/world_collision.h"

struct GolWorldEntity;

// goto_motion's behaviour (kind 0x36): moves its object straight away from `from` at `speed`,
// facing away from it; a ground probe follows the object.
class GotoMotion : public MotionState {
  public:
    /* 0x0C */ GolWorldEntity* from;
    /* 0x10 */ f32 speed;
    /* 0x14 */ GroundProbe probe;

    virtual void update(s32 dt);
    ~GotoMotion();
    GotoMotion();
    virtual void begin();
    virtual void setParam(MotionState_Arg from);
    void setSpeed(f32 speed);
};
SIZE_ASSERT(GotoMotion, 0x80);

#endif
