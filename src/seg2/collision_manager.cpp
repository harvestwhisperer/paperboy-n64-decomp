#include "common.h"
#include "types/collision_manager.h"
#include "src/seg2/collision_manager.h"

CollisionManager* gCollisionManager = NULL;

CollisionManager::CollisionManager() {
    gCollisionManager = this;
}

CollisionManager::~CollisionManager() {
    gCollisionManager = NULL;
}

void CollisionManager::init() {
    ground.init();
    table.reset();
}

void CollisionManager::shutdown() {
    ground.shutdown();
    table.shutdown();
}

void CollisionManager::update(s32 n) {
    table.tick(n);
}
