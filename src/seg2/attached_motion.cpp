#include "common.h"
#include "types/attached_motion.h"
#include "types/scripted_object.h"
#include "types/track_obj.h"
#include "types/world_object.h"
#include "types/gol_animated_entity.h"
#include "ids/tokens/obb.h"

static inline GolAnimatedEntity* animOf(GameObject* o) {
    return o->obj->obj->animEntity;
}

// Puts the object where its leader is, facing the same way, in the same state.
void AttachedMotion::update(s32 dt) {
    ScriptedObject* leader = (ScriptedObject*)obj->parent;
    Vec3f pos = leader->pos;
    Vec3f dir;
    Vec3f up;
    f32 speed;

    obj->parent->getOrientation(&dir, &up);
    if ((s8)obj->state != (s8)leader->state) {
        obj->enterBehavior((s8)leader->state);
    }
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
    obj->animSpeed = ((ScriptedObject*)obj->parent)->animSpeed;
    speed = animOf(leader)->speed;
    animOf(obj)->speed = speed;
}

void AttachedMotion::setParam(MotionState_Arg arg) {
    target = (ScriptedObject*)arg.p;
}

// Stops the object where it faces.
void AttachedMotion::begin() {
    Vec3f dir;
    Vec3f up;

    obj->getOrientation(&dir, &up);
    obj->setMotion(&dir, 0.0f);
}

AttachedMotion::AttachedMotion() {
    kind = OBB_MS_Attached;
    obj = NULL;
}

AttachedMotion::~AttachedMotion() {
}
