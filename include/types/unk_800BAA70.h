#ifndef UNK_800BAA70_H
#define UNK_800BAA70_H

#include "common.h"
#include "types/unk_800B9300.h"

// tu_D01A0's subclass of Unk_800B9300 that only forwards three virtuals to it (made by
// tu_BA380's func_800F3998).
class Unk_800BAA70 : public Unk_800B9300 {
  public:
    Unk_800BAA70() asm("__12Unk_800BAA70");
    virtual ~Unk_800BAA70();
    virtual void vfunc24() asm("func_80107E18");
    virtual void vfunc26(s32 dt) asm("func_80107E34");
    virtual void vfunc57() asm("func_80107E50");
};

#endif
