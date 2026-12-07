#ifndef HIDDEN_WORLD_OBJECT_H
#define HIDDEN_WORLD_OBJECT_H

#include "common.h"
#include "types/world_object.h"

// A world object of one track object (hidden_world_object), not drawn.
class HiddenWorldObject : public WorldObject {
  public:
    HiddenWorldObject();
    s32 draw();
    s32 update(s32 steps);
    void release();
    ~HiddenWorldObject();
    s32 load(ObjectDesc* desc, u8 variant, s32 binary);
};
SIZE_ASSERT(HiddenWorldObject, 0x18);

#endif
