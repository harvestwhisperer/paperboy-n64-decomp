#ifndef UNK_800CEBB4_H
#define UNK_800CEBB4_H

#include "common.h"

// tu_96EA0's 0x74-byte object (constructor func_800CEBB4) the paper-route state loads a level
// database into. Owned by S2; only its size is here.
class Unk_800CEBB4 {
  public:
    /* 0x00 */ u8 pad0[0x74];

    Unk_800CEBB4() asm("func_800CEBB4");
};
SIZE_ASSERT(Unk_800CEBB4, 0x74);

#endif
