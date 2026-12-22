#ifndef REGION_H
#define REGION_H

#include "common.h"
#include "types/vector.h"


class GameObject;

// Region::flags bits.
#define REGION_ATTACHED 0x1     // `pos` is in the frame of `parent`
#define REGION_WATCHED 0x2      // a script trigger names it
#define REGION_INSIDE 0x4       // the object is inside

// A sphere (centre `pos`, `radius`); attached (REGION_ATTACHED) to a parent game object, `pos` is
// an offset in the frame of the parent's world object's entity.
class Region {
  public:
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 radius;
    /* 0x10 */ GameObject* parent;
    /* 0x14 */ u8 flags;

    Region();
    ~Region();
    void attachTo(GameObject* parent); // keeps the world place
    s32 contains(Vec3f* point);                // point inside
    void setWorldPos(Vec3f* world);               // sets the world centre
    void getWorldPos(Vec3f* out);                 // the world centre
    void setAttached(s32 attached);
    void copy(Region* other);
    void copyAttached(Region* other);
    void release();
    void func_80113968() asm("func_80113968");
};
SIZE_ASSERT(Region, 0x18);

#endif
