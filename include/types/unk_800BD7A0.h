#ifndef TYPES_UNK_800BD7A0_H
#define TYPES_UNK_800BD7A0_H

#include "common.h"

// A class of five empty virtuals (the last returns 0), defined out of line in empty_virtuals. No
// constructor in the ROM stores its vtable and no other vtable uses its bodies.
class Unk_800BD7A0 {
  public:
    /* 0x00 */ // vptr

    virtual void vfunc1() asm("func_80125870");
    virtual void vfunc2() asm("func_80125868");
    virtual void vfunc3() asm("func_80125860");
    virtual void vfunc4() asm("func_80125858");
    virtual s32 vfunc5() asm("func_80125850");
};

#endif
