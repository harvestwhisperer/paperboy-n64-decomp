#ifndef PLAYER_WORLD_OBJECT_H
#define PLAYER_WORLD_OBJECT_H

#include "common.h"
#include "types/anim_world_object.h"

// An AnimWorldObject whose isPlayer answers 1 (player_world_object).
class PlayerWorldObject : public AnimWorldObject {
  public:
    PlayerWorldObject();
    void release();
    ~PlayerWorldObject();
    s32 load(ObjectDesc* desc, u8 variant, s32 binary);
    s32 isPlayer();
};
SIZE_ASSERT(PlayerWorldObject, 0x2C);

#endif
