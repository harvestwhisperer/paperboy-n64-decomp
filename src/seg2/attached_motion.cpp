#include "common.h"
#include "types/attached_motion.h"
#include "types/scripted_object.h"
#include "types/track_obj.h"
#include "types/world_object.h"
#include "types/gol_animated_entity.h"

static inline GolAnimatedEntity* animOf(GameObject* o) {
    return o->obj->obj->animEntity;
}

#ifdef NON_MATCHING
// Puts the object where its leader is, facing the same way, in the same state.
void AttachedMotion::update(s32 dt) {  // differs: the last copy's two pointer chains load in the other order
    ScriptedObject* leader = (ScriptedObject*)obj->parent;
    Vec3f pos = leader->pos;
    Vec3f dir;
    Vec3f up;

    obj->parent->getOrientation(&dir, &up);
    if ((s8)obj->state != (s8)leader->state) {
        obj->enterBehavior((s8)leader->state);
    }
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
    obj->animSpeed = ((ScriptedObject*)obj->parent)->animSpeed;
    animOf(obj)->speed = animOf(leader)->speed;
}
#else
INCLUDE_ASM("src/seg2/attached_motion", update__14AttachedMotionl);
#endif

AttachedMotion::~AttachedMotion() {
}

AttachedMotion::AttachedMotion() {
    kind = 0x29;
    obj = NULL;
}

// Stops the object where it faces.
void AttachedMotion::begin() {
    Vec3f dir;
    Vec3f up;

    obj->getOrientation(&dir, &up);
    obj->setMotion(&dir, 0.0f);
}

void AttachedMotion::setParam(MotionState_Arg arg) {
    unkC = arg.p;
}
