#ifndef UNK_800F097C_H
#define UNK_800F097C_H

#include "common.h"

// tu_B8300's 0x14-byte element (the `.OBB` holders' unkC array); only what tu_B38C0 uses.
class Unk_800F097C {
  public:
    /* 0x00 */ u8 pad0[0x14];

    Unk_800F097C() asm("func_800F097C");
    ~Unk_800F097C();
    void func_800F0920() asm("func_800F0920");
};
SIZE_ASSERT(Unk_800F097C, 0x14);

#endif
