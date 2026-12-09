#include "common.h"
#include "types/driving_motion.h"
#include "types/scripted_object.h"
#include "types/world_collision.h"
#include "types/game.h"
#include "src/seg2/world_collision.h"
#include "src/seg2/player.h"
#include "src/seg2/driving_motion.h"
#include "types/player.h"
#include "types/game_settings.h"
#include "types/chase_camera.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/chase_camera.h"

// vfunc3: marks the player as driven and takes the tuning from the object's keys (0x33, 0x32,
// 0x3D, 0x3E, 0x40, 0x3F, with defaults); clears the probes' contact.
void DrivingMotion::begin() {
    ((Player*)obj)->unk1B8 = 1;
    if (obj->hasVar(0x33)) {
        unkC = obj->getVar(0x33) * 0.125f;
    } else {
        unkC = 2.0f;
    }
    if (obj->hasVar(0x32)) {
        unk10 = obj->getVar(0x32);
    } else {
        unk10 = 14.0f;
    }
    if (obj->hasVar(0x3D)) {
        unk14 = obj->getVar(0x3D);
    } else {
        unk14 = 0.0625f;
    }
    if (obj->hasVar(0x3E)) {
        unk18 = obj->getVar(0x3E);
    } else {
        unk18 = 20.0f;
    }
    if (obj->hasVar(0x40)) {
        unk20 = obj->getVar(0x40);
    } else {
        unk20 = unk10;
    }
    if (obj->hasVar(0x3F)) {
        unk24 = obj->getVar(0x3F);
    } else {
        unk24 = 2.0f * unk10;
    }
    unk2C = 1.0f;
    unk28 = 1.0f;
    unk30 = 1.0f;
    probes[0]->onGround = 0;
    probes[1]->onGround = 0;
    probes[2]->onGround = 0;
    probes[3]->onGround = 0;
    probes[4]->onGround = 0;
    probes[5]->onGround = 0;
    unk3C = 0;
    unk44 = gGameSettings->unk1E * 0.01f + 0.5f;
}

static inline s32 vec3_isZero(Vec3f* v) {
    s32 zero = FALSE;

    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        zero = TRUE;
    }
    return zero;
}

// vfunc6: puts the player back at the safe position (5 up), level, facing the way it faced
// (turned round if it was upside down), stopped and stunned for 5 s; the camera blends back.
#ifdef NON_MATCHING
void DrivingMotion::reset() {  // differs: a zero kept in a saved float across the calls (the ROM reuses the reloaded z and stores $zero)
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    Player* player = (Player*)obj;

    player->handleEvent(0x88);
    obj->getOrientation(&dir, &up);
    TrickCounter_startJump(&player->tricks);
    player->custom(0x10);
    unk6C = 0;
    unk3C = 0;
    timer = 0x294;
    unk94 = 0;
    pos = unk7C;
    dir.z = 0.0f;
    pos.z += 5.0f;
    if (up.z < dir.z) {
        dir.z = -dir.z;
        dir.x = -dir.x;
        dir.y = -dir.y;
    }
    up.x = 0.0f;
    up.y = 0.0f;
    vel.z = 0.0f;
    vel.y = 0.0f;
    vel.x = 0.0f;
    up.z = 1.0f;
    if (vec3_isZero(&dir)) {
        dir.x = 1.0f;
    }
    ((Player*)obj)->unk234 = NULL;
    obj->setMotion(&vel, 0.0f);
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
    ((Player*)obj)->unk230 = 0.0f;
    ((Player*)obj)->stun(5000);
    gChaseCamera->setBlendRate(3.0f);
}
#else
INCLUDE_ASM("src/seg2/driving_motion", reset__13DrivingMotion);
#endif

INCLUDE_ASM("src/seg2/driving_motion", update__13DrivingMotionl);

// Sets the kind and object; the start (and 0x7C) is where the object is.
void DrivingMotion::init(s32 kind, ScriptedObject* obj) {
    MotionState::init(kind, obj);
    unk6C = 0;
    start = this->obj->pos;
    unk7C = this->obj->pos;
    unk94 = 0;
}

