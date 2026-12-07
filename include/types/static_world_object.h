#ifndef STATIC_WORLD_OBJECT_H
#define STATIC_WORLD_OBJECT_H

#include "common.h"
#include "types/world_object.h"

// A world object of one track object (static_world_object), drawn as a model entity (GolRenderDevice::drawModel).
class StaticWorldObject : public WorldObject {
  public:
    StaticWorldObject();
    s32 draw();
    s32 update(s32 steps);
    void release();
    ~StaticWorldObject();
    s32 load(ObjectDesc* desc, u8 variant, s32 binary);
};
SIZE_ASSERT(StaticWorldObject, 0x18);

#endif
