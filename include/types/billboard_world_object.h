#ifndef BILLBOARD_WORLD_OBJECT_H
#define BILLBOARD_WORLD_OBJECT_H

#include "common.h"
#include "types/world_object.h"

// A world object of one track object (billboard_world_object), drawn as a billboard (GolRenderDevice::drawBillboard).
class BillboardWorldObject : public WorldObject {
  public:
    BillboardWorldObject();
    s32 draw();
    s32 update(s32 steps);
    void release();
    ~BillboardWorldObject();
    s32 load(ObjectDesc* desc, u8 variant, s32 binary);
};
SIZE_ASSERT(BillboardWorldObject, 0x18);

#endif
