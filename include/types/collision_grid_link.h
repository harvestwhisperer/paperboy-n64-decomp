#ifndef COLLISION_GRID_LINK_H
#define COLLISION_GRID_LINK_H

#pragma interface

#include "common.h"

class GameObject;

// One link of a game object in a band of the collision grid (CollisionGrid): its neighbours,
// sorted by their low x (collision_grid_link).
class CollisionGridNode {
  public:
    /* 0x0 */ GameObject* prev;
    /* 0x4 */ GameObject* next;

    CollisionGridNode() {
        prev = 0;
        next = 0;
    }
    ~CollisionGridNode() {
    }
    void clear() {
        prev = 0;
        next = 0;
    }
};
SIZE_ASSERT(CollisionGridNode, 0x8);

// CollisionGridLink::flags bits.
#define GRIDLINK_MOVED 0x1
#define GRIDLINK_REMOVED 0x2
#define GRIDLINK_EVEN 0x8       // the current band is even
#define GRIDLINK_ODD 0x10
#define GRIDLINK_TWO_BANDS 0x20 // the requested band differs from the current one

// collision_grid_link: a game object's place in the collision grid (GameObject at 0x38): one link for
// the even and one for the odd bands, the current and the requested band, and the
// GRIDLINK_* flags.
class CollisionGridLink {
  public:
    /* 0x00 */ CollisionGridNode nodes[2];
    /* 0x10 */ s32 cur;
    /* 0x14 */ s32 next;
    /* 0x18 */ u32 flags;
    /* 0x1C */ GameObject* last; // the object of its last contact
    /* 0x20 */ u32 lastTime;      // the grid's clock (CollisionGrid::clock) then

    CollisionGridLink();
    ~CollisionGridLink();

    s32 getHighBand();
    void setHighBand(s32 value);
    s32 getLowBand();
    void setLowBand(s32 value);
    void reset();
};
SIZE_ASSERT(CollisionGridLink, 0x24);

#endif
