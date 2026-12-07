#include "common.h"
#include "types/collision_world_object.h"
#include "types/track_obj.h"
#include "types/track_obj_manager.h"
#include "types/n64_material_set.h"
#include "types/ground_table.h"
#include "types/gol_font_base.h"
#include "src/seg2/track_obj_manager.h"
#include "src/seg2/ground_table.h"

s32 CollisionWorldObject::draw() {
    return 0;
}

s32 CollisionWorldObject::update(s32 steps) {
    return 0;
}

void CollisionWorldObject::release() {
    gTrackObjManager->deleteTrackObj(obj, desc, variant, 0);
    WorldObject::release();
}

s32 CollisionWorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    WorldObject::load(desc, variant, binary);
    obj = gTrackObjManager->makeTrackObj(desc, variant, 0, 0x606, binary);
    GolMaterialDatabase* materials = obj->materials;
    GroundTable* table = gGroundTable;
    u32 count = materials->count;
    for (u32 i = 0; i < count; i++) {
        GolMaterial* mat = materials->getMaterial(i);
        Bytes8 name = *(Bytes8*)mat->unk14;
        mat->unk10 = (s32)table->findByName((const char*)&name);
        mat->flags |= 0x40000;
    }
    return 0;
}

CollisionWorldObject::~CollisionWorldObject() {
}

CollisionWorldObject::CollisionWorldObject() {
}

