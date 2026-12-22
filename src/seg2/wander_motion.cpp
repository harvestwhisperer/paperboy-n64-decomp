#include "common.h"
#include "types/wander_motion.h"
#include "types/scripted_object.h"
#include "types/region.h"
#include "src/main/math.h"
#include "src/seg2/world_collision.h"
#include "ultra_gu.h"
#include "ids/tokens/obb.h"

static inline void vec3_negate(Vec3f* v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline void vec3_cross(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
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

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_scaleTo(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vec3_diff(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

// Puts v's part along `normal` into out, the unit normal into n.
static inline void vec3_project(Vec3f* out, Vec3f* v, Vec3f* normal, Vec3f* n) {
    vec3_normalize(normal, n);
    vec3_scaleTo(out, n, vec3_dot(v, n));
}

WanderMotion::WanderMotion() {
    kind = OBB_MS_Wander;
    obj = NULL;
}

WanderMotion::~WanderMotion() {
}

// The axis b turns about to face a; ua and ub get b's and a's directions.
static inline void vec3_turnAxis(Vec3f* out, Vec3f* a, Vec3f* b, Vec3f* ua, Vec3f* ub) {
    vec3_normalize(b, ua);
    vec3_normalize(a, ub);
    vec3_cross(out, a, b);
}

// Takes the orientation, speed (key 0x32), height (key 0x28), rate (key 0x33) and the centre:
// the object's sphere `unk10C` (0 for -1) and its radius, else its home position, radius 20.
void WanderMotion::begin() {
    Vec3f dir;
    s8 index;

    obj->getOrientation(&dir, &up);
    speed = obj->getVar(OBB_VAR_SPEED);
    turn = 0.0f;
    if (obj->hasVar(OBB_VAR_ALTITUDE)) {
        height = obj->getVar(OBB_VAR_ALTITUDE);
    } else {
        height = 0.0f;
    }
    if (obj->hasVar(OBB_VAR_ROTSPEED)) {
        rate = obj->getVar(OBB_VAR_ROTSPEED) * 0.19634955f;
    } else {
        rate = 6.2831855f;
    }
    if (obj->getRegionCount()) {
        s32 region = obj->variantRegion;
        index = region;
        if (region == -1) {
            index = 0;
        }
        obj->getRegion(index)->getWorldPos(&center);
        radius = obj->getRegion(index)->radius;
    } else {
        center = obj->offset;
        radius = 20.0f;
    }
    vec3_cross(&side, &dir, &up);
    returning = 0;
    probe.reset();
}

// Wanders: the heading turns by a random walk (at most `rate`), `height` above the
// ground the probe finds; on ground steeper than 45 degrees it backs off (up to five steps of
// three times its move) and turns round; it eases toward key 0x32's speed (key 0x3D the
// rate, else 5) on the ground and falls otherwise; once further than `radius` from the centre it
// turns back toward it until it faces it (within 22.5 degrees).
void WanderMotion::update(s32 dt) {
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    Vec3f right;
    Vec3f step;
    Vec3f gravity;
    Vec3f vertical;
    Vec3f toCenter;
    Vec3f cross;
    Vec3f a;
    Vec3f b;
    f32 s;
    f32 t;
    f32 angle;
    f32 dist;

    gravity.x = 0.0f;
    gravity.y = 0.0f;
    gravity.z = -16.0f;
    t = dt * 0.001f;
    obj->getOrientation(&dir, &up);
    pos = obj->pos;
    obj->getMotion(&vel, &s);
    vec3_cross(&right, &dir, &up);
    wobble += (rand() % 4000) - 2000;
    turn = wobble;
    if (turn > 32768.0f) {
        turn = 32768.0f - (turn - 32768.0f);
    }
    turn = turn - 16384.0f;
    turn = turn * rate * 0.000061035156f * t;
    if (returning == 0) {
        vec3_rotate_axis_angle(&dir, &dir, &up, turn);
        vec3_rotate_axis_angle(&vel, &vel, &up, turn);
    }
    vec3_scaleTo(&step, &vel, t);
    vec3_add(&pos, &step);
    pos.z -= height;
    probe.pos = pos;
    gWorldCollision->followGround(&probe);
    vertical = (Vec3f){ 0.0f, 0.0f, 1.0f };
    if (vec3_dot(&probe.normal, &vertical) > 0.707f) {
        up = probe.normal;
    }
    if (probe.ground.z > pos.z || obj->followsGround()) {
        f32 target;
        f32 ease;

        if (vec3_dot(&probe.normal, &vertical) < 0.707f) {
            s32 tries = 0;

            vec3_negate(&right);
            do {
                vec3_scaleTo(&toCenter, &step, -3.0f);
                vec3_add(&pos, &toCenter);
                probe.pos = pos;
                gWorldCollision->followGround(&probe);
            } while (vec3_dot(&probe.normal, &vertical) < 0.5f && ++tries < 5);
        } else {
            up = probe.normal;
        }
        pos = probe.ground;
        ease = 5.0f;
        vec3_cross(&dir, &up, &right);
        vec3_normalize(&dir, &dir);
        vel = dir;
        target = obj->getVar(OBB_VAR_SPEED);
        if (obj->hasVar(OBB_VAR_ACCEL)) {
            ease = obj->getVar(OBB_VAR_ACCEL);
        }
        s = s + (target - s) * ease * t * 0.125f;
        vec3_scale(&vel, s);
    } else {
        vel.z += t * -16.0f;
    }
    pos.z += height;
    vec3_diff(&toCenter, &center, &pos);
    dist = vec3_length(&toCenter);
    vec3_normalize(&dir, &a);
    vec3_normalize(&toCenter, &b);
    angle = gAcosTable[(s32)((vec3_dot(&a, &b) + 1.0f) * 511.5f) & (ACOS_TABLE_SIZE - 1)];
    if (returning == 0 && radius < dist) {
        returning = 1;
    }
    if (returning != 0) {
        if (angle < 0.0f) {
            angle = -angle;
        }
        if (angle > 0.3925f) {
            f32 r;

            vec3_turnAxis(&cross, &toCenter, &dir, &a, &b);
            turn = rate * t;
            r = turn;
            if (cross.z < 0.0f) {
                r = -r;
            }
            vec3_rotate_axis_angle(&dir, &dir, &up, r);
            vec3_rotate_axis_angle(&vel, &vel, &up, r);
        } else {
            returning = 0;
        }
    }
    vec3_project(&b, &dir, &up, &a);
    vec3_sub(&dir, &b);
    obj->setMotion(&vel, s);
    if (obj->staysUpright()) {
        up.x = up.y = 0.0f;
        up.z = 1.0f;
    }
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
}
