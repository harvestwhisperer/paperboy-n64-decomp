#include "common.h"
#include "types/driving_motion.h"
#include "types/scripted_object.h"
#include "types/world_collision.h"
#include "types/game.h"
#include "src/seg2/world_collision.h"
#include "src/seg2/player.h"
#include "src/seg2/driving_motion.h"

INCLUDE_ASM("src/seg2/driving_motion", begin__13DrivingMotion);

INCLUDE_ASM("src/seg2/driving_motion", reset__13DrivingMotion);

INCLUDE_ASM("src/seg2/driving_motion", update__13DrivingMotionl);

// Sets the kind and object; the start (and 0x7C) is where the object is.
void DrivingMotion::init(s32 kind, ScriptedObject* obj) {
    MotionState::init(kind, obj);
    unk6C = 0;
    start = this->obj->pos;
    unk7C = this->obj->pos;
    unk94 = 0;
}

INCLUDE_ASM("src/seg2/driving_motion", Driving_PickGround);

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
