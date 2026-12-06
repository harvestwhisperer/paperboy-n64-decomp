#ifndef UNK_800EADD0_H
#define UNK_800EADD0_H

#include "common.h"

// tu_B2220's 0x18-byte object (constructor func_800EADD0, one instance D_80128630) the level
// state makes for the first level of a game. Not assigned this pass; only its size is here.
class Unk_800EADD0 {
  public:
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14; // tested by the level table (tu_94AA0) on level 0

    Unk_800EADD0() asm("func_800EADD0");
};
SIZE_ASSERT(Unk_800EADD0, 0x18);

#endif
