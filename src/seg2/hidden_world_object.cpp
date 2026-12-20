#include "common.h"
#include "types/hidden_world_object.h"
#include "types/track_obj.h"
#include "types/track_obj_manager.h"
#include "src/seg2/track_obj_manager.h"

HiddenWorldObject::HiddenWorldObject() {
}

HiddenWorldObject::~HiddenWorldObject() {
}

s32 HiddenWorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    WorldObject::load(desc, variant, binary);
    obj = gTrackObjManager->makeTrackObj(desc, variant, 0,
                                         TRACKRES_MODEL | TRACKRES_MATERIALS | TRACKRES_TEXTURES |
                                         TRACKRES_ENTITY | TRACKRES_BSP_TREE, binary);
    return 0;
}

void HiddenWorldObject::release() {
    gTrackObjManager->deleteTrackObj(obj, desc, variant, 0);
    WorldObject::release();
}

s32 HiddenWorldObject::update(s32 steps) {
    return 0;
}

s32 HiddenWorldObject::draw() {
    return 0;
}
