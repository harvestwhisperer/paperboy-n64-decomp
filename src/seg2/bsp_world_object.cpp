#include "common.h"
#include "types/bsp_world_object.h"
#include "types/track_obj.h"
#include "types/track_obj_manager.h"
#include "types/render/gol_render_device.h"
#include "types/gol_model_entity.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/track_obj_manager.h"

// The render device.
#define GAME_DEVICE() gGameContextPtr->app->renderDevice

BspWorldObject::BspWorldObject() {
}

BspWorldObject::~BspWorldObject() {
}

s32 BspWorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    WorldObject::load(desc, variant, binary);
    obj = gTrackObjManager->makeTrackObj(desc, variant, 0,
                                         TRACKRES_MODEL | TRACKRES_MATERIALS | TRACKRES_TEXTURES |
                                         TRACKRES_ENTITY | TRACKRES_BSP_TREE, binary);
    return 0;
}

void BspWorldObject::release() {
    gTrackObjManager->deleteTrackObj(obj, desc, variant, 0);
    WorldObject::release();
}

s32 BspWorldObject::update(s32 steps) {
    return 0;
}

s32 BspWorldObject::draw() {
    GAME_DEVICE()->drawSortedModel(obj->bspEntity);
    return 0;
}
