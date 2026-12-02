#ifndef UNK_800B88D0_H
#define UNK_800B88D0_H

// tu_BD780 holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/unk_800B9300.h"

// A script-driven round object (Unk_800B9300) shown as its track object's billboard
// (tu_BD780): it keeps its own direction and up vectors and moves the billboard with it.
class Unk_800B88D0 : public Unk_800B9300 {
  public:
    /* 0x14C */ Vec3f dir;
    /* 0x158 */ Vec3f up;

    Unk_800B88D0() asm("func_800F5514");
    virtual ~Unk_800B88D0();
    virtual void vfunc24() asm("func_800F5568");
    virtual void vfunc26(u32 steps) asm("func_800F5584");
    virtual void vfunc30(Vec3f* dir, Vec3f* up) asm("func_800F54B8");
    virtual void vfunc31(Vec3f* dir, Vec3f* up) asm("func_800F5474");
    virtual void vfunc32(Vec3f* pos, s32 arg) asm("func_800F53A0");
    virtual void vfunc57() asm("func_800F55A0");
    virtual void vfunc60(Vec3f* out) asm("func_800F5434"); // the billboard's position
};
SIZE_ASSERT(Unk_800B88D0, 0x164);

#endif
