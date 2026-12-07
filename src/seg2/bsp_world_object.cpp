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

// The render device (GolApp::unk78, typed s32 in app.h).
#define GAME_DEVICE() ((GolRenderDevice*)gGameContextPtr->unk48->unk78)

s32 BspWorldObject::draw() {
    GAME_DEVICE()->drawSortedModel(obj->unk24);
    return 0;
}

s32 BspWorldObject::update(s32 steps) {
    return 0;
}

void BspWorldObject::release() {
    gTrackObjManager->deleteTrackObj(obj, desc, variant, 0);
    WorldObject::release();
}

s32 BspWorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    WorldObject::load(desc, variant, binary);
    obj = gTrackObjManager->makeTrackObj(desc, variant, 0, 0x4F, binary);
    return 0;
}

BspWorldObject::~BspWorldObject() {
}

BspWorldObject::BspWorldObject() {
}

