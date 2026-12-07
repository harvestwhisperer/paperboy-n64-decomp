#ifndef UNK_800BB290_H
#define UNK_800BB290_H

#include "common.h"
#include "types/unk_800BB200.h"

// tu_D0A00's behaviour (kind 0x29): its object copies its leader's (`obj->leader`) position,
// orientation, state byte 0xD4, 0x144 and animation speed each update.
class Unk_800BB290 : public Unk_800BB200 {
  public:
    /* 0xC */ void* unkC; // set by vfunc2, unused here

    virtual void vfunc2(Unk_800BB200_Arg arg) asm("func_80108800"); // first: the key function
    virtual void vfunc3() asm("func_801087A0");
    virtual void vfunc4(s32 dt) asm("func_80108620");
    ~Unk_800BB290();
    Unk_800BB290() asm("__12Unk_800BB290");
};
SIZE_ASSERT(Unk_800BB290, 0x10);

#endif
