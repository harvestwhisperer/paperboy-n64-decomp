#include "common.h"
#include "types/static_world_object.h"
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

StaticWorldObject::StaticWorldObject() {
}

StaticWorldObject::~StaticWorldObject() {
}

s32 StaticWorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    WorldObject::load(desc, variant, binary);
    TrackObjManager* mgr = gTrackObjManager;
    s32 parts = TRACKRES_MODEL | TRACKRES_ENTITY;
    if (!(desc->flags & OBJDESC_NO_TEXTURES)) {
        parts = TRACKRES_MODEL | TRACKRES_MATERIALS | TRACKRES_TEXTURES | TRACKRES_ENTITY;
    }
    obj = mgr->makeTrackObj(desc, variant, 0, parts, binary);
    return 0;
}

void StaticWorldObject::release() {
    gTrackObjManager->deleteTrackObj(obj, desc, variant, 0);
    WorldObject::release();
}

s32 StaticWorldObject::update(s32 steps) {
    return 0;
}

s32 StaticWorldObject::draw() {
    GAME_DEVICE()->drawModel(obj->entity);
    return 0;
}
