#ifndef UNK_800D991C_H
#define UNK_800D991C_H

#include "common.h"

// tu_9FDA0's 0x8D8-byte object every game state makes (constructor func_800D991C). Not assigned
// this pass; only its size is here.
class Unk_800D991C {
  public:
    /* 0x000 */ u8 pad0[0x8D8];

    Unk_800D991C() asm("func_800D991C");
};
SIZE_ASSERT(Unk_800D991C, 0x8D8);

#endif
