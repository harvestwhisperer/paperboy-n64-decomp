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
    unk0.onReset();
    table.reset();
}

void CollisionManager::shutdown() {
    unk0.onFrame();
    table.updateBands();
}

void CollisionManager::update(s32 n) {
    table.tick(n);
}
