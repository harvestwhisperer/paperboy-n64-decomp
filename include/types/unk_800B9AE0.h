#ifndef UNK_800B9AE0_H
#define UNK_800B9AE0_H

// tu_CA7B0 holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/unk_800B9300.h"

// A script-driven round object (Unk_800B9300) with nothing of its own (tu_CA7B0).
class Unk_800B9AE0 : public Unk_800B9300 {
  public:
    Unk_800B9AE0() asm("func_801023F4");
    virtual ~Unk_800B9AE0();
    virtual void vfunc24() asm("func_80102428");
    virtual void vfunc26(s32 steps) asm("func_80102444");
    virtual void vfunc57() asm("func_80102460");
};
SIZE_ASSERT(Unk_800B9AE0, 0x14C);

#endif
