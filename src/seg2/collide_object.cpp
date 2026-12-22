#include "common.h"
#include "types/collide_object.h"
#include "types/track_obj.h"
#include "types/world_object_factory.h"
#include "types/world_object.h"
#include "types/gol_world_entity.h"
#include "src/main/name_utils.h"
#include "src/seg2/world_object_factory.h"

WorldObject* CollideObject::getCollider() {
    return carried;
}

void CollideObject::reset() {
    ScriptedObject::reset();
    flags |= GAMEOBJ_COLLIDE;
}

void CollideObject::advance(s32 dt) {
    ScriptedObject::advance(dt);
    obj->update(dt);
}

// Hands the carried object back to the factory; when it is the track (ObjectDesc::isTrack), it is released under
// the name "COLLIDE".
void CollideObject::release() {
    char name[8];

    if (carried != NULL) {
        if (desc->isTrack != 0) {
            Name8_ToBaseName(name, desc->names[0].name[0]);
            Name8_Copy(desc->names[0].name[0], "COLLIDE");
            carried->release();
            Name8_ToBaseName(desc->names[0].name[0], name);
        } else {
            carried->release();
        }
        gWorldObjectFactory->destroy(carried);
        carried = NULL;
    }
    ScriptedObject::release();
}

CollideObject::CollideObject() {
}

CollideObject::~CollideObject() {
}

void CollideObject::setCollider(WorldObject* obj) {
    carried = obj;
}

void CollideObject::moveTo(Vec3f* pos, s32 arg) {
    GameObject::moveTo(pos, arg);
    if (carried != NULL) {
        carried->obj->world->setPosition(pos);
    }
}

void CollideObject::turnTo(Vec3f* dir, Vec3f* up) {
    GameObject::turnTo(dir, up);
    carried->obj->world->setOrientation(dir, up);
}
