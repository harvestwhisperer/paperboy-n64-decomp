#include "common.h"
#include "ultra_gu.h"
#pragma implementation "chase_motion.h"
#include "types/chase_motion.h"
#include "types/scripted_object.h"
#include "types/track_obj.h"
#include "types/world_object.h"
#include "types/gol_world_entity.h"
#include "types/collision_manager.h"
#include "src/seg2/collision_manager.h"
#include "src/main/math.h"
#include "ids/tokens/obb.h"

#ifdef NON_MATCHING
// Steers the object: toward its target (away for kind 0x31) at a turn rate from key 0x33,
// around the nearest object in the way (not for kind 0x33); on the ground it slides along the
// ground's normal at the speed of key 0x32, else it falls. Reaching the target sends key 0x3D.
void ChaseMotion::update(s32 dt) {  // differs: unverified draft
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
    f32 turnRate = 5.0f;
    f32 t;
    f32 radius;
    f32 reach;
    f32 targetRadius = 0.0f;
    f32 weight;
    f32 blend;
    f32 accel;
    ScriptedObject* target;
    GameObject* near;

    worldUp.x = 0.0f;
    worldUp.y = 0.0f;
    worldUp.z = 1.0f;
    t = dt * 0.001f;
    speed = 0.0f;
    if (obj->hasVar(OBB_VAR_ROTSPEED)) {
        turnRate = obj->getVar(OBB_VAR_ROTSPEED) * 0.25f;
    }
    pos = obj->pos;
    pos.z -= height;
    obj->getOrientation(&dir, &up);
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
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
    if (kind == 0x31) {
        want.x = pos.x - targetPos.x;
        want.y = pos.y - targetPos.y;
        want.z = pos.z - targetPos.z;
    } else {
        want.x = targetPos.x - pos.x;
        want.y = targetPos.y - pos.y;
        want.z = targetPos.z - pos.z;
    }
    flat = want;
    flat.z = 0.0f;
    if (sqrtf(flat.x * flat.x + flat.y * flat.y + flat.z) < radius + targetRadius) {
        reached = TRUE;
    }
    if (!reached) {
        weight = 1.0f;
        if (kind != 0x33) {
            f32 ahead = radius * 0.25f;

            other.x = dir.x * ahead;
            other.y = dir.y * ahead;
            other.z = dir.z * ahead;
            probePos.x = center.x + other.x;
            probePos.y = center.y + other.y;
            probePos.z = center.z + other.z;
            near = gCollisionManager->table.findTouching(&probePos, reach, obj);
            if (near != NULL && near != target) {
                f32 dist;
                f32 ratio;

                near->getObjectCenter(&other);
                diff.x = probePos.x - other.x;
                diff.y = probePos.y - other.y;
                diff.z = probePos.z - other.z;
                dist = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                want = side;
                ratio = dist / (reach + near->getBoundRadius());
                weight = 1.0f - ratio * ratio * ratio;
                if (want.x * diff.x + want.y * diff.y + want.z * diff.z < flat.z) {
                    want.x = -want.x;
                    want.y = -want.y;
                    want.z = -want.z;
                }
            }
        }
        vec3_normalize(&want, &want);
        blend = weight * (t * turnRate);
        probePos.x = want.x - dir.x;
        probePos.y = want.y - dir.y;
        probePos.z = want.z - dir.z;
        if (blend > 1.0f) {
            blend = 1.0f;
        }
        a.x = want.x * blend;
        a.y = want.y * blend;
        a.z = want.z * blend;
        b.x = dir.x * (1.0f - blend);
        b.y = dir.y * (1.0f - blend);
        b.z = dir.z * (1.0f - blend);
        dir.x = a.x + b.x;
        dir.y = a.y + b.y;
        dir.z = a.z + b.z;
        vec3_normalize(&dir, &dir);
        side.x = dir.y * up.z - dir.z * up.y;
        side.y = dir.z * up.x - dir.x * up.z;
        side.z = dir.x * up.y - dir.y * up.x;
        vec3_normalize(&side, &side);
    }
    probe.pos = pos;
    gCollisionManager->unk0.followGround(&probe);
    if (pos.z < probe.ground.z || obj->followsGround()) {
        f32 target_speed;
        f32 rate = 5.0f;

        pos = probe.ground;
        up = probe.normal;
        target_speed = obj->getVar(OBB_VAR_SPEED);
        if (obj->hasVar(OBB_VAR_ACCEL)) {
            rate = obj->getVar(OBB_VAR_ACCEL);
        }
        speed += (target_speed - speed) * rate * t * 0.125f;
        if (worldUp.x * up.x + worldUp.y * up.y + worldUp.z * up.z < 0.5) {
            probePos = side;
            if (up.x * probePos.x + up.y * probePos.y + up.z * probePos.z < 0.0f) {
                probePos.x = -probePos.x;
                probePos.y = -probePos.y;
                probePos.z = -probePos.z;
            }
            accel = t * 0.1f;
            other.x = dir.x * accel;
            other.y = dir.y * accel;
            other.z = dir.z * accel;
            diff.x = probePos.x * (1.0f - accel);
            diff.y = probePos.y * (1.0f - accel);
            diff.z = probePos.z * (1.0f - accel);
            dir.x = other.x + diff.x;
            dir.y = other.y + diff.y;
            dir.z = other.z + diff.z;
            other.x = up.x * 0.4f;
            other.y = up.y * 0.4f;
            other.z = up.z * 0.4f;
            diff.x = worldUp.x * 0.6f;
            diff.y = worldUp.y * 0.6f;
            diff.z = worldUp.z * 0.6f;
            up.x = other.x + diff.x;
            up.y = other.y + diff.y;
            up.z = other.z + diff.z;
            vel = up;
            vel.x *= 24.0f;
            vel.y *= 24.0f;
            vel.z *= 24.0f;
        } else {
            dir.x = up.y * side.z - up.z * side.y;
            dir.y = up.z * side.x - up.x * side.z;
            dir.z = up.x * side.y - up.y * side.x;
            vel = dir;
        }
        vel.x *= speed;
        vel.y *= speed;
        vel.z *= speed;
    } else {
        vel.z += -16.0f * t;
        speed = sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
        dir.x = up.y * side.z - up.z * side.y;
        dir.y = up.z * side.x - up.x * side.z;
        dir.z = up.x * side.y - up.y * side.x;
    }
    step.x = vel.x * t;
    step.y = vel.y * t;
    step.z = vel.z * t;
    pos.x += step.x;
    pos.y += step.y;
    pos.z += step.z;
    obj->setMotion(&vel, speed);
    if (obj->staysUpright()) {
        up.y = 0.0f;
        up.x = 0.0f;
        up.z = 1.0f;
    }
    obj->turnTo(&dir, &up);
    pos.z += height;
    obj->moveTo(&pos, 1);
    if (reached) {
        obj->handleEvent(OBB_EV_PathComplete);
    }
}
#else
INCLUDE_ASM("src/seg2/chase_motion", update__11ChaseMotionl);
#endif

// The inline tail, emitted after the vtable in reverse order.
inline void ChaseMotion::setParam(MotionState_Arg arg) {
    unkC = arg.p;
}

// Clears the probe; the height above the ground is key 0x28, if the object has it.
inline void ChaseMotion::begin() {
    probe.reset();
    if (obj->hasVar(OBB_VAR_ALTITUDE)) {
        height = obj->getVar(OBB_VAR_ALTITUDE);
    } else {
        height = 0.0f;
    }
}

inline ChaseMotion::ChaseMotion() {
    kind = 0x32;
    obj = NULL;
}

inline ChaseMotion::~ChaseMotion() {
}

inline ChaseDumbMotion::ChaseDumbMotion() {
    kind = 0x33;
    obj = NULL;
}

inline ChaseDumbMotion::~ChaseDumbMotion() {
}
