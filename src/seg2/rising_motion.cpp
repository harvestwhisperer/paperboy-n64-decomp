#include "common.h"
#include "types/rising_motion.h"
#include "types/scripted_object.h"
#include "ids/tokens/obb.h"

void RisingMotion::begin() {
    speed = obj->getVar(OBB_VAR_SPEED);
}

// Raises the target (the object itself if it has none) by `speed` per second.
void RisingMotion::update(s32 dt) {
    f32 t = dt * 0.001f;
    ScriptedObject* e = obj->target;
    Vec3f pos;

    if (e == NULL) {
        e = obj;
    }
    pos = e->pos;
    pos.z += t * speed;
    e->moveTo(&pos, 1);
}

RisingMotion::RisingMotion() {
    kind = OBB_MS_Rising;
    obj = NULL;
}

RisingMotion::~RisingMotion() {
}
