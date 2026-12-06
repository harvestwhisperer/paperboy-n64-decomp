#ifndef UNK_8010CF90_H
#define UNK_8010CF90_H

// Owned by tu_D5370 (E, phase 7 pass 4). R2 declares what tu_C2F00 calls.

#include "common.h"

class GolWorldEntity;

// An effect a round object runs per state (D_80129020's func_8010CF90 makes them): the vptr
// follows 8 bytes of data.
class Unk_8010CF90 {
  public:
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ // vtable

    virtual void vfunc1() = 0;
    virtual void vfunc2(GolWorldEntity* target) = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4(u32 steps) = 0;
};

#endif
