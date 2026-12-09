#ifndef COLLISION_GRID_ENTRY_H
#define COLLISION_GRID_ENTRY_H

#include "common.h"
#include "types/vector.h"

class GameObject;

// A stand-in for one game object's position and extents, which the grid's getters return
// instead of the object's own.
struct CollisionGrid_Entry {
    /* 0x00 */ GameObject* obj;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f unk10;
    /* 0x1C */ Vec3f unk1C;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ Vec3f unk2C;

    CollisionGrid_Entry() {
        obj = (GameObject*)-1;
    }
    ~CollisionGrid_Entry() {
    }
};
SIZE_ASSERT(CollisionGrid_Entry, 0x38);

#endif
