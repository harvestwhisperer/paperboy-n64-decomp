#include "common.h"
#include "types/object_table.h"
#include "types/game_object.h"
#include "types/object_behavior.h"
#include "types/behavior_state.h"
#include "types/script_cache.h"
#include "types/round_clock.h"
#include "types/group_def.h"
#include "types/path.h"
#include "types/region.h"
#include "types/route.h"
#include "types/gol_world_entity.h"
#include "types/game.h"
#include "src/main/operator_new.h"
#include "src/main/name_utils.h"
#include "src/seg2/game_state.h"
#include "src/seg2/camera_rig.h"
#include "src/seg2/script_cache.h"
#include "src/seg2/player.h"
#include "src/seg2/world_object_factory.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

void ObjectTable::startObjects() {
}

void ObjectTable::bindWorld() {
    factory = gWorldObjectFactory;
    cameraRig = gCameraRig;
}

void ObjectTable::func_800EB834() {
}

// Whether a sphere at `pos` touches one of radius 75 around the player.
s32 ObjectTable::touchesPlayer(Vec3f* pos, f32 radius) {
    Vec3f playerPos;
    GolWorldEntity player;
    // The player (gPlayer) is a GolWorldEntity at offset 0; game.h does not say so yet.
    ((GolWorldEntity*)gPlayer)->getCenter(&playerPos);
    player.placeAt(&playerPos);
    player.setRadius(75.0f);
    GolWorldEntity sphere;
    sphere.placeAt(pos);
    sphere.setRadius(radius);
    return player.overlaps(&sphere);
}

// Every object: freeze(arg, 1/6).
void ObjectTable::slowAll(s32 arg) {
    for (u32 i = 0; i < count; i++) {
        items[i]->freeze(arg, 1.0f / 6.0f);
    }
}

void ObjectTable::endSlowMotion() {
}

void ObjectTable::draw() {
}

void ObjectTable::clearItems() {
    factory = NULL;
    count = 0;
    capacity = 0;
}

u32 ObjectTable::getCount() {
    return count;
}

GameObject* ObjectTable::getItem(u32 i) {
    return items[i];
}

ObjectTable::ObjectTable() {
    items = NULL;
    capacity = 0;
    count = 0;
    factory = NULL;
}

ObjectTable::~ObjectTable() {
}

// Every object but the first: nextAnim.
void ObjectTable::nextAnimAll() {
    for (u32 i = 1; i < count; i++) {
        items[i]->nextAnim();
    }
}

// Every object but the first: prevAnim.
void ObjectTable::prevAnimAll() {
    for (u32 i = 1; i < count; i++) {
        items[i]->prevAnim();
    }
}

// Grows the object array by 20 slots.
void ObjectTable::growItems() {
    GameObject** grown = new GameObject*[capacity + 20];
    if (capacity != 0) {
        for (u32 i = 0; i < capacity; i++) {
            grown[i] = items[i];
        }
        if (items != NULL) {
            delete[] items;
        }
    }
    items = grown;
    capacity += 20;
}
