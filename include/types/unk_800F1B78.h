#ifndef UNK_800F1B78_H
#define UNK_800F1B78_H

#include "common.h"

// tu_B8300's 0x90-byte object (constructor func_800F1B78), kept in Unk_800F1F80's list (tu_BA020);
// only what tu_BA020 uses.
class Unk_800F1B78 {
  public:
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[0x8A - 0x8];
    /* 0x8A */ u16 index; // its slot in Unk_800F1F80
    /* 0x8C */ u8 pad8C[0x90 - 0x8C];

    Unk_800F1B78() asm("func_800F1B78");
    ~Unk_800F1B78();
    void func_800F0D10() asm("func_800F0D10");
    s32 func_800F15D8() asm("func_800F15D8");
};
SIZE_ASSERT(Unk_800F1B78, 0x90);

#endif
