#include "common.h"
#include "types/forward_motion.h"
#include "types/scripted_object.h"
#include "types/track_obj.h"
#include "types/world_collision.h"
#include "src/seg2/world_collision.h"
#include "src/main/math.h"
#include "ids/tokens/obb.h"

#ifdef NON_MATCHING
// Rolls along the ground (see the class); in the air it falls.
void ForwardMotion::update(s32 dt) {  // differs: unverified draft
    static const Vec3f worldUp = { 0.0f, 0.0f, 1.0f };
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    Vec3f side;
    Vec3f step;
    Vec3f gravity;
    Vec3f vertical;
    Vec3f back;
    f32 speed;
    f32 t;
    s32 i;

    gravity.x = 0.0f;
    gravity.y = 0.0f;
    gravity.z = -16.0f;
    t = dt * 0.001f;
    obj->getOrientation(&dir, &up);
    pos = obj->pos;
    obj->getMotion(&vel, &speed);
    step.x = vel.x * t;
    step.y = vel.y * t;
    step.z = vel.z * t;
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    pos.x += step.x;
    pos.y += step.y;
    pos.z += step.z;
    probe.pos = pos;
    gWorldCollision->followGround(&probe);
    if (pos.z < probe.ground.z || obj->followsGround()) {
        if (!(obj->desc->flags & 0x2000)) {
            vertical = worldUp;
            i = 0;
            if (probe.normal.x * vertical.x + probe.normal.y * vertical.y + probe.normal.z * vertical.z < 0.5f) {
                side.x = -side.x;
                side.z = -side.z;
                side.y = -side.y;
                do {
                    back.x = step.x * -3.0f;
                    back.y = step.y * -3.0f;
                    back.z = step.z * -3.0f;
                    pos.x += back.x;
                    pos.y += back.y;
                    pos.z += back.z;
                    probe.pos = pos;
                    gWorldCollision->followGround(&probe);
                } while (probe.normal.x * vertical.x + probe.normal.y * vertical.y + probe.normal.z * vertical.z < 0.5f
                         && ++i < 5);
            } else {
                up = probe.normal;
            }
        }
        pos = probe.ground;
        dir.x = up.y * side.z - up.z * side.y;
        dir.y = up.z * side.x - up.x * side.z;
        dir.z = up.x * side.y - up.y * side.x;
        vel = dir;
        vel.x *= speed;
        vel.y *= speed;
        vel.z *= speed;
    } else {
        vel.z += t * gravity.z;
    }
    obj->setMotion(&vel, speed);
    if (obj->staysUpright()) {
        up.y = 0.0f;
        up.x = 0.0f;
        up.z = 1.0f;
    }
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
}
#else
INCLUDE_RODATA("src/seg2/forward_motion", sForwardMotionUp);

INCLUDE_ASM("src/seg2/forward_motion", update__13ForwardMotionl);
#endif

ForwardMotion::~ForwardMotion() {
}

ForwardMotion::ForwardMotion() {
    kind = 0x3C;
    obj = NULL;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

// Sets off along the object's direction at the speed of key 0x32; clears the probe.
void ForwardMotion::begin() {
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    f32 speed;

    obj->getOrientation(&dir, &up);
    vec3_normalize(&dir, &vel);
    speed = obj->getVar(OBB_VAR_SPEED);
    vec3_scale(&vel, speed);
    obj->setMotion(&vel, speed);
    probe.reset();
}
