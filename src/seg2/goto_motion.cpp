#include "common.h"
#include "types/goto_motion.h"
#include "types/scripted_object.h"
#include "types/collision_manager.h"
#include "src/seg2/collision_manager.h"
#include "src/main/math.h"
#include "ids/tokens/obb.h"

static inline void vec3_sub(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_add(Vec3f* a, Vec3f* b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

// Moves the object away from `from` at `speed`, facing away from it.
void GotoMotion::update(s32 dt) {
    Vec3f pos = obj->pos;
    Vec3f fromPos;
    Vec3f dir;
    Vec3f up;
    Vec3f away;
    Vec3f step;
    f32 dist;

    obj->getOrientation(&dir, &up);
    from->getCenter(&fromPos);
    vec3_sub(&pos, &fromPos, &away);
    obj->setMotion(&away, speed);
    obj->turnTo(&away, &up);
    vec3_normalize(&away, &away);
    dist = speed * dt * 0.001f;
    step.x = away.x * dist;
    step.y = away.y * dist;
    step.z = away.z * dist;
    vec3_add(&pos, &step);
    probe.pos = pos;
    gCollisionManager->ground.followGround(&probe);
    obj->moveTo(&pos, 1);
}

void GotoMotion::setSpeed(f32 speed) {
    this->speed = speed;
}

void GotoMotion::setParam(MotionState_Arg from) {
    this->from = (GolWorldEntity*)from.p;
}

void GotoMotion::begin() {
    probe.reset();
}

GotoMotion::GotoMotion() {
    kind = OBB_MS_Goto;
    obj = NULL;
}

GotoMotion::~GotoMotion() {
}
