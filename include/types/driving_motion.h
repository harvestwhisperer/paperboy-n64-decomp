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
    /* 0x0C */ f32 unkC;   // key 0x33 / 8, else 2
    /* 0x10 */ f32 unk10;  // key 0x32 (speed), else 14
    /* 0x14 */ f32 unk14;  // key 0x3D, else 1/16
    /* 0x18 */ f32 unk18;  // key 0x3E, else 20
    /* 0x1C */ f32 lean;   // the bike's lean into turns (radians), eased toward the stick
    /* 0x20 */ f32 unk20;  // key 0x40, else unk10
    /* 0x24 */ f32 unk24;  // key 0x3F, else 2 * unk10
    /* 0x28 */ f32 unk28;  // the ground's steering factor
    /* 0x2C */ f32 unk2C;  // the ground's speed factor
    /* 0x30 */ f32 unk30;  // the ground's grip
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 timer;
    /* 0x44 */ f32 unk44;  // 0.5 + the game settings' byte 0x1E / 100
    /* 0x48 */ GroundProbe* probes[6];
    /* 0x60 */ GroundProbe* probes2[3];
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ Vec3f start;
    /* 0x7C */ Vec3f unk7C;
    /* 0x88 */ Vec3f unk88;
    /* 0x94 */ s32 unk94;
    /* 0x98 */ char surfaceName[8];  // the rear wheel's ground (its effect, Player::playEffect)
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
