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

// The render device (GolApp::unk78, typed s32 in app.h).
#define GAME_DEVICE() ((GolRenderDevice*)gGameContextPtr->unk48->unk78)

s32 StaticWorldObject::draw() {
    GAME_DEVICE()->drawModel(obj->entity);
    return 0;
}

s32 StaticWorldObject::update(s32 steps) {
    return 0;
}

void StaticWorldObject::release() {
    gTrackObjManager->deleteTrackObj(obj, desc, variant, 0);
    WorldObject::release();
}

s32 StaticWorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    WorldObject::load(desc, variant, binary);
    TrackObjManager* mgr = gTrackObjManager;
    s32 parts = 9;
    if (!(desc->flags & 0x4000)) {
        parts = 0xF;
    }
    obj = mgr->makeTrackObj(desc, variant, 0, parts, binary);
    return 0;
}

StaticWorldObject::~StaticWorldObject() {
}

StaticWorldObject::StaticWorldObject() {
}

