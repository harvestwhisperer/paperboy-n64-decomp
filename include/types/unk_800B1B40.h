#ifndef UNK_800B1B40_H
#define UNK_800B1B40_H

#include "common.h"

// tu_885D0 (S4's): the object D_801258D0 (set by its constructor func_800C0628, cleared by its
// destructor func_800C05F0). Only what tu_98090 calls is known here: slot 8 (func_800C064C,
// returns 0 in this class; subclasses may differ).
class Unk_800B1B40 {
  public:
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ // vtable

    virtual s32 vfunc1() asm("func_800C068C");
    virtual ~Unk_800B1B40();
    virtual void vfunc3() asm("func_800C05E4");
    virtual void vfunc4() asm("func_800C05D8");
    virtual void vfunc5() asm("func_800C043C");
    virtual void vfunc6() asm("func_800C0434");
    virtual s32 vfunc7() asm("func_800C0654");
    virtual s32 vfunc8() asm("func_800C064C");
};

#endif
