#include "common.h"
#include "types/house_object.h"
#include "types/world_object.h"
#include "types/effect.h"

void HouseObject::reset() {
    flags |= GAMEOBJ_HOUSE;
    ScriptedObject::reset();
}

void HouseObject::advance(s32 steps) {
    ScriptedObject::advance(steps);
}

void HouseObject::release() {
    ScriptedObject::release();
}

HouseObject::HouseObject() {
}

HouseObject::~HouseObject() {
}

// Draws the object and its effects list when it is shown (flag 1).
s32 HouseObject::render() {
    if (!(flags & GAMEOBJ_ACTIVE)) {
        return 0;
    }
    s32 drawn = obj->draw();
    if (effects != NULL) {
        effects->draw();
    }
    return drawn;
}
