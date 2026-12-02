#ifndef UNK_800B9528_H
#define UNK_800B9528_H

// tu_CA340 holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/unk_800B9300.h"

// A script-driven round object (Unk_800B9300) that pulses its model (tu_CA340): its scale
// follows a product of two cosines of the frame count; with a description of kind 9 it
// stays at a fixed place (D_8012765C) instead.
class Unk_800B9528 : public Unk_800B9300 {
  public:
    /* 0x14C */ f32 pulse;

    Unk_800B9528() asm("func_80102180");
    virtual ~Unk_800B9528();
    virtual void vfunc24() asm("func_801021B4");
    virtual void vfunc26(u32 steps) asm("func_80101F60");
    virtual s32 vfunc27() asm("func_801020A4");
    virtual void vfunc57() asm("func_801021D0");
};
SIZE_ASSERT(Unk_800B9528, 0x150);

#endif
