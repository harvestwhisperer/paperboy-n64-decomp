#include "common.h"
#include "types/homing_motion.h"
#include "types/scripted_object.h"
#include "types/collision_manager.h"
#include "types/particle_effect.h"
#include "types/player.h"
#include "src/main/math.h"
#include "src/main/name_utils.h"
#include "src/seg2/collision_manager.h"
#include "src/seg2/player.h"
#include "ultra_gu.h"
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

// Steers toward the target (ScriptedObject::getTargetCenter): the velocity turns toward
// it, the harder the more it points away, climbing or dropping to its height; on the ground it
// follows the ground probe. Leaves a trail of the player's "FXturbo" particles.
void HomingMotion::update(s32 dt) {
    Vec3f pos;
    Vec3f target;
    Vec3f dir;
    Vec3f up;
    Vec3f side;
    Vec3f axis;
    Vec3f toward;
    Vec3f vel;
    Vec3f toTarget;
    Vec3f step;
    Vec3f velDir;
    char name[8];
    f32 t;
    f32 k;
    f32 gravity = -16.0f;
    f32 d;  // how far the velocity points at the target, 1 for straight

    pos = obj->pos;
    t = dt * 0.001f;
    obj->getOrientation(&dir, &up);
    obj->getMotion(&vel, &speed);
    obj->getTargetCenter(&target);
    vec3_diff(&toTarget, &target, &pos);
    vec3_scaleTo(&step, &vel, t);
    vec3_add(&pos, &step);
    vec3_cross(&axis, &toTarget, &vel);
    vec3_cross(&toward, &toTarget, &axis);
    vec3_normalize(&toward, &axis);
    vec3_normalize(&toTarget, &toward);
    vec3_normalize(&vel, &velDir);
    k = t * 96.0f;
    d = vec3_dot(&velDir, &toward);
    vec3_scaleTo(&axis, &axis, k * (1.0f - d));
    vec3_scaleTo(&toTarget, &toward, k);
    vec3_add(&vel, &axis);
    vec3_add(&vel, &toTarget);
    vec3_normalize(&vel, &dir);
    vec3_cross(&side, &dir, &up);
    vec3_normalize(&side, &side);
    probe.pos = pos;
    gCollisionManager->ground.followGround(&probe);
    if (probe.ground.z > pos.z) {
        pos = probe.ground;
        up = probe.normal;
    } else if (target.z < pos.z) {
        vel.z += t * gravity;
    } else {
        vel.z -= t * gravity;
    }
    speed = vec3_length(&vel);
    vec3_cross(&dir, &up, &side);
    obj->setMotion(&vel, speed);
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
    Name8_Copy(name, "FXturbo");
    ((ParticleEffect*)gPlayer->findEffect(name))->emit(obj, NULL, -1);
}

void HomingMotion::setSpeed(f32 speed) {
    this->speed = speed;
}

void HomingMotion::setParam(MotionState_Arg arg) {
    this->target = (ScriptedObject*)arg.p;
}

// Sets off along the object's direction at the speed of key 0x32; clears the probe.
void HomingMotion::begin() {
    Vec3f vel;
    Vec3f dir;
    Vec3f up;

    obj->getOrientation(&dir, &up);
    vel = dir;
    speed = obj->getVar(OBB_VAR_SPEED);
    obj->setMotion(&vel, speed);
    probe.reset();
}

HomingMotion::HomingMotion() {
    kind = OBB_MS_Homing;
    obj = NULL;
}

HomingMotion::~HomingMotion() {
}
