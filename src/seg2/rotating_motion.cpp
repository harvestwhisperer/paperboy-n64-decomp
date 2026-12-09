#include "common.h"
#pragma implementation "rotating_motion.h"
#include "types/rotating_motion.h"
#include "types/scripted_object.h"
#include "src/main/math.h"
#include "ids/tokens/obb.h"

RotatingMotion::~RotatingMotion() {
}

// The inline tail, emitted after the vtable (and its literals after it) in reverse order.
inline void RotatingMotion::setRotSpeed(f32 rate) {
    this->rate = rate;
}

// Starts from the object's direction; the rate is key 0x33 (in sixteenths of pi) or 2 pi.
inline void RotatingMotion::begin() {
    Vec3f dir;
    Vec3f up;

    obj->getOrientation(&dir, &up);
    dir0 = dir;
    angle = 0.0f;
    if (obj->hasVar(OBB_VAR_ROTSPEED)) {
        rate = obj->getVar(OBB_VAR_ROTSPEED) * 0.19634955f;
    } else {
        rate = 6.2831855f;
    }
}

// Turns the start direction about the vertical by the angle so far.
inline void RotatingMotion::update(s32 dt) {
    Vec3f dir;
    Vec3f axis;

    angle += rate * dt * 0.001f;
    while (angle >= 6.2831855f) {
        angle -= 6.2831855f;
    }
    while (angle < 0.0f) {
        angle += 6.2831855f;
    }
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    vec3_rotate_axis_angle(&dir0, &dir, &axis, angle);
    obj->setMotion(&dir, 0.0f);
    obj->turnTo(&dir, &axis);
}

inline RotatingMotion::RotatingMotion() {
    kind = 0x2B;
    obj = NULL;
    rate = 1.0f;
}
