#ifndef SMASHING_MOTION_H
#define SMASHING_MOTION_H

#include "common.h"
#include "types/motion_state.h"
#include "types/world_collision.h"

// smashing_motion's behaviour: two ground probes and an update that does nothing (its constructor
// leaves the base's kind, 0x27).
class SmashingMotion : public MotionState {
  public:
    /* 0x0C */ GroundProbe probe0;
    /* 0x78 */ GroundProbe probe1;

    ~SmashingMotion();
    SmashingMotion();
    virtual void update(s32 dt);
};
SIZE_ASSERT(SmashingMotion, 0xE4);

#endif