// Finds the ground under `pos` in the world (probeB) and, when the player has a second ground
// (Player::unk234), in that too (probeA); `*onA` is set when the second is found and higher.
// The chosen ground goes to `out` and probeA's ground; the result is the world probe's (TRUE
// when the second ground is chosen).
#ifdef NON_MATCHING
s32 Driving_PickGround(Vec3f* pos, Vec3f* out, GroundProbe* probeA, GroundProbe* probeB, s32* onA) {  // differs: gPlayer and gWorldCollision loads swap registers; 4 instructions longer
    Vec3f a;
    Vec3f b;
    s32 found;
    s32 r;

    *onA = 0;
    a = *pos;
    b = *pos;
    probeB->pos = *pos;
    found = gWorldCollision->followGround(probeB);
    b = probeB->ground;
    if (gPlayer->unk234 != NULL) {
        CollideObject* world;
        s32 foundA;

        probeA->pos = *pos;
        world = gWorldCollision->world;
        gWorldCollision->setWorld(gPlayer->unk234);
        probeA->onGround = 0;
        foundA = gWorldCollision->followGround(probeA);
        gWorldCollision->setWorld(world);
        a = probeA->ground;
        if (foundA == 0) {
            *onA = 0;
        } else if (b.z < a.z) {
            *onA = 1;
        }
    }
    r = 1;
    if (*onA == 0) {
        *out = b;
        r = found;
    } else {
        *out = a;
    }
    probeA->ground = *out;
    return r;
}
#else
INCLUDE_ASM("src/seg2/driving_motion", Driving_PickGround);
#endif

// The vtable stays asm (the header's #pragma interface keeps the compiler from emitting it), so
// it precedes the constructor's literals as in the ROM.
INCLUDE_RODATA("src/seg2/driving_motion", _vt.13DrivingMotion);

DrivingMotion::~DrivingMotion() {
}

#ifdef NON_MATCHING
DrivingMotion::DrivingMotion() {  // differs: the player is loaded before the float literals
    Player* player;

    kind = 0x3A;
    timer = 0x294;
    obj = NULL;
    unk1C = 0;
    unkA0 = 1000;
    player = gPlayer;
    probes[0] = &player->unk260;
    probes[1] = &player->unk2CC;
    probes[2] = &player->unk338;
    probes2[0] = probes[3] = &player->unk3A4;
    unk34 = 12.0f;
    unk38 = 60.0f;
    probes2[1] = probes[4] = &player->unk410;
    probes2[2] = probes[5] = &player->unk47C;
}
#else
INCLUDE_ASM("src/seg2/driving_motion", __13DrivingMotion);
#endif

// Restarts the timer (and vfunc6) unless it ran out or the player is busy (isFast);
// TRUE if restarted.
s32 DrivingMotion::respawn() {
    if (timer < 0x294 && !((Player*)obj)->isFast()) {
        timer = 0x294;
        unk3C = 1;
        reset();
        return 1;
    }
    timer = 0;
    return 0;
}

s32 Driving_SnapToGround(Vec3f* pos, GolTriangle* tri) {
    Vec3f to;
    Vec3f from;
    Vec3f hit;

    from.x = pos->x;
    from.y = pos->y;
    from.z = pos->z + 10.0f;
    to.x = pos->x;
    to.y = pos->y;
    to.z = pos->z - 10.0f;
    if (gWorldCollision->rayCastLocal(&from, &to, tri, &hit)) {
        if (pos->z < hit.z) {
            pos->x = hit.x;
            pos->y = hit.y;
            pos->z = hit.z;
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 DrivingMotion::hasPendingSafePos() {
    return unk94;
}

void DrivingMotion::getPendingSafePos(Vec3f* out) {
    *out = unk88;
}

void DrivingMotion::getSafePos(Vec3f* out) {
    *out = unk7C;
}
