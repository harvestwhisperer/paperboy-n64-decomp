#include "common.h"
#include "types/billboard_world_object.h"
#include "types/track_obj.h"
#include "types/track_obj_manager.h"
#include "types/render/gol_render_device.h"
#include "types/scene/gol_billboard.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/track_obj_manager.h"

// The render device.
#define GAME_DEVICE() gGameContextPtr->app->renderDevice

BillboardWorldObject::BillboardWorldObject() {
}

BillboardWorldObject::~BillboardWorldObject() {
}

s32 BillboardWorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    WorldObject::load(desc, variant, binary);
    obj = gTrackObjManager->makeTrackObj(desc, variant, 0,
                                         TRACKRES_MATERIALS | TRACKRES_TEXTURES | TRACKRES_BILLBOARD, binary);
    return 0;
}

void BillboardWorldObject::release() {
    gTrackObjManager->deleteTrackObj(obj, desc, variant, 0);
    WorldObject::release();
}

s32 BillboardWorldObject::update(s32 steps) {
    return 0;
}

s32 BillboardWorldObject::draw() {
    GAME_DEVICE()->drawBillboard(obj->billboard);
    return 0;
}
