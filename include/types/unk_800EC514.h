#ifndef UNK_800EC514_H
#define UNK_800EC514_H

#include "common.h"

// tu_B48D0: a 12-byte element of the `.OBB` holders' unk8 array: two words the `.OBB` loader
// sets (func_800EC530), the second 0x27 (none) when built.
class Unk_800EC514 {
  public:
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;

    Unk_800EC514() asm("__12Unk_800EC514");
    ~Unk_800EC514();

    void func_800EC528() asm("func_800EC528");
    void func_800EC530(s32 a, s32 b) asm("func_800EC530");
};
SIZE_ASSERT(Unk_800EC514, 0xC);

#endif
