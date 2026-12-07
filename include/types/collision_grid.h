#ifndef COLLISION_GRID_H
#define COLLISION_GRID_H

#include "common.h"
#include "types/vector.h"
#include "types/game_object.h"


// One band of the collision grid: the game objects whose x range starts or ends in it, a
// list sorted by their low x through link.nodes[parity] (CollisionGridLink). The out-of-line
// copies of the inline members are the last functions of collision_grid.
class CollisionBand {
  public:
    /* 0x00 */ s32 index;
    /* 0x04 */ s32 parity;   // index & 1: the link node this band uses
    /* 0x08 */ u32 mask;     // 0x8 (even) or 0x10 (odd): the link flag of an object starting here
    /* 0x0C */ s32 depth;    // nesting of collideNeighbors
    /* 0x10 */ GameObject* head;
    /* 0x14 */ GameObject* tail;

    CollisionBand() {
        index = 0;
        parity = 0;
        depth = 0;
        head = NULL;
        tail = NULL;
    }
    ~CollisionBand() {
    }
    void set(s32 i) {
        index = i;
        parity = i & 1;
        if (parity) {
            mask = 0x10;
        } else {
            mask = 8;
        }
        depth = 0;
    }
    void func_800EF498() {
    }
    void func_800EF490() {
    }
    CollisionGridNode* node(GameObject* obj);

    s32 collideNeighbors(GameObject* obj);
    GameObject* findTouching(Vec3f* pos, f32 radius, GameObject* skip);
    void resortObject(GameObject* obj, s32 moved);
    void insertSorted(GameObject* obj);
    void unlink(GameObject* obj);
    GameObject* findNearest(GameObject* obj, s32 (*accept)(GameObject*), f32 range);
    void resort(GameObject* obj, s32 moved);
    s32 testContact(GameObject* a, GameObject* b, f32* depth, Vec3f* normal, Vec3f* point);
    void reportContact(GameObject* a, GameObject* b, f32* depth, Vec3f* normal, Vec3f* point);
};
SIZE_ASSERT(CollisionBand, 0x18);

// obj's link node of this band's parity.
inline CollisionGridNode* CollisionBand::node(GameObject* obj) {
    CollisionGridLink* link = &obj->link;
    return &link->nodes[parity];
}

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

// collision_grid: the collision grid of the game objects (the member at 4 of CollisionManager, one
// instance at gCollisionManager): 32 bands of 64 units along y over -1024..1024, each sorted by x.
class CollisionGrid {
  public:
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ CollisionBand bands[32];
    /* 0x308 */ CollisionGrid_Entry entries[2];

    CollisionGrid();
    ~CollisionGrid();

    void handleContact(GameObject* a, GameObject* b, f32* depth, Vec3f* normal, Vec3f* point);
    void updateObject(GameObject* obj, s32 moved);
    GameObject* findNearestAround(GameObject* obj, s32 (*accept)(GameObject*), f32 range);
    GameObject* findTouching(Vec3f* pos, f32 radius, GameObject* skip);
    void getSphere(GameObject* obj, Vec3f* v, f32* f);
    void getOrientation(GameObject* obj, Vec3f* a, Vec3f* b);
    void getPosition(GameObject* obj, Vec3f* out);
    CollisionGrid_Entry* findEntry(GameObject* obj);
    void remove(GameObject* obj);
    void insert(GameObject* obj);
    void updateBands();
    void tick(s32 dt);
    void reset();
};
SIZE_ASSERT(CollisionGrid, 0x378);

#endif
