#ifndef BILLBOARD_OBJECT_H
#define BILLBOARD_OBJECT_H

// billboard_object holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/scripted_object.h"

// A script-driven round object (ScriptedObject) shown as its track object's billboard
// (billboard_object): it keeps its own direction and up vectors and moves the billboard with it.
class BillboardObject : public ScriptedObject {
  public:
    /* 0x14C */ Vec3f dir;
    /* 0x158 */ Vec3f up;

    BillboardObject();
    virtual ~BillboardObject();
    virtual void release();
    virtual void advance(s32 steps);
    virtual void getOrientation(Vec3f* dir, Vec3f* up);
    virtual void turnTo(Vec3f* dir, Vec3f* up);
    virtual void moveTo(Vec3f* pos, s32 arg);
    virtual void reset();
    virtual void getBillboardPos(Vec3f* out); // the billboard's position
};
SIZE_ASSERT(BillboardObject, 0x164);

#endif
