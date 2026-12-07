#include "common.h"
#include "types/player_world_object.h"

void PlayerWorldObject::release() {
    AnimWorldObject::release();
}

s32 PlayerWorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    return AnimWorldObject::load(desc, variant, binary);
}

PlayerWorldObject::~PlayerWorldObject() {
}

PlayerWorldObject::PlayerWorldObject() {
}

s32 PlayerWorldObject::isPlayer() {
    return 1;
}

