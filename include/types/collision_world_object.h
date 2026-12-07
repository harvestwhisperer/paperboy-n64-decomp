#ifndef COLLISION_WORLD_OBJECT_H
#define COLLISION_WORLD_OBJECT_H

#include "common.h"
#include "types/world_object.h"

// A world object of one track object (collision_world_object), not drawn; links each material to its gGroundTable entry.
class CollisionWorldObject : public WorldObject {
  public:
    CollisionWorldObject();
    s32 draw();
    s32 update(s32 steps);
    void release();
    ~CollisionWorldObject();
    s32 load(ObjectDesc* desc, u8 variant, s32 binary);
};
SIZE_ASSERT(CollisionWorldObject, 0x18);

#endif
