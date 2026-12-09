#include "common.h"
#include "types/slide_motion.h"
#include "types/scripted_object.h"
#include "types/particle_effect.h"
#include "types/world_collision.h"
#include "types/game.h"
#include "src/seg2/world_collision.h"
#include "src/seg2/player.h"
#include "src/main/math.h"
#include "ids/tokens/obb.h"

#ifdef NON_MATCHING
// Falls and bounces: gravity, then on the ground the velocity loses its part into the ground
// (and the direction its part along the normal, for objects with flags bit 9) and 5%.
void SlideMotion::update(s32 dt) {  // differs: unverified draft
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    Vec3f lost;
    Vec3f normal;
    Vec3f side;
    Vec3f next;
    Vec3f step;
    Vec3f gravity;
    Vec3f n;
    Vec3f along;
    f32 speed;
    f32 t;
    f32 d;
    s32 landed;

    if (dt == 0) {
        dt = 30;
    }
    gravity.x = 0.0f;
    gravity.y = 0.0f;
    gravity.z = -16.0f;
    t = dt * 0.001f;
    obj->getOrientation(&dir, &up);
    pos = obj->pos;
    obj->getMotion(&vel, &speed);
    gravity.x *= t;
    gravity.y *= t;
    gravity.z *= t;
    vel.x += gravity.x;
    vel.y += gravity.y;
    vel.z += gravity.z;
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    step.x = vel.x * t;
    step.y = vel.y * t;
    step.z = vel.z * t;
    next.x = pos.x + step.x;
    next.y = pos.y + step.y;
    next.z = pos.z + step.z;
    probe.pos = next;
    gWorldCollision->followGround(&probe);
    landed = FALSE;
    if (next.z < probe.ground.z || obj->followsGround()) {
        next.z = probe.ground.z;
        normal = probe.normal;
        if ((obj->flags >> 9) & 1) {
            up = probe.normal;
            vec3_normalize(&up, &n);
            d = dir.x * n.x + dir.y * n.y + dir.z * n.z;
            along.x = n.x * d;
            along.y = n.y * d;
            along.z = n.z * d;
            dir.x -= along.x;
            dir.y -= along.y;
            dir.z -= along.z;
        }
        if (normal.x * vel.x + normal.y * vel.y + normal.z * vel.z < 0.0f) {
            vec3_normalize(&normal, &n);
            d = vel.x * n.x + vel.y * n.y + vel.z * n.z;
            lost.x = n.x * d;
            lost.y = n.y * d;
            lost.z = n.z * d;
            vel.x -= lost.x;
            vel.y -= lost.y;
            vel.z -= lost.z;
        }
        vel.x *= 0.95f;
        vel.y *= 0.95f;
        vel.z *= 0.95f;
        if (normal.z > 0.45f) {
            landed = TRUE;
        }
    }
    obj->setMotion(&vel, speed);
    obj->turnTo(&dir, &up);
    obj->moveTo(&next, 1);
    if (landed) {
        obj->handleEvent(OBB_EV_LandSoft);
        if (vel.z < -0.5f) {
            obj->handleEvent(OBB_EV_LandHard);
        }
    }
    if (effect != -1) {
        // The player as the ScriptedObject it derives from (worker R3's class).
        ((ParticleEffect*)gPlayer->findScriptEffect(effect))->emit((s32)obj, NULL, -1);
    }
}
#else
INCLUDE_ASM("src/seg2/slide_motion", update__11SlideMotionl);
#endif

// Clears the probe; the effect is key 0x42, if the object has it.
void SlideMotion::begin() {
    probe.reset();
    if (obj->hasVar(OBB_VAR_SPITEFFECT)) {
        effect = obj->getVar(OBB_VAR_SPITEFFECT);
    } else {
        effect = -1;
    }
}

SlideMotion::~SlideMotion() {
}

SlideMotion::SlideMotion() {
    kind = 0x35;
    obj = NULL;
}
