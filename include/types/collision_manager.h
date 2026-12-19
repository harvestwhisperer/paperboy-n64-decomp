#ifndef COLLISION_MANAGER_H
#define COLLISION_MANAGER_H

#include "common.h"
#include "types/world_collision.h"
#include "types/collision_grid.h"

// collision_manager: the game session's collision manager (GameSession::collision), one instance, gCollisionManager
// while it lives: ground queries (world_collision's WorldCollision) and the grid of the game objects
// (collision_grid's CollisionGrid). The destructor destroys both with 2, then frees itself.
class CollisionManager {
  public:
    /* 0x000 */ WorldCollision ground;
    /* 0x004 */ CollisionGrid table;

    CollisionManager();
    ~CollisionManager();

    void update(s32 n);
    void shutdown();
    void init();
};
SIZE_ASSERT(CollisionManager, 0x37C);

#endif
