#ifndef FALLING_MOTION_H
#define FALLING_MOTION_H

#pragma interface

#include "common.h"
#include "types/motion_state.h"
#include "types/world_collision.h"

// falling_motion's behaviour (kind 0x39): its object flies under `gravity` (key 0x34, else -16; a
// third of it with gCheatCodes's flag 0x254) and bounces off what the effect system's ray finds
// between its old and new position, turning about its direction as it goes; hitting ground
// flatter than about 41 degrees sends key 0x88. `effect` (key 0x42) is a player effect (>= 0)
// or, every other frame, one of the object's own (negative).
class FallingMotion : public MotionState {
  public:
    /* 0x0C */ GroundProbe probe;
    /* 0x78 */ f32 gravity;
    /* 0x7C */ s8 effect; // -0x7F: none

    virtual void begin(); // first: the key function
    virtual void update(s32 dt);
    ~FallingMotion();
    FallingMotion();
};
SIZE_ASSERT(FallingMotion, 0x80);

#endif
