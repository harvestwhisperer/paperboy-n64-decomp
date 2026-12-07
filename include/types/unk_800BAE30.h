#ifndef UNK_800BAE30_H
#define UNK_800BAE30_H

#include "common.h"
#include "types/unk_800B9300.h"

// tu_D03F0's subclass of Unk_800B9300 that only forwards three virtuals to it (made by
// tu_BA380's func_800F3934).
class Unk_800BAE30 : public Unk_800B9300 {
  public:
    Unk_800BAE30() asm("__12Unk_800BAE30");
    virtual ~Unk_800BAE30();
    virtual void vfunc24() asm("func_80108068");
    virtual void vfunc26(s32 dt) asm("func_80108084");
    virtual void vfunc57() asm("func_801080A0");
};

#endif
