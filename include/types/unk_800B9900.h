#ifndef UNK_800B9900_H
#define UNK_800B9900_H

// tu_CA700 holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/unk_800B9300.h"

// A script-driven round object (Unk_800B9300) with nothing of its own (tu_CA700).
class Unk_800B9900 : public Unk_800B9300 {
  public:
    Unk_800B9900() asm("func_80102344");
    virtual ~Unk_800B9900();
    virtual void vfunc24() asm("func_80102378");
    virtual void vfunc26(s32 steps) asm("func_80102394");
    virtual void vfunc57() asm("func_801023B0");
};
SIZE_ASSERT(Unk_800B9900, 0x14C);

#endif
