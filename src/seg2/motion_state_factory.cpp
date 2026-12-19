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
#include "ids/tokens/obb.h"

MotionStateFactory* gMotionStateFactory = NULL;

// Makes the behaviour of `kind` (an MS_ keyword) for `obj` (NULL for an unknown kind).
MotionState* MotionStateFactory::create(s32 kind, ScriptedObject* obj) {
    MotionState* b;

    switch (kind) {
        case OBB_MS_Aiming:
            b = new AimingMotion;
            break;
        case OBB_MS_Animation:
            b = new AnimationMotion;
            break;
        case OBB_MS_Attached:
            b = new AttachedMotion;
            break;
        case OBB_MS_Chase:
            b = new ChaseMotion;
            break;
        case OBB_MS_ChaseDumb:
            b = new ChaseDumbMotion;
            break;
        case OBB_MS_Homing:
            b = new HomingMotion;
            break;
        case OBB_MS_Driving:
            b = new DrivingMotion;
            break;
        case OBB_MS_Falling:
            b = new FallingMotion;
            break;
        case OBB_MS_Flee:
            b = new FleeMotion;
            break;
        case OBB_MS_Flying:
            b = new FlyingMotion;
            break;
        case OBB_MS_Forward:
            b = new ForwardMotion;
            break;
        case OBB_MS_Goto:
            b = new GotoMotion;
            break;
        case OBB_MS_StrictPath:
            b = new StrictPathMotion;
            break;
        case OBB_MS_ReturnHome:
            b = new ReturnHomeMotion;
            break;
        case OBB_MS_Rising:
            b = new RisingMotion;
            break;
        case OBB_MS_Rotating:
            b = new RotatingMotion;
            break;
        case OBB_MS_Slide:
            b = new SlideMotion;
            break;
        case OBB_MS_Smashing:
            b = new SmashingMotion;
            break;
        case OBB_MS_Stationary:
            b = new StationaryMotion;
            break;
        case OBB_MS_Wander:
            b = new WanderMotion;
            break;
        case 0x27:
        default:
            return NULL;
    }
    b->init(kind, obj);
    return b;
}

void MotionStateFactory::init() {
}

// Deletes a behaviour.
void MotionStateFactory::destroy(MotionState* behaviour) {
    behaviour->stop();
    delete behaviour;
}

MotionStateFactory::MotionStateFactory() {
    gMotionStateFactory = this;
}

MotionStateFactory::~MotionStateFactory() {
    gMotionStateFactory = NULL;
}

void MotionStateFactory::shutdown() {
    gMotionStateFactory = NULL;
}
