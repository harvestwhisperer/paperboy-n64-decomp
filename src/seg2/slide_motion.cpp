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

static inline void vec3_cross(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void vec3_scaleTo(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_add(Vec3f* v, Vec3f* d) {
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static inline void vec3_sub(Vec3f* v, Vec3f* d) {
    v->x -= d->x;
    v->y -= d->y;
    v->z -= d->z;
}

static inline void vec3_sum(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

SlideMotion::SlideMotion() {
    kind = OBB_MS_Slide;
    obj = NULL;
}

SlideMotion::~SlideMotion() {
}

// Clears the probe; the effect is key 0x42, if the object has it.
void SlideMotion::begin() {
    probe.reset();
    if (obj->hasVar(OBB_VAR_SPITEFFECT)) {
        effect = obj->getVar(OBB_VAR_SPITEFFECT);
    } else {
        effect = -1;
    }
}

// Falls and bounces: gravity, then on the ground the velocity loses its part into the ground
// (and the direction its part along the normal, for objects with flags bit 9) and 5%.
void SlideMotion::update(s32 dt) {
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
    vec3_cross(&side, &dir, &up);
    vec3_scale(&gravity, t);
    vec3_add(&vel, &gravity);
    vec3_scaleTo(&step, &vel, t);
    vec3_sum(&next, &pos, &step);
    probe.pos = next;
    gWorldCollision->followGround(&probe);
    landed = FALSE;
    if (probe.ground.z > next.z || obj->followsGround()) {
        next.z = probe.ground.z;
        normal = probe.normal;
        if (obj->isPlayerObject()) {
            up = probe.normal;
            vec3_normalize(&up, &n);
            vec3_scaleTo(&along, &n, vec3_dot(&dir, &n));
            vec3_sub(&dir, &along);
        }
        if (vec3_dot(&normal, &vel) < 0.0f) {
            vec3_normalize(&normal, &n);
            vec3_scaleTo(&lost, &n, vec3_dot(&vel, &n));
            vec3_sub(&vel, &lost);
        }
        vec3_scale(&vel, 0.95f);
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
        ((ParticleEffect*)gPlayer->findScriptEffect(effect))->emit(obj, NULL, -1);
    }
}
