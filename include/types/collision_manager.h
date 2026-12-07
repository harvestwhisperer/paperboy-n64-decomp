#ifndef COLLISION_MANAGER_H
#define COLLISION_MANAGER_H

#include "common.h"
#include "types/world_collision.h"
#include "types/collision_grid.h"

// tu_D9810: the game session's collision manager (GameSession::unk2C), one instance, gCollisionManager
// while it lives: ground queries (tu_B78F0's WorldCollision) and the grid of the game objects
// (tu_B4920's CollisionGrid). The destructor destroys both with 2, then frees itself.
class CollisionManager {
  public:
    /* 0x000 */ WorldCollision unk0;
    /* 0x004 */ CollisionGrid table;

    CollisionManager();
    ~CollisionManager();

    void update(s32 n);
    void shutdown();
    void init();
};
SIZE_ASSERT(CollisionManager, 0x37C);

#endif
