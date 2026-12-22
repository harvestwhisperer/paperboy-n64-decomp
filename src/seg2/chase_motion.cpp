#include "common.h"
#include "ultra_gu.h"
#include "types/chase_motion.h"
#include "types/scripted_object.h"
#include "types/track_obj.h"
#include "types/world_object.h"
#include "types/gol_world_entity.h"
#include "types/collision_manager.h"
#include "src/seg2/collision_manager.h"
#include "src/main/math.h"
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

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

// Steers the object: toward its target (away for kind 0x31) at a turn rate from key 0x33,
// around the nearest object in the way (not for kind 0x33); on the ground it slides along the
// ground's normal at the speed of key 0x32, else it falls. Reaching the target sends key 0x3D.
void ChaseMotion::update(s32 dt) {
    Vec3f pos;
    Vec3f targetPos;
    Vec3f dir;
    Vec3f up;
    Vec3f side;
    Vec3f center;
    Vec3f vel;
    Vec3f want;
    Vec3f step;
    Vec3f worldUp;
    Vec3f extents;
    Vec3f flat;
    Vec3f probePos;
    Vec3f other;
    Vec3f diff;
    Vec3f a;
    Vec3f b;
    f32 speed;
    s32 reached = FALSE;
    f32 gravity = -16.0f;
    f32 turnRate;
    f32 t;
    f32 radius;
    f32 reach = 0.0f;
    f32 targetRadius;
    f32 weight;  // how far it turns: first how near the object in the way is
    f32 accel;
    ScriptedObject* target;
    GameObject* near;

    worldUp.x = 0.0f;
    worldUp.y = 0.0f;
    worldUp.z = 1.0f;
    t = dt * 0.001f;
    speed = 0.0f;
    turnRate = 5.0f;
    targetRadius = 0.0f;
    if (obj->hasVar(OBB_VAR_ROTSPEED)) {
        turnRate = obj->getVar(OBB_VAR_ROTSPEED) * 0.25f;
    }
    pos = obj->pos;
    pos.z -= height;
    obj->getOrientation(&dir, &up);
    vec3_cross(&side, &dir, &up);
    obj->getMotion(&vel, &speed);
    obj->getObjectCenter(&center);
    radius = obj->getBoundRadius();
    obj->obj->obj->getExtents(&extents);
    if (extents.x > 0.0f) {
        reach = extents.x * 2.125f;
    } else {
        reach = radius * 1.5f;
    }
    obj->getTargetPos(&targetPos);
    target = obj->getTargetObject();
    if (target != NULL) {
        targetRadius = target->getRadius();
    }
    if (kind == OBB_MS_Flee) {
        vec3_diff(&want, &pos, &targetPos);
    } else {
        vec3_diff(&want, &targetPos, &pos);
    }
    flat = want;
    flat.z = 0.0f;
    if (vec3_length(&flat) < radius + targetRadius) {
        reached = TRUE;
    }
    if (!reached) {
        weight = 1.0f;
        if (kind != OBB_MS_ChaseDumb) {
            f32 ahead = radius * 0.25f;

            vec3_scaleTo(&other, &dir, ahead);
            vec3_sum(&probePos, &center, &other);
            near = gCollisionManager->table.findTouching(&probePos, reach, obj);
            if (near != NULL && near != target) {
                near->getObjectCenter(&other);
                vec3_diff(&diff, &probePos, &other);
                weight = vec3_length(&diff) / (reach + near->getBoundRadius());
                want = side;
                weight = 1.0f - weight * weight * weight;
                if (vec3_dot(&want, &diff) < 0.0f) {
                    vec3_negate(&want);
                }
            }
        }
        vec3_normalize(&want, &want);
        weight *= t * turnRate;
        vec3_diff(&probePos, &want, &dir);
        if (weight > 1.0f) {
            weight = 1.0f;
        }
        Vec3f* part = &a;
        vec3_scaleTo(&a, &want, weight);
        vec3_scaleTo(&b, &dir, 1.0f - weight);
        vec3_sum(&dir, part, &b);
        vec3_normalize(&dir, &dir);
        vec3_cross(&side, &dir, &up);
        vec3_normalize(&side, &side);
    }
    probe.pos = pos;
    gCollisionManager->ground.followGround(&probe);
    if (probe.ground.z > pos.z || obj->followsGround()) {
        f32 targetSpeed;
        f32 rate = 5.0f;

        pos = probe.ground;
        up = probe.normal;
        targetSpeed = obj->getVar(OBB_VAR_SPEED);
        if (obj->hasVar(OBB_VAR_ACCEL)) {
            rate = obj->getVar(OBB_VAR_ACCEL);
        }
        speed += (targetSpeed - speed) * rate * t * 0.125f;
        if (vec3_dot(&worldUp, &up) < 0.5) {
            probePos = side;
            if (vec3_dot(&up, &probePos) < 0.0f) {
                vec3_negate(&probePos);
            }
            accel = t * 0.1f;
            Vec3f* part = &other;
            vec3_scaleTo(&other, &dir, accel);
            vec3_scaleTo(&diff, &probePos, 1.0f - accel);
            vec3_sum(&dir, part, &diff);
            vec3_scaleTo(&other, &up, 0.4f);
            vec3_scaleTo(&diff, &worldUp, 0.6f);
            vec3_sum(&up, part, &diff);
            vel = up;
            vec3_scale(&vel, 24.0f);
        } else {
            vec3_cross(&dir, &up, &side);
            vel = dir;
        }
        vec3_scale(&vel, speed);
    } else {
        vel.z += gravity * t;
        speed = vec3_length(&vel);
        vec3_cross(&dir, &up, &side);
    }
    vec3_scaleTo(&step, &vel, t);
    vec3_add(&pos, &step);
    obj->setMotion(&vel, speed);
    if (obj->staysUpright()) {
        up.x = up.y = 0.0f;
        up.z = 1.0f;
    }
    obj->turnTo(&dir, &up);
    pos.z += height;
    obj->moveTo(&pos, 1);
    if (reached) {
        obj->handleEvent(OBB_EV_PathComplete);
    }
}

void ChaseMotion::setParam(MotionState_Arg arg) {
    this->target = (ScriptedObject*)arg.p;
}

// Clears the probe; the height above the ground is key 0x28, if the object has it.
void ChaseMotion::begin() {
    probe.reset();
    if (obj->hasVar(OBB_VAR_ALTITUDE)) {
        height = obj->getVar(OBB_VAR_ALTITUDE);
    } else {
        height = 0.0f;
    }
}

ChaseMotion::ChaseMotion() {
    kind = OBB_MS_Chase;
    obj = NULL;
}

ChaseMotion::~ChaseMotion() {
}

ChaseDumbMotion::ChaseDumbMotion() {
    kind = OBB_MS_ChaseDumb;
    obj = NULL;
}

ChaseDumbMotion::~ChaseDumbMotion() {
}
