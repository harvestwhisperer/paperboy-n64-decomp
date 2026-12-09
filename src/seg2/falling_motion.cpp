#include "common.h"
#include "ultra_gu.h"
#pragma implementation "falling_motion.h"
#include "types/falling_motion.h"
#include "types/scripted_object.h"
#include "types/particle_effect.h"
#include "types/world_collision.h"
#include "types/game.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/world_collision.h"
#include "src/seg2/player.h"
#include "src/seg2/falling_motion.h"
#include "src/main/math.h"
#include "ids/tokens/obb.h"

#ifdef NON_MATCHING
// Flies: gravity, a ray from the old to the new position (a hit puts the object there and
// reflects the velocity off the surface at a quarter), a turn about its direction by half the
// distance flown (0.3 of that for flags bit 9), then the effect.
void FallingMotion::update(s32 dt) {  // differs: unverified draft
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    Vec3f reflect;
    Vec3f normal;
    Vec3f side;
    Vec3f next;
    Vec3f step;
    Vec3f accel;
    GolTriangle info;
    Vec3f hit;
    Vec3f n;
    f32 speed;
    f32 t;
    f32 d;
    f32 angle;
    s32 landed = FALSE;
    s32 e;

    accel.x = 0.0f;
    accel.y = 0.0f;
    accel.z = gravity;
    t = dt * 0.001f;
    obj->getOrientation(&dir, &up);
    pos = obj->pos;
    obj->getMotion(&vel, &speed);
    accel.x *= t;
    accel.y *= t;
    accel.z *= t;
    vel.x += accel.x;
    vel.y += accel.y;
    vel.z += accel.z;
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    step.x = vel.x * t;
    step.y = vel.y * t;
    step.z = vel.z * t;
    next.x = pos.x + step.x;
    next.y = pos.y + step.y;
    normal.z = 0.0f;
    normal.y = 0.0f;
    normal.x = 0.0f;
    next.z = pos.z + step.z;
    hit.z = 0.0f;
    hit.y = 0.0f;
    hit.x = 0.0f;
    if (gWorldCollision->rayCast(&pos, &next, &info, &hit, &normal, 0)) {
        if (normal.z > 0.75f) {
            landed = TRUE;
        }
        if (normal.x * vel.x + normal.y * vel.y + normal.z * vel.z < 0.0f) {
            next = hit;
            vec3_normalize(&normal, &n);
            d = vel.x * n.x + vel.y * n.y + vel.z * n.z;
            reflect.x = n.x * d;
            reflect.y = n.y * d;
            reflect.z = n.z * d;
            vel.x = vel.x - reflect.x - reflect.x;
            vel.y = vel.y - reflect.y - reflect.y;
            vel.z = vel.z - reflect.z - reflect.z;
            vel.x *= 0.25f;
            vel.y *= 0.25f;
            vel.z *= 0.25f;
        }
    }
    step.x = next.x - pos.x;
    step.y = next.y - pos.y;
    step.z = next.z - pos.z;
    speed = (1.0f / t) * sqrtf(step.x * step.x + step.y * step.y + step.z * step.z);
    angle = speed * t * 0.5f;
    if ((obj->flags >> 9) & 1) {
        angle *= 0.3f;
    }
    vec3_rotate_axis_angle(&up, &up, &dir, angle);
    speed = sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
    obj->setMotion(&vel, speed);
    obj->turnTo(&dir, &up);
    obj->moveTo(&next, 1);
    e = effect;
    if (e != -0x7F) {
        if (e >= 0) {
            // The player as the ScriptedObject it derives from (worker R3's class).
            ((ParticleEffect*)gPlayer->findScriptEffect(e))->emit((s32)obj, NULL, -1);
        } else {
            gFallingEffectFrame++;
            if (gFallingEffectFrame & 1) {
                ((ParticleEffect*)obj->findScriptEffect(-effect))->emit((s32)obj, NULL, -1);
            }
        }
    }
    if (landed) {
        obj->handleEvent(OBB_EV_LandSoft);
    }
}
#else
INCLUDE_ASM("src/seg2/falling_motion", update__13FallingMotionl);
#endif

FallingMotion::~FallingMotion() {
}

FallingMotion::FallingMotion() {
    kind = 0x39;
    obj = NULL;
}

// The inline tail, emitted after the vtable (its literals after it).
// Reads gravity (key 0x34, else -16; a third of it with the flag) and the effect (key 0x42).
inline void FallingMotion::begin() {
    if (obj->hasVar(OBB_VAR_GRAVITY)) {
        gravity = obj->getVar(OBB_VAR_GRAVITY);
    } else {
        gravity = -16.0f;
    }
    if (gCheatCodes->moon) {
        gravity /= 3.0f;
    }
    if (obj->hasVar(OBB_VAR_SPITEFFECT)) {
        effect = obj->getVar(OBB_VAR_SPITEFFECT);
    } else {
        effect = -0x7F;
    }
    probe.reset();
}
