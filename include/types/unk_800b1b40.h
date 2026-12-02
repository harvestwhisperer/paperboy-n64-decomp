#ifndef UNK_800B1B40_H
#define UNK_800B1B40_H

#include "common.h"

// The object at D_801258D0 (seg2 tu_885D0; its constructor __12Unk_800B1B40 registers it, its
// destructor _._12Unk_800B1B40 clears it): the vtable after three words. Only what tu_4C060 uses;
// tu_885D0's owner defines the rest.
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
    // Nonzero while a level is on (0 here; tu_4C060 then loads the "ui" sounds).
    virtual s32 vfunc8() asm("func_800C064C");
};

#endif
