#ifndef BSP_WORLD_OBJECT_H
#define BSP_WORLD_OBJECT_H

#include "common.h"
#include "types/world_object.h"

// A world object of one track object (bsp_world_object), drawn as the track object's unk24 entity (GolRenderDevice::drawSortedModel).
class BspWorldObject : public WorldObject {
  public:
    BspWorldObject();
    s32 draw();
    s32 update(s32 steps);
    void release();
    ~BspWorldObject();
    s32 load(ObjectDesc* desc, u8 variant, s32 binary);
};
SIZE_ASSERT(BspWorldObject, 0x18);

#endif
