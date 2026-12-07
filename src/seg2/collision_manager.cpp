#include "common.h"
#include "types/collision_manager.h"
#include "src/seg2/collision_manager.h"

CollisionManager* gCollisionManager = NULL;

void CollisionManager::update(s32 n) {
    table.tick(n);
}

void CollisionManager::shutdown() {
    unk0.onFrame();
    table.updateBands();
}

void CollisionManager::init() {
    unk0.onReset();
    table.reset();
}

CollisionManager::~CollisionManager() {
    gCollisionManager = NULL;
}

CollisionManager::CollisionManager() {
    gCollisionManager = this;
}
