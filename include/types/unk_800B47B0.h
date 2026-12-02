#ifndef UNK_800B47B0_H
#define UNK_800B47B0_H

#include "common.h"

// tu_92FD0's base of the level-database readers (constructor func_800CAE88; vtable of two pure
// virtuals after 0x44 bytes of data). Owned by S2; only its size and slots are here.
class Unk_800B47B0 {
  public:
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ // vtable

    Unk_800B47B0() asm("func_800CAE88");
    ~Unk_800B47B0();
    virtual void vfunc1() = 0;
    virtual s32 vfunc2() = 0;
};
SIZE_ASSERT(Unk_800B47B0, 0x48);

#endif
