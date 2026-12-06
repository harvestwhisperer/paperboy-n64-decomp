#ifndef UNK_800F7A64_H
#define UNK_800F7A64_H

#include "common.h"

// tu_BE2F0's 8-byte set of signed bytes (the `.OBB` holders' unk18); only what tu_B38C0 uses.
class Unk_800F7A64 {
  public:
    /* 0x0 */ u8 count;
    /* 0x4 */ s8* data;

    Unk_800F7A64() asm("func_800F7A64");
    ~Unk_800F7A64();
    void func_800F7A74() asm("func_800F7A74");
    s32 func_800F7AAC(s32 value) asm("func_800F7AAC");
    s32 func_800F7AE8(s32 value) asm("func_800F7AE8");
};
SIZE_ASSERT(Unk_800F7A64, 0x8);

#endif
