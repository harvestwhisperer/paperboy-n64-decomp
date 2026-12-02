#ifndef UNK_801158A8_H
#define UNK_801158A8_H

#include "common.h"

// tu_DBE20's 0x334-byte object every game state makes (constructor func_801158A8). Not
// assigned this pass; only its size is here.
class Unk_801158A8 {
  public:
    /* 0x000 */ u8 pad0[0x334];

    Unk_801158A8() asm("func_801158A8");
};
SIZE_ASSERT(Unk_801158A8, 0x334);

#endif
