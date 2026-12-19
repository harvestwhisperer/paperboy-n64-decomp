#ifndef WANDER_MOTION_H
#define WANDER_MOTION_H

#include "common.h"
#include "types/vector.h"
#include "types/motion_state.h"
#include "types/world_collision.h"

// wander_motion's behaviour (kind 0x30): circles its object about a centre (`center`: the object's
// first sphere, else its home position) at `speed` (key 0x32), `radius` out, turning at `rate`
// (key 0x33 in sixteenths of pi, else 2 pi), `height` (key 0x28) above the ground its probe
// finds.
class WanderMotion : public MotionState {
  public:
    /* 0x0C */ u8 padC[0x10 - 0xC];
    /* 0x10 */ f32 radius;
    /* 0x14 */ u8 pad14[0x1C - 0x14];
    /* 0x1C */ f32 turn;      // this update's turn (radians)
    /* 0x20 */ f32 rate;
    /* 0x24 */ f32 speed;
    /* 0x28 */ u16 wobble;    // a random walk of the turn, 16-bit angle units
    /* 0x2C */ s32 returning; // set while it turns back toward the centre
    /* 0x30 */ u8 pad30[0x70 - 0x30];
    /* 0x70 */ Vec3f up;
    /* 0x7C */ Vec3f side;
    /* 0x88 */ Vec3f center;
    /* 0x94 */ GroundProbe probe;
    /* 0x100 */ f32 height;

    virtual void begin();
    virtual void update(s32 dt);
    ~WanderMotion();
    WanderMotion();
};
SIZE_ASSERT(WanderMotion, 0x104);

#endif
