#include "common.h"
#include "types/homing_motion.h"
#include "types/scripted_object.h"

INCLUDE_ASM("src/seg2/homing_motion", update__12HomingMotionl);

HomingMotion::~HomingMotion() {
}

HomingMotion::HomingMotion() {
    kind = 0x34;
    obj = NULL;
}

// Sets off along the object's direction at the speed of key 0x32; clears the probe.
void HomingMotion::begin() {
    Vec3f vel;
    Vec3f dir;
    Vec3f up;

    obj->getOrientation(&dir, &up);
    vel = dir;
    speed = obj->getVar(0x32);
    obj->setMotion(&vel, speed);
    probe.reset();
}

void HomingMotion::setParam(MotionState_Arg arg) {
    unkC = arg.p;
}

void HomingMotion::setSpeed(f32 speed) {
    this->speed = speed;
}
