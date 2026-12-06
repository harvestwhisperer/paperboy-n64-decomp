#ifndef UNK_800D5E54_H
#define UNK_800D5E54_H

#include "common.h"

// tu_9D0B0's 0x24-byte object (constructor func_800D5E54, one instance D_80127700; the game
// session's unk4C). Not assigned this pass; only its size is here.
class Unk_800D5E54 {
  public:
    /* 0x00 */ u8 pad0[0x24];

    Unk_800D5E54() asm("func_800D5E54");
    s32 func_800D5D3C() asm("func_800D5D3C");
    void func_800D5914(s32 a) asm("func_800D5914");
};
SIZE_ASSERT(Unk_800D5E54, 0x24);

#endif
