#include "common.h"
#include "types/world_object_factory.h"
#include "types/bsp_world_object.h"
#include "types/anim_world_object.h"
#include "types/static_world_object.h"
#include "types/player_world_object.h"
#include "types/collision_world_object.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/world_object_factory.h"

WorldObjectFactory* gWorldObjectFactory = NULL;

void WorldObjectFactory::destroy(WorldObject* obj) {
    delete obj;
}

WorldObjectFactory::~WorldObjectFactory() {
    gWorldObjectFactory = NULL;
}

WorldObjectFactory::WorldObjectFactory() {
    device = NULL;
    factory = NULL;
    gWorldObjectFactory = this;
}

WorldObject* WorldObjectFactory::createCollision(ObjectDesc* desc, u8 variant) {
    WorldObject* obj = new CollisionWorldObject;
    obj->load(desc, variant, binary);
    return obj;
}

WorldObject* WorldObjectFactory::createPlayer(ObjectDesc* desc, u8 variant) {
    WorldObject* obj = new PlayerWorldObject;
    obj->load(desc, variant, binary);
    return obj;
}

WorldObject* WorldObjectFactory::createBsp(ObjectDesc* desc, u8 variant) {
    WorldObject* obj = new BspWorldObject;
    obj->load(desc, variant, binary);
    return obj;
}

WorldObject* WorldObjectFactory::createAnim(ObjectDesc* desc, u8 variant) {
    WorldObject* obj = new AnimWorldObject;
    obj->load(desc, variant, binary);
    return obj;
}

WorldObject* WorldObjectFactory::createStatic(ObjectDesc* desc, u8 variant) {
    WorldObject* obj = new StaticWorldObject;
    obj->load(desc, variant, binary);
    return obj;
}

void WorldObjectFactory::detachDevice() {
    device = NULL;
    factory = NULL;
}

// Takes the render device and the platform factory from the application, and whether the
// game reads binary files.
void WorldObjectFactory::attachDevice() {
    GolRenderDevice* dev = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
    N64Platform* f = gGameContextPtr->unk48->unk6C;
    device = dev;
    factory = f;
    if (gGameContextPtr->unk10) {
        binary = TRUE;
    } else {
        binary = FALSE;
    }
}

WorldObjectFactory* WorldObjectFactory::getInstance() {
    return gWorldObjectFactory;
}

