#ifndef UNK_800E4044_H
#define UNK_800E4044_H

#include "common.h"

// tu_AC370's 4-byte object the front-end state makes (constructor func_800E4044). Not assigned
// this pass; only its size is here.
class Unk_800E4044 {
  public:
    /* 0x0 */ s32 unk0;

    Unk_800E4044() asm("func_800E4044");
};
SIZE_ASSERT(Unk_800E4044, 0x4);

#endif
