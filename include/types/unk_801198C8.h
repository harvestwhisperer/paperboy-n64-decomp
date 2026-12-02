#ifndef UNK_801198C8_H
#define UNK_801198C8_H

#include "common.h"

// tu_E1810's 8-byte object (constructor func_801198C8; the game session's unk70, instance
// D_80129570). Owned by S5; only its size is here.
class Unk_801198C8 {
  public:
    /* 0x0 */ u8 pad0[0x8];

    Unk_801198C8() asm("func_801198C8");
};
SIZE_ASSERT(Unk_801198C8, 0x8);

#endif
