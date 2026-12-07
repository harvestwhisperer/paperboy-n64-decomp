#ifndef UNK_800B9720_H
#define UNK_800B9720_H

// tu_CA5E0 holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/unk_800B9300.h"

// A script-driven round object (Unk_800B9300) that sets flag 0x400 when reset (tu_CA5E0).
class Unk_800B9720 : public Unk_800B9300 {
  public:
    Unk_800B9720() asm("func_80102290");
    virtual ~Unk_800B9720();
    virtual void vfunc24() asm("func_801022C4");
    virtual void vfunc26(s32 steps) asm("func_801022E0");
    virtual s32 vfunc27() asm("func_80102200");
    virtual void vfunc57() asm("func_801022FC");
};
SIZE_ASSERT(Unk_800B9720, 0x14C);

#endif
