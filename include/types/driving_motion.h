#ifndef DRIVING_MOTION_H
#define DRIVING_MOTION_H

// The vtable stays INCLUDE_RODATA in driving_motion (see there).
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/motion_state.h"

class GroundProbe;

// driving_motion's behaviour (kind 0x3A), the one that drives the player (gPlayer): it uses six of
// the player's ground probes (0x260 + 0x6C * i), a timer (`timer`, 0x294 = 660 frames) and
// three positions (0x70 start, 0x7C, 0x88).
class DrivingMotion : public MotionState {
  public:
    /* 0x0C */ u8 padC[0x1C - 0xC];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 pad20[0x34 - 0x20];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 timer;
    /* 0x44 */ u8 pad44[0x48 - 0x44];
    /* 0x48 */ GroundProbe* probes[6];
    /* 0x60 */ GroundProbe* probes2[3];
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ Vec3f start;
    /* 0x7C */ Vec3f unk7C;
    /* 0x88 */ Vec3f unk88;
    /* 0x94 */ s32 unk94;
    /* 0x98 */ u8 pad98[0xA0 - 0x98];
    /* 0xA0 */ s32 unkA0;

    virtual void init(s32 kind, ScriptedObject* obj);
    virtual void begin();
    virtual void reset();
    virtual void update(s32 dt);
    ~DrivingMotion();
    DrivingMotion();
    s32 respawn();
    s32 hasPendingSafePos();
    void getPendingSafePos(Vec3f* out);
    void getSafePos(Vec3f* out);
};
SIZE_ASSERT(DrivingMotion, 0xA4);

#endif
