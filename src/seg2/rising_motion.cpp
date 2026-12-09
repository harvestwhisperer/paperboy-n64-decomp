#include "common.h"
#pragma implementation "rising_motion.h"
#include "types/rising_motion.h"
#include "types/scripted_object.h"
#include "ids/tokens/obb.h"

RisingMotion::~RisingMotion() {
}

RisingMotion::RisingMotion() {
    kind = 0x3B;
    obj = NULL;
}

// The inline tail, emitted after the vtable (and its literal after it) in reverse order.
inline void RisingMotion::begin() {
    speed = obj->getVar(OBB_VAR_SPEED);
}

// Raises the target (the object itself if it has none) by `speed` per second.
inline void RisingMotion::update(s32 dt) {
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
