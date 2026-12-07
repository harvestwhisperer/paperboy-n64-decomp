#include "common.h"
#include "types/billboard_object.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/scene/gol_billboard.h"

// Moves the object, its billboard and its children.
void BillboardObject::moveTo(Vec3f* pos, s32 arg) {
    if (obj != NULL) {
        obj->obj->billboard->setPosition(pos);
    }
    GolWorldEntity::setPosition(pos);
    for (u32 i = 0; i < numChildren; i++) {
        children[i]->followParent(this);
    }
}

void BillboardObject::getBillboardPos(Vec3f* out) {
    if (obj != NULL) {
        obj->obj->billboard->getCenter(out);
    } else {
        GolWorldEntity::getPosition(out);
    }
}

void BillboardObject::turnTo(Vec3f* dir, Vec3f* up) {
    vec3_normalize(dir, &this->dir);
    vec3_normalize(up, &this->up);
}

void BillboardObject::getOrientation(Vec3f* dir, Vec3f* up) {
    *dir = this->dir;
    *up = this->up;
}

INCLUDE_RODATA("src/seg2/billboard_object", _vt.15BillboardObject);

BillboardObject::~BillboardObject() {
}

BillboardObject::BillboardObject() {
    dir.y = 0.0f;
    dir.z = 0.0f;
    up.x = 0.0f;
    up.y = 0.0f;
    dir.x = 1.0f;
    up.z = 1.0f;
}

void BillboardObject::release() {
    ScriptedObject::release();
}

void BillboardObject::advance(s32 steps) {
    ScriptedObject::advance(steps);
}

void BillboardObject::reset() {
    ScriptedObject::reset();
}
