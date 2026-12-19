#include "common.h"
#include "ultra_gu.h"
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

s32 gFallingEffectFrame = 0;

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

static inline void vec3_diff(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_clear(Vec3f* v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

// Flies: gravity, a ray from the old to the new position (a hit puts the object there and
// reflects the velocity off the surface at a quarter), a turn about its direction by half the
// distance flown (0.3 of that for flags bit 9), then the effect.
void FallingMotion::update(s32 dt) {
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
    f32 rate;
    f32 angle;
    s32 landed = FALSE;
    s32 e;

    accel.x = 0.0f;
    accel.y = 0.0f;
    accel.z = gravity;
    t = dt * 0.001f;
    rate = 1.0f / t;
    obj->getOrientation(&dir, &up);
    pos = obj->pos;
    obj->getMotion(&vel, &speed);
    vec3_cross(&side, &dir, &up);
    vec3_scale(&accel, t);
    vec3_add(&vel, &accel);
    vec3_scaleTo(&step, &vel, t);
    vec3_sum(&next, &pos, &step);
    vec3_clear(&normal);
    vec3_clear(&hit);
    if (gWorldCollision->rayCast(&pos, &next, &info, &hit, &normal, 0)) {
        if (normal.z > 0.75f) {
            landed = TRUE;
        }
        if (vec3_dot(&normal, &vel) < 0.0f) {
            next = hit;
            vec3_normalize(&normal, &n);
            vec3_scaleTo(&reflect, &n, vec3_dot(&vel, &n));
            vec3_sub(&vel, &reflect);
            vec3_sub(&vel, &reflect);
            vec3_scale(&vel, 0.25f);
        }
    }
    vec3_diff(&step, &next, &pos);
    speed = rate * vec3_length(&step);
    angle = speed * t * 0.5f;
    if (obj->keepsSoundVolume()) {
        angle *= 0.3f;
    }
    vec3_rotate_axis_angle(&up, &up, &dir, angle);
    speed = vec3_length(&vel);
    obj->setMotion(&vel, speed);
    obj->turnTo(&dir, &up);
    obj->moveTo(&next, 1);
    e = effect;
    if (e != -0x7F) {
        if (e >= 0) {
            ((ParticleEffect*)gPlayer->findScriptEffect(e))->emit((s32)obj, NULL, -1);
        } else {
            if (gFallingEffectFrame++ & 1) {
                ((ParticleEffect*)obj->findScriptEffect(-effect))->emit((s32)obj, NULL, -1);
            }
        }
    }
    if (landed) {
        obj->handleEvent(OBB_EV_LandSoft);
    }
}

// Reads gravity (key 0x34, else -16; a third of it with the flag) and the effect (key 0x42).
void FallingMotion::begin() {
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

FallingMotion::FallingMotion() {
    kind = 0x39;
    obj = NULL;
}

FallingMotion::~FallingMotion() {
}
