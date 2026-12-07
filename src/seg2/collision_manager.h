#ifndef SRC_SEG2_COLLISION_MANAGER_H
#define SRC_SEG2_COLLISION_MANAGER_H

#include "common.h"

class CollisionManager;

extern "C" {
extern CollisionManager* gCollisionManager; // the collision manager, while it lives
}

#endif
