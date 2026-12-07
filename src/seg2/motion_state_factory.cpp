#include "common.h"
#include "types/motion_state_factory.h"
#include "types/aiming_motion.h"
#include "types/attached_motion.h"
#include "types/chase_motion.h"
#include "types/flee_motion.h"
#include "types/driving_motion.h"
#include "types/falling_motion.h"
#include "types/flying_motion.h"
#include "types/forward_motion.h"
#include "types/goto_motion.h"
#include "types/return_home_motion.h"
#include "types/rising_motion.h"
#include "types/rotating_motion.h"
#include "types/slide_motion.h"
#include "types/smashing_motion.h"
#include "types/stationary_motion.h"
#include "types/strict_path_motion.h"
#include "types/wander_motion.h"
#include "types/animation_motion.h"
#include "types/homing_motion.h"
#include "src/seg2/motion_state_factory.h"

MotionStateFactory* gMotionStateFactory = NULL;

// Makes the behaviour of `kind` for `obj` (NULL for an unknown kind).
MotionState* MotionStateFactory::create(s32 kind, ScriptedObject* obj) {
    MotionState* b;

    switch (kind) {
        case 0x2C:
            b = new AimingMotion;
            break;
        case 0x28:
            b = new AnimationMotion;
            break;
        case 0x29:
            b = new AttachedMotion;
            break;
        case 0x32:
            b = new ChaseMotion;
            break;
        case 0x33:
            b = new ChaseDumbMotion;
            break;
        case 0x34:
            b = new HomingMotion;
            break;
        case 0x3A:
            b = new DrivingMotion;
            break;
        case 0x39:
            b = new FallingMotion;
            break;
        case 0x31:
            b = new FleeMotion;
            break;
        case 0x38:
            b = new FlyingMotion;
            break;
        case 0x3C:
            b = new ForwardMotion;
            break;
        case 0x36:
            b = new GotoMotion;
            break;
        case 0x2E:
            b = new StrictPathMotion;
            break;
        case 0x37:
            b = new ReturnHomeMotion;
            break;
        case 0x3B:
            b = new RisingMotion;
            break;
        case 0x2B:
            b = new RotatingMotion;
            break;
        case 0x35:
            b = new SlideMotion;
            break;
        case 0x44:
            b = new SmashingMotion;
            break;
        case 0x2A:
            b = new StationaryMotion;
            break;
        case 0x30:
            b = new WanderMotion;
            break;
        case 0x27:
        default:
            return NULL;
    }
    b->init(kind, obj);
    return b;
}

void MotionStateFactory::shutdown() {
    gMotionStateFactory = NULL;
}

MotionStateFactory::~MotionStateFactory() {
    gMotionStateFactory = NULL;
}

MotionStateFactory::MotionStateFactory() {
    gMotionStateFactory = this;
}

// Deletes a behaviour.
void MotionStateFactory::destroy(MotionState* behaviour) {
    behaviour->stop();
    delete behaviour;
}

void MotionStateFactory::init() {
}
