#ifndef UNK_80113180_H
#define UNK_80113180_H

#include "common.h"

// tu_D9920's 0x30-byte element (the `.OBB` holders' unk10 array); only what tu_B38C0 uses.
class Unk_80113180 {
  public:
    /* 0x00 */ u8 pad0[0x30];

    Unk_80113180() asm("func_80113180");
    ~Unk_80113180();
    void func_80112E90(Unk_80113180* src) asm("func_80112E90"); // copies src into it
};
SIZE_ASSERT(Unk_80113180, 0x30);

#endif
