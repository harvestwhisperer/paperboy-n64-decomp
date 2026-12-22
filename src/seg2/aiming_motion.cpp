#include "common.h"
#include "types/aiming_motion.h"
#include "types/scripted_object.h"
#include "src/main/math.h"
#include "ids/tokens/obb.h"

static inline void vec3_sub(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec2_scale(f32* v, f32 s) {
    v[0] *= s;
    v[1] *= s;
}

// Scales the horizontal part of `dir` to 0.75 (the length left by a vertical part of 0.5).
static inline void flatten(Vec3f* dir) {
    f32 flat[2];

    flat[0] = dir->x;
    flat[1] = dir->y;
    vec2_normalize(flat, flat);
    vec2_scale(flat, 0.75f);
    dir->x = flat[0];
    dir->y = flat[1];
}

// Turns the object toward the target; a direction steeper than 30 degrees is clamped to it.
void AimingMotion::update(s32 dt) {
    Vec3f pos = obj->pos;
    Vec3f targetPos;
    Vec3f dir;
    Vec3f up;

    obj->getOrientation(&dir, &up);
    target->getCenter(&targetPos);
    vec3_sub(&targetPos, &pos, &dir);
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    vec3_normalize(&dir, &dir);
    if (dir.z > 0.5f) {
        dir.z = 0.5f;
        flatten(&dir);
    } else if (dir.z < -0.5f) {
        dir.z = -0.5f;
        flatten(&dir);
    }
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
}

void AimingMotion::setParam(MotionState_Arg target) {
    this->target = (GolWorldEntity*)target.p;
}

// Stops the object where it faces.
void AimingMotion::begin() {
    Vec3f dir;
    Vec3f up;

    obj->getOrientation(&dir, &up);
    obj->setMotion(&dir, 0.0f);
}

AimingMotion::AimingMotion() {
    kind = OBB_MS_Aiming;
    obj = NULL;
}

AimingMotion::~AimingMotion() {
}
